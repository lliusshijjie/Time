# TimeLib 时间计算功能指南

## ✅ 功能概述

**TimeLib 完全支持各类时间计算！** 包括：

1. **两个时间戳相减** - 得到时间段（Duration）
2. **时间戳加时间段** - 得到新的时间戳
3. **时间戳减时间段** - 得到新的时间戳
4. **时间段之间的运算** - 加减乘除

---

## 📚 API 说明

### 1. 两个时间戳相减 (TimePoint - TimePoint = Duration)

```cpp
// 定义在 timepoint.h 第63-65行
constexpr Duration operator-(const TimePoint& other) const noexcept {
    return Duration(nanoseconds_since_epoch_ - other.nanoseconds_since_epoch_);
}
```

**使用示例：**
```cpp
#include "timelib/timelib.h"
using namespace timelib;

// 创建两个时间点
auto time1 = TimePoint::from_seconds_since_epoch(int64_t(1000));  // 1970-01-01 00:16:40 UTC
auto time2 = TimePoint::from_seconds_since_epoch(int64_t(1500));  // 1970-01-01 00:25:00 UTC

// 计算时间差
Duration diff = time2 - time1;

// 输出结果
std::cout << "Difference: " << diff.to_seconds() << " seconds" << std::endl;  // 输出: 500 seconds
std::cout << "Difference: " << diff.to_minutes() << " minutes" << std::endl;  // 输出: 8 minutes
```

---

### 2. 时间戳加时间段 (TimePoint + Duration = TimePoint)

```cpp
// 定义在 timepoint.h 第55-57行
constexpr TimePoint operator+(const Duration& d) const noexcept {
    return TimePoint(nanoseconds_since_epoch_ + d.to_nanoseconds());
}
```

**使用示例：**
```cpp
// 当前时间
auto now = TimePoint::from_seconds_since_epoch(int64_t(1000000));

// 加上 1 天（24小时）
auto tomorrow = now + Duration::hours(int64_t(24));
// 或者更简洁：
auto tomorrow2 = now + Duration::days(int64_t(1));

// 加上 90 分钟
auto later = now + Duration::minutes(int64_t(90));

// 打印结果
std::cout << "Now: " << now.seconds_since_epoch() << std::endl;
std::cout << "Tomorrow: " << tomorrow.seconds_since_epoch() << std::endl;
std::cout << "Later: " << later.seconds_since_epoch() << std::endl;
```

---

### 3. 时间戳减时间段 (TimePoint - Duration = TimePoint)

```cpp
// 定义在 timepoint.h 第59-61行
constexpr TimePoint operator-(const Duration& d) const noexcept {
    return TimePoint(nanoseconds_since_epoch_ - d.to_nanoseconds());
}
```

**使用示例：**
```cpp
// 当前时间
auto now = TimePoint::from_seconds_since_epoch(int64_t(1000000));

// 减去 1 小时
auto an_hour_ago = now - Duration::hours(int64_t(1));

// 减去 30 分钟
auto half_hour_ago = now - Duration::minutes(int64_t(30));

// 减去 5 天
auto five_days_ago = now - Duration::days(int64_t(5));
```

---

### 4. 复合赋值运算符 (+=, -=)

```cpp
// 定义在 timepoint.h 第68-76行
constexpr TimePoint& operator+=(const Duration& d) noexcept {
    nanoseconds_since_epoch_ += d.to_nanoseconds();
    return *this;
}

constexpr TimePoint& operator-=(const Duration& d) noexcept {
    nanoseconds_since_epoch_ -= d.to_nanoseconds();
    return *this;
}
```

**使用示例：**
```cpp
auto time = TimePoint::from_seconds_since_epoch(int64_t(1000));

// 原地修改：加上 2 小时
time += Duration::hours(int64_t(2));

// 原地修改：减去 15 分钟
time -= Duration::minutes(int64_t(15));
```

---

### 5. Duration 之间的运算

Duration 类支持完整的算术运算：

```cpp
// 加法
auto d1 = Duration::hours(int64_t(2));
auto d2 = Duration::minutes(int64_t(30));
auto sum = d1 + d2;  // 2.5 小时

// 减法
auto diff = d1 - d2;  // 1.5 小时

// 乘法
auto doubled = d1 * 2;  // 4 小时
auto tripled = 3 * d1;  // 6 小时

// 除法
auto half = d1 / 2;  // 1 小时

// 复合赋值
d1 += d2;  // d1 现在是 2.5 小时
d1 -= Duration::minutes(int64_t(15));  // d1 现在是 2.25 小时
d1 *= 2;  // d1 现在是 4.5 小时
d1 /= 3;  // d1 现在是 1.5 小时
```

---

## 🎯 实际应用场景

### 场景1：计算会议时长

```cpp
// 会议开始时间
auto meeting_start = TimePoint::from_seconds_since_epoch(int64_t(1704096000));

// 会议结束时间
auto meeting_end = TimePoint::from_seconds_since_epoch(int64_t(1704101400));

// 计算会议持续时间
Duration meeting_duration = meeting_end - meeting_start;

std::cout << "Meeting lasted: " << meeting_duration.to_minutes() << " minutes" << std::endl;
```

### 场景2：计算截止日期

```cpp
// 项目开始时间
auto project_start = TimePoint::from_seconds_since_epoch(int64_t(1704096000));

// 项目周期：30 天
auto project_duration = Duration::days(int64_t(30));

// 计算截止日期
auto deadline = project_start + project_duration;

std::cout << "Deadline: " << deadline.seconds_since_epoch() << std::endl;
```

