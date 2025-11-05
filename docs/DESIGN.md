# TimeLib 设计文档

## 设计目标

TimeLib的设计遵循以下核心原则：

1. **高性能**：零开销抽象，尽可能使用编译时计算
2. **易用性**：直观的API，支持字面量，与标准库互操作
3. **类型安全**：强类型系统，编译时捕获错误
4. **现代C++**：利用C++17特性（constexpr, inline等）
5. **可移植性**：跨平台支持（Windows, Linux, macOS）

## 架构概览

```
┌─────────────────────────────────────────────┐
│              应用层                          │
│  (用户代码使用TimeLib API)                   │
└─────────────────────────────────────────────┘
                    ↓
┌─────────────────────────────────────────────┐
│           TimeLib 高级接口                   │
│  ┌──────────┐  ┌──────────┐  ┌──────────┐  │
│  │ DateTime │  │ TimeZone │  │  Timer   │  │
│  └──────────┘  └──────────┘  └──────────┘  │
└─────────────────────────────────────────────┘
                    ↓
┌─────────────────────────────────────────────┐
│           TimeLib 核心组件                   │
│  ┌──────────┐  ┌──────────┐  ┌──────────┐  │
│  │ Duration │  │TimePoint │  │  Clock   │  │
│  └──────────┘  └──────────┘  └──────────┘  │
└─────────────────────────────────────────────┘
                    ↓
┌─────────────────────────────────────────────┐
│            平台抽象层                        │
│  ┌──────────┐  ┌──────────┐  ┌──────────┐  │
│  │std::chrono│ │  <ctime> │  │ <thread> │  │
│  └──────────┘  └──────────┘  └──────────┘  │
└─────────────────────────────────────────────┘
```

## 核心组件设计

### 1. Duration（时间段）

**设计理念**：表示时间间隔，与具体时刻无关。

**内部表示**：
```cpp
class Duration {
private:
    int64_t nanoseconds_;  // 使用纳秒作为最小单位
};
```

**设计决策**：
- 使用纳秒作为内部单位，提供最高精度
- 使用int64_t可以表示约292年的时间范围
- 所有转换函数都是constexpr，支持编译时计算
- 支持各种算术运算，语义清晰

**性能优化**：
- 零开销抽象（只是int64_t的包装）
- 内联所有函数
- 编译时常量折叠

### 2. TimePoint（时间点）

**设计理念**：表示一个具体的时刻，相对于Unix纪元。

**内部表示**：
```cpp
class TimePoint {
private:
    int64_t nanoseconds_since_epoch_;  // 相对于1970-01-01 00:00:00 UTC
};
```

**设计决策**：
- 使用Unix纪元作为参考点，便于与系统API互操作
- 与Duration配合使用，支持时间点的加减运算
- 时间点之间的差值返回Duration

**时间点运算语义**：
```
TimePoint + Duration = TimePoint
TimePoint - Duration = TimePoint
TimePoint - TimePoint = Duration
```

### 3. Clock（时钟）

**设计理念**：提供获取当前时间的接口，不同时钟有不同特性。

**时钟类型**：

1. **SystemClock**
   - 系统墙上时钟
   - 可能被系统时间调整影响
   - 适合：日志、时间戳、用户界面

2. **SteadyClock**
   - 单调递增时钟
   - 不受系统时间调整影响
   - 适合：性能测量、超时检测

3. **HighResolutionClock**
   - 最高精度时钟
   - 通常是SteadyClock的别名
   - 适合：高精度计时

**设计决策**：
- 使用模板基类ClockBase减少代码重复
- 静态函数设计，不需要实例化
- 与std::chrono时钟一一对应，便于迁移

### 4. DateTime（日历时间）

**设计理念**：人类可读的日历表示，支持年月日时分秒。

**内部表示**：
```cpp
class DateTime {
private:
    int year_;
    int month_;       // 1-12
    int day_;         // 1-31
    int hour_;        // 0-23
    int minute_;      // 0-59
    int second_;      // 0-59
    int nanosecond_;  // 0-999999999
    bool is_local_;   // 本地时间还是UTC
};
```