### 场景3：计算过去的时间点

```cpp
// 当前时间（假设）
auto now = TimePoint::from_seconds_since_epoch(int64_t(1704096000));

// 7 天前
auto seven_days_ago = now - Duration::days(int64_t(7));

// 24 小时前
auto yesterday = now - Duration::hours(int64_t(24));

std::cout << "7 days ago: " << seven_days_ago.seconds_since_epoch() << std::endl;
std::cout << "Yesterday: " << yesterday.seconds_since_epoch() << std::endl;
```

### 场景4：累计时长

```cpp
Duration total_work_time;

// 第一个任务：2 小时
total_work_time += Duration::hours(int64_t(2));

// 第二个任务：45 分钟
total_work_time += Duration::minutes(int64_t(45));

// 第三个任务：1.5 小时
total_work_time += Duration::hours(int64_t(1)) + Duration::minutes(int64_t(30));

std::cout << "Total work time: " << total_work_time.to_hours() << " hours" << std::endl;
std::cout << "Or: " << total_work_time.to_minutes() << " minutes" << std::endl;
```

---

## 🔥 高级特性

### 1. constexpr 支持（编译时计算）

所有时间运算都是 `constexpr`，可以在编译时计算：

```cpp
constexpr auto d1 = Duration::hours(int64_t(5));
constexpr auto d2 = Duration::minutes(int64_t(30));
constexpr auto sum = d1 + d2;  // 编译时计算
static_assert(sum.to_minutes() == 330, "Compile-time check");
```

### 2. 高精度支持

TimeLib 内部使用**纳秒**精度：

```cpp
auto time1 = TimePoint::from_nanoseconds_since_epoch(int64_t(1000000000));
auto time2 = TimePoint::from_nanoseconds_since_epoch(int64_t(1000000001));
auto diff = time2 - time1;

std::cout << "Nanosecond precision: " << diff.to_nanoseconds() << " ns" << std::endl;  // 输出: 1 ns
```

### 3. 浮点数支持

可以使用浮点数创建和转换Duration：

```cpp
// 创建 3.5 秒
auto d = Duration::seconds(3.5);

// 转换为浮点数
double seconds = d.to_seconds_double();  // 3.5
double milliseconds = d.to_milliseconds_double();  // 3500.0
```

---

## 📊 完整的运算符支持

### TimePoint 运算符

| 运算符 | 操作数 | 返回类型 | 说明 |
|--------|--------|----------|------|
| `tp1 - tp2` | TimePoint - TimePoint | Duration | 两个时间点的差值 |
| `tp + d` | TimePoint + Duration | TimePoint | 时间点加时间段 |
| `tp - d` | TimePoint - Duration | TimePoint | 时间点减时间段 |
| `tp += d` | TimePoint += Duration | TimePoint& | 原地加时间段 |
| `tp -= d` | TimePoint -= Duration | TimePoint& | 原地减时间段 |
| `tp1 == tp2` | TimePoint == TimePoint | bool | 相等比较 |
| `tp1 < tp2` | TimePoint < TimePoint | bool | 小于比较 |
| `tp1 > tp2` | TimePoint > TimePoint | bool | 大于比较 |

### Duration 运算符

| 运算符 | 操作数 | 返回类型 | 说明 |
|--------|--------|----------|------|
| `d1 + d2` | Duration + Duration | Duration | 时间段相加 |
| `d1 - d2` | Duration - Duration | Duration | 时间段相减 |
| `d * n` | Duration * scalar | Duration | 时间段乘以标量 |
| `n * d` | scalar * Duration | Duration | 标量乘以时间段 |
| `d / n` | Duration / scalar | Duration | 时间段除以标量 |
| `d1 / d2` | Duration / Duration | int64_t | 两个时间段的比值 |
| `d += d2` | Duration += Duration | Duration& | 原地加 |
| `d -= d2` | Duration -= Duration | Duration& | 原地减 |
| `d *= n` | Duration *= scalar | Duration& | 原地乘 |
| `d /= n` | Duration /= scalar | Duration& | 原地除 |

---

## ✨ 零开销抽象

TimeLib 的所有运算都是**零开销**的：

- 使用 `constexpr` 和 `inline`
- 内部使用简单的 `int64_t` 表示
- 没有动态内存分配
- 编译器可以完全优化

```cpp
// 这段代码在 -O2 优化下会被编译为单个整数加法指令
auto tp1 = TimePoint::from_seconds_since_epoch(int64_t(1000));
auto tp2 = tp1 + Duration::hours(int64_t(1));
```

---

## 🎓 总结

**TimeLib 提供了完整的时间计算功能：**

✅ **两个时间戳相减** → 得到时间段（Duration）  
✅ **时间戳 ± 时间段** → 得到新的时间戳  
✅ **时间段之间的运算** → 加减乘除全支持  
✅ **高精度** → 纳秒级精度  
✅ **编译时计算** → constexpr 支持  
✅ **零开销** → 高性能实现  
✅ **直观易用** → 运算符重载  

---

## 📖 相关文档

- API 参考：`docs/API.md`
- 快速入门：`docs/QUICKSTART.md`
- 设计文档：`docs/DESIGN.md`
- 使用指南：`docs/USAGE.md`