**设计决策**：
- 分离存储各个时间组件，便于访问和修改
- 支持本地时间和UTC时间
- 提供格式化和解析功能
- 包含日历计算（闰年、星期、月份天数等）

**日历算法**：
- 闰年判断：格里高利历规则
- 星期计算：Zeller公式
- 天数计算：基于累加

### 5. TimeZone（时区）

**设计理念**：处理UTC和本地时间之间的转换。

**内部表示**：
```cpp
class TimeZone {
private:
    Duration offset_;   // 相对于UTC的偏移
    bool is_local_;     // 是否为本地时区
};
```

**设计决策**：
- 使用Duration表示时区偏移，保持类型一致性
- 支持固定偏移时区（如UTC+8）
- 支持本地时区（自动检测）
- 提供双向转换（UTC ↔ Local）

**限制**：
- 当前版本不支持夏令时（DST）
- 不支持历史时区规则变更
- 未来版本可以扩展支持

### 6. Sleep（睡眠）

**设计理念**：提供线程睡眠和延时功能。

**实现方式**：
```cpp
void sleep_for(const Duration& duration) {
    // 使用std::this_thread::sleep_for
}

void sleep_until(const TimePoint& time_point) {
    // 计算剩余时间并调用sleep_for
}

void busy_sleep_for(const Duration& duration) {
    // 使用忙等待实现高精度延时
}
```

**设计决策**：
- 普通睡眠使用操作系统调度
- 忙等待用于微秒级高精度延时
- 提供yield函数让出CPU时间片

### 7. Timer（计时器）

**设计理念**：简化性能测量和计时操作。

**类型**：

1. **Timer**：基本计时器
```cpp
class Timer {
    TimePoint start_;
public:
    Timer() : start_(HighResolutionClock::now()) {}
    Duration elapsed() const;
};
```

2. **ScopedTimer**：RAII作用域计时器
```cpp
class ScopedTimer {
    Callback callback_;
    TimePoint start_;
public:
    explicit ScopedTimer(Callback cb);
    ~ScopedTimer() { callback_(elapsed()); }
};
```

**设计决策**：
- Timer使用HighResolutionClock获得最高精度
- ScopedTimer使用RAII自动管理生命周期
- 提供便捷的宏简化使用

## 性能优化策略

### 1. 零开销抽象

```cpp
// Duration和TimePoint只是int64_t的包装
sizeof(Duration) == sizeof(int64_t)      // 8字节
sizeof(TimePoint) == sizeof(int64_t)     // 8字节
```

### 2. 编译时计算

```cpp
// 所有可能的计算都使用constexpr
constexpr auto one_day = 24_h;
constexpr auto one_week = 7 * one_day;
constexpr bool is_valid = (100_ms < 1_s);  // 编译时求值
```

### 3. 内联函数

```cpp
// 所有小函数都标记为inline或constexpr
inline constexpr Duration operator+(const Duration& d1, const Duration& d2) {
    return Duration(d1.to_nanoseconds() + d2.to_nanoseconds());
}
```

### 4. 避免动态内存分配

- 所有类都使用栈分配
- 字符串操作只在必要时分配（format等）
- 使用固定大小的缓冲区

### 5. 分支预测优化

```cpp
// 常见路径优化
if (duration.is_negative() || duration.is_zero()) {
    return;  // 快速路径
}
// ... 正常处理
```

## 内存布局

```
Duration:       [int64_t nanoseconds_]                    8字节
TimePoint:      [int64_t nanoseconds_since_epoch_]        8字节
DateTime:       [int×7 + bool]                           ~32字节
TimeZone:       [Duration offset_ + bool is_local_]      ~16字节
Timer:          [TimePoint start_]                        8字节
```

## 线程安全

**原则**：
- 所有const成员函数都是线程安全的（不修改状态）
- 非const成员函数不是线程安全的（修改状态）
- 静态函数是线程安全的

**示例**：
```cpp
// 线程安全
Duration d1 = 5_s;
Duration d2 = 3_s;
auto sum = d1 + d2;  // OK：const操作

// 不线程安全
Duration d = 5_s;
d += 3_s;  // 需要外部同步

// 线程安全
auto now = SystemClock::now();  // OK：静态函数
```

## 错误处理

**策略**：
1. **不抛出异常**：大多数函数标记为noexcept
2. **合理默认值**：无效输入返回默认值
3. **验证函数**：提供is_valid()等检查
4. **断言**：Debug模式下检查前置条件

**示例**：
```cpp
// 无效输入返回默认值
Duration d = Duration::seconds(-1);  // 负数是合法的

// 提供验证函数
DateTime dt(2024, 13, 1);  // 无效月份
if (!dt.is_valid()) {
    // 处理无效日期
}

// 断言检查（Debug模式）
assert(month >= 1 && month <= 12);
```

## 扩展性设计

### 1. 与std::chrono互操作

```cpp
// 双向转换
auto chrono_duration = std::chrono::seconds(5);
auto timelib_duration = Duration::from_chrono(chrono_duration);
auto back_to_chrono = timelib_duration.to_chrono<int64_t, std::ratio<1>>();
```

### 2. 自定义时钟

```cpp
// 用户可以基于ClockBase实现自定义时钟
template<typename Derived>
class ClockBase {
    static TimePoint now() noexcept;
};
```

### 3. 扩展DateTime格式化

```cpp
// 当前使用strftime，可以扩展为自定义格式化器
class DateTimeFormatter {
    virtual std::string format(const DateTime& dt) = 0;
};
```

## 平台适配

### Windows
```cpp
#ifdef _WIN32
    // 使用Windows API
    localtime_s(&tm_struct, &t);
    _mkgmtime(&tm_struct);
#endif
```

### Unix/Linux
```cpp
#ifndef _WIN32
    // 使用POSIX API
    localtime_r(&t, &tm_struct);
    timegm(&tm_struct);
#endif
```

## 测试策略

1. **单元测试**：测试每个组件的功能
2. **集成测试**：测试组件之间的交互
3. **性能测试**：基准测试确保性能
4. **跨平台测试**：在多个平台上验证

## 未来改进方向

### 短期
- [ ] 添加更多日期解析格式
- [ ] 支持更多时区数据库（IANA tzdb）
- [ ] 添加单元测试框架

### 中期
- [ ] 支持夏令时（DST）
- [ ] 历史时区规则支持
- [ ] 更丰富的日历操作（月份算术等）

### 长期
- [ ] C++20协程支持（co_await sleep_for）
- [ ] 异步计时器
- [ ] 分布式时间同步

## 性能基准

**目标**（Release模式）：
- `Duration`运算：< 5 ns/op
- `Clock::now()`：< 50 ns/op
- `DateTime`创建：< 200 ns/op
- `DateTime`格式化：< 2000 ns/op

## 代码规范

1. **命名**：
   - 类名：PascalCase
   - 函数名：snake_case
   - 成员变量：snake_case + 下划线后缀
   - 常量：UPPER_SNAKE_CASE

2. **格式**：
   - 4空格缩进
   - 120字符行宽
   - 使用clang-format

3. **注释**：
   - 公共API使用Doxygen风格
   - 复杂算法添加详细注释
   - 设计决策在代码中注明

## 依赖管理

**核心依赖**：
- C++17标准库
- `<chrono>` - 时间类型
- `<ctime>` - C风格时间函数
- `<thread>` - 线程睡眠

**可选依赖**：
- 无（保持轻量级）

## 构建系统

- 使用CMake 3.15+
- 支持多种编译器（MSVC, GCC, Clang）
- 编译选项：
  - `/W4` (MSVC) 或 `-Wall -Wextra -Wpedantic` (GCC/Clang)
  - 警告视为错误
  - Release模式启用优化（-O3）

## 文档结构

```
TimeLib/
├── README.md          - 项目概述
├── USAGE.md           - 使用指南
├── API.md             - API参考
├── DESIGN.md          - 设计文档（本文档）
├── examples/          - 示例代码
│   ├── main.cpp       - 基本示例
│   └── benchmark.cpp  - 性能测试
└── include/timelib/   - 头文件
    └── src/           - 实现文件
```

## 版本策略

遵循语义化版本（Semantic Versioning）：
- MAJOR：不兼容的API变更
- MINOR：向后兼容的功能添加
- PATCH：向后兼容的问题修复

当前版本：**1.0.0**

## 许可证

MIT License - 允许商业和开源使用

