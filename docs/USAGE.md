# TimeLib 使用指南

## 目录
- [快速开始](#快速开始)
- [Duration（时间段）](#duration时间段)
- [TimePoint（时间点）](#timepoint时间点)
- [Clock（时钟）](#clock时钟)
- [DateTime（日历时间）](#datetime日历时间)
- [TimeZone（时区）](#timezone时区)
- [Sleep（睡眠）](#sleep睡眠)
- [Timer（计时器）](#timer计时器)
- [最佳实践](#最佳实践)

## 快速开始

```cpp
#include "timelib/timelib.h"

using namespace timelib;
using namespace timelib::literals;

int main() {
    // 创建时间段
    auto duration = 5_s + 300_ms;
    
    // 获取当前时间
    auto now = SystemClock::now();
    
    // 时间运算
    auto future = now + 1_h;
    
    // 获取当前日期时间
    auto dt = DateTime::now();
    std::cout << dt.format("%Y-%m-%d %H:%M:%S") << std::endl;
    
    // 睡眠
    sleep_for(500_ms);
    
    return 0;
}
```

## Duration（时间段）

Duration类表示一段时间间隔，内部使用纳秒作为存储单位。

### 创建Duration

```cpp
// 使用字面量（推荐）
auto d1 = 5_s;           // 5秒
auto d2 = 300_ms;        // 300毫秒
auto d3 = 1_h;           // 1小时
auto d4 = 30_min;        // 30分钟
auto d5 = 2_d;           // 2天
auto d6 = 100_ns;        // 100纳秒
auto d7 = 50_us;         // 50微秒

// 使用静态工厂方法
auto d8 = Duration::seconds(5);
auto d9 = Duration::milliseconds(300);
auto d10 = Duration::hours(1);

// 支持浮点数
auto d11 = 2.5_s;        // 2.5秒
auto d12 = Duration::seconds(2.5);
```

### Duration运算

```cpp
auto d1 = 5_s;
auto d2 = 300_ms;

// 加减运算
auto sum = d1 + d2;           // 5300ms
auto diff = d1 - d2;          // 4700ms

// 乘除运算
auto doubled = d1 * 2;        // 10s
auto halved = d1 / 2;         // 2.5s

// 取模
auto remainder = 5_s % 2_s;   // 1s

// 负数
auto negated = -d1;           // -5s

// 复合赋值
d1 += d2;
d1 -= d2;
d1 *= 2;
d1 /= 2;
```

### Duration比较

```cpp
auto d1 = 5_s;
auto d2 = 300_ms;

if (d1 > d2) { /* ... */ }
if (d1 == d2) { /* ... */ }
if (d1 != d2) { /* ... */ }
```

### 单位转换

```cpp
auto d = 5_s;

int64_t ns = d.to_nanoseconds();      // 5000000000
int64_t us = d.to_microseconds();     // 5000000
int64_t ms = d.to_milliseconds();     // 5000
int64_t s = d.to_seconds();           // 5
int64_t min = d.to_minutes();         // 0
int64_t h = d.to_hours();             // 0

double s_double = d.to_seconds_double();      // 5.0
double ms_double = d.to_milliseconds_double(); // 5000.0
```

### 实用方法

```cpp
auto d = -5_s;

auto abs_d = d.abs();         // 5s
bool is_neg = d.is_negative(); // true
bool is_zero = d.is_zero();   // false
```

## TimePoint（时间点）

TimePoint类表示一个具体的时刻，内部使用Unix纪元（1970-01-01 00:00:00 UTC）以来的纳秒数。

### 获取当前时间点

```cpp
auto now = SystemClock::now();
auto steady_now = SteadyClock::now();
auto high_res_now = HighResolutionClock::now();
```

### 创建TimePoint

```cpp
// 从纪元开始的秒数
auto tp1 = TimePoint::from_seconds_since_epoch(1609459200); // 2021-01-01 00:00:00 UTC
auto tp2 = TimePoint::from_nanoseconds_since_epoch(1609459200000000000);

// 获取纪元时间点
auto epoch = TimePoint::epoch();
```

### TimePoint运算

```cpp
auto now = SystemClock::now();

// 加减Duration
auto future = now + 1_h;
auto past = now - 30_min;

// 计算两个TimePoint的差值
Duration diff = future - past;   // 1h 30min

// 复合赋值
now += 1_h;
now -= 30_min;
```

### TimePoint比较

```cpp
auto tp1 = SystemClock::now();
auto tp2 = tp1 + 1_s;

if (tp2 > tp1) { /* ... */ }
if (tp1 == tp2) { /* ... */ }
```

## Clock（时钟）

TimeLib提供三种时钟类型：

### SystemClock - 系统时钟
表示系统的实时时钟（wall-clock time），可能会受到系统时间调整的影响。

```cpp
auto now = SystemClock::now();

// 与time_t互操作
std::time_t t = SystemClock::to_time_t(now);
auto tp = SystemClock::from_time_t(t);
```

### SteadyClock - 稳定时钟
单调递增，不受系统时间调整影响，适合测量时间间隔。

```cpp
auto start = SteadyClock::now();
// ... 执行一些操作 ...
auto end = SteadyClock::now();
auto elapsed = end - start;
```

### HighResolutionClock - 高精度时钟
提供最高精度的时钟，通常是SteadyClock或SystemClock的别名。

```cpp
auto now = HighResolutionClock::now();
```

## DateTime（日历时间）

DateTime类表示年月日时分秒的日历时间。

### 创建DateTime

```cpp
// 获取当前时间
auto now = DateTime::now();          // 本地时间
auto utc_now = DateTime::now_utc();  // UTC时间

// 创建特定日期时间
auto dt = DateTime(2024, 1, 1, 12, 0, 0);  // 2024-01-01 12:00:00

// 从TimePoint创建
auto tp = SystemClock::now();
auto dt_from_tp = DateTime::from_timepoint(tp, true);  // true表示本地时间
```

### 访问日期时间组件

```cpp
auto dt = DateTime::now();

int year = dt.year();           // 例如: 2024
int month = dt.month();         // 1-12
int day = dt.day();             // 1-31
int hour = dt.hour();           // 0-23
int minute = dt.minute();       // 0-59
int second = dt.second();       // 0-59
int nano = dt.nanosecond();     // 0-999999999
```

### 修改日期时间

```cpp
auto dt = DateTime::now();

dt.set_year(2025);
dt.set_month(12);
dt.set_day(25);
dt.set_hour(18);
dt.set_minute(30);
dt.set_second(0);
```

### 日历计算

```cpp
auto dt = DateTime::now();

// 星期几
Weekday wd = dt.weekday();  // Sunday, Monday, ...

// 一年中的第几天
int doy = dt.day_of_year(); // 1-366

// 本月有多少天
int dim = dt.days_in_month(); // 28-31

// 是否闰年
bool is_leap = dt.is_leap_year();
bool is_leap_2024 = DateTime::is_leap_year(2024);
```

### 格式化输出

```cpp
auto dt = DateTime::now();

// 标准格式
std::string str = dt.to_string();       // "2024-01-01 12:00:00"
std::string iso = dt.to_iso8601();      // "2024-01-01T12:00:00"

// 自定义格式（使用strftime格式）
std::string custom = dt.format("%Y年%m月%d日 %H:%M:%S");
std::string date_only = dt.format("%Y-%m-%d");
std::string time_only = dt.format("%H:%M:%S");
```

常用格式说明符：
- `%Y` - 4位数年份 (2024)
- `%m` - 2位数月份 (01-12)
- `%d` - 2位数日期 (01-31)
- `%H` - 24小时制小时 (00-23)
- `%M` - 分钟 (00-59)
- `%S` - 秒 (00-59)
- `%A` - 星期全称 (Monday)
- `%a` - 星期缩写 (Mon)
- `%B` - 月份全称 (January)
- `%b` - 月份缩写 (Jan)

### DateTime运算

```cpp
auto dt = DateTime::now();

// 加减Duration
auto tomorrow = dt + 1_d;
auto yesterday = dt - 1_d;
auto next_hour = dt + 1_h;

// 计算两个DateTime的差值
auto dt1 = DateTime(2024, 1, 1);
auto dt2 = DateTime(2024, 1, 2);
Duration diff = dt2 - dt1;  // 1天
```

### 解析字符串

```cpp
// 从字符串解析DateTime
auto dt = DateTime::parse("2024-01-01 12:00:00", "%Y-%m-%d %H:%M:%S");
```

## TimeZone（时区）

TimeZone类处理UTC和本地时间之间的转换。

### 创建时区

```cpp
// UTC时区
auto utc = TimeZone::utc();

// 本地时区
auto local = TimeZone::local();

// 从偏移创建
auto tokyo = TimeZone::from_offset(9, 0);     // UTC+9
auto new_york = TimeZone::from_offset(-5, 0); // UTC-5
```

### 时区转换

```cpp
auto local_tz = TimeZone::local();
auto utc_tz = TimeZone::utc();

// TimePoint转换
auto local_tp = SystemClock::now();
auto utc_tp = local_tz.to_utc(local_tp);

// DateTime转换
auto local_dt = DateTime::now();
auto utc_dt = local_tz.to_utc(local_dt);

std::cout << "本地时间: " << local_dt << std::endl;
std::cout << "UTC时间: " << utc_dt << std::endl;
```

### 时区信息

```cpp
auto tz = TimeZone::local();

std::string name = tz.name();           // 例如: "UTC+08:00"
std::string abbr = tz.abbreviation();   // 例如: "CST"
int hours = tz.offset_hours();          // 例如: 8
int minutes = tz.offset_minutes();      // 例如: 0
```

## Sleep（睡眠）

TimeLib提供线程睡眠功能。

### 睡眠指定时间段

```cpp
// 睡眠500毫秒
sleep_for(500_ms);

// 睡眠1秒
sleep_for(1_s);

// 睡眠2分钟
sleep_for(2_min);
```

### 睡眠直到指定时间点

```cpp
// 计算目标时间点
auto wake_time = SystemClock::now() + 1_h;

// 睡眠直到该时间点
sleep_until(wake_time);
```

### 高精度忙等待

```cpp
// 使用忙等待实现高精度延迟（适合非常短的延迟）
busy_sleep_for(10_us);  // 10微秒
```

### 让出CPU时间片

```cpp
// 让出当前线程的CPU时间片
yield();
```

## Timer（计时器）

TimeLib提供简单易用的计时器功能。

### 基本Timer

```cpp
Timer timer;

// ... 执行一些操作 ...

Duration elapsed = timer.elapsed();
double seconds = timer.elapsed_seconds();
double milliseconds = timer.elapsed_milliseconds();

std::cout << "耗时: " << elapsed << std::endl;

// 重置计时器
timer.reset();
```

### ScopedTimer（作用域计时器）

```cpp
void expensive_function() {
    ScopedTimer timer([](const Duration& d) {
        std::cout << "函数耗时: " << d << std::endl;
    });
    
    // ... 函数代码 ...
    
    // 离开作用域时自动输出耗时
}
```

### 计时宏

```cpp
TIMELIB_MEASURE("某个操作", {
    // ... 要测量的代码 ...
    sleep_for(100_ms);
});
// 输出: "某个操作 took: 100ms"
```

### 实用函数

```cpp
// 计算已过时间
auto start = SystemClock::now();
// ... 执行操作 ...
auto elapsed = elapsed_since(start);

// 计算两个时间点的间隔
auto tp1 = SystemClock::now();
auto tp2 = tp1 + 1_s;
auto diff = elapsed(tp1, tp2);
```

## 最佳实践

### 1. 选择合适的时钟

```cpp
// 用于日志、时间戳等需要wall-clock时间
auto now = SystemClock::now();

// 用于性能测量、超时检测（不受系统时间调整影响）
auto start = SteadyClock::now();
// ... 代码 ...
auto elapsed = SteadyClock::now() - start;

// 用于高精度测量
auto precise_start = HighResolutionClock::now();
```

### 2. 使用字面量提高可读性

```cpp
// 推荐
auto timeout = 30_s;
auto interval = 100_ms;

// 不推荐
auto timeout = Duration::seconds(30);
auto interval = Duration::milliseconds(100);
```

### 3. constexpr用于编译时计算

```cpp
// 编译时计算
constexpr auto one_day = 24_h;
constexpr auto one_week = 7 * one_day;
constexpr bool fast_enough = (100_ms < 1_s);
```

### 4. 避免频繁调用now()

```cpp
// 不好：每次都调用now()
for (int i = 0; i < 1000; ++i) {
    auto now = SystemClock::now();  // 重复调用开销大
    // ...
}

// 好：复用时间点
auto now = SystemClock::now();
for (int i = 0; i < 1000; ++i) {
    // 使用now
}
```

### 5. 使用SteadyClock测量性能

```cpp
// 推荐：使用SteadyClock
auto start = SteadyClock::now();
expensive_operation();
auto elapsed = SteadyClock::now() - start;

// 不推荐：使用SystemClock（可能被系统时间调整影响）
auto start = SystemClock::now();
expensive_operation();
auto elapsed = SystemClock::now() - start;  // 可能不准确
```

### 6. DateTime vs TimePoint

```cpp
// 需要人类可读的日期时间 -> 使用DateTime
auto dt = DateTime::now();
std::cout << dt.format("%Y-%m-%d") << std::endl;

// 需要时间点用于计算 -> 使用TimePoint
auto start = SystemClock::now();
auto end = start + 1_h;
auto diff = end - start;
```

### 7. 异常安全的计时

```cpp
void risky_operation() {
    Timer timer;
    try {
        // 可能抛出异常的代码
        do_something();
    } catch (...) {
        std::cerr << "操作失败，耗时: " << timer.elapsed() << std::endl;
        throw;
    }
    std::cout << "操作成功，耗时: " << timer.elapsed() << std::endl;
}
```

### 8. 与std::chrono互操作

```cpp
// 从std::chrono转换到TimeLib
auto chrono_duration = std::chrono::seconds(5);
auto timelib_duration = Duration::from_chrono(chrono_duration);

// 从TimeLib转换到std::chrono
auto timelib_duration = 5_s;
auto chrono_duration = timelib_duration.to_chrono<int64_t, std::ratio<1>>();
```

## 性能提示

1. **内联函数**：所有关键函数都标记为`inline`或`constexpr`，编译器可以进行优化
2. **零开销抽象**：Duration和TimePoint只是简单的int64_t包装，没有额外开销
3. **编译时计算**：尽量使用`constexpr`进行编译时计算
4. **避免格式化**：`DateTime::format()`相对较慢，只在需要时使用
5. **选择合适的精度**：如果不需要纳秒精度，可以使用较低精度的单位

## 线程安全

- 所有const成员函数都是线程安全的
- 非const成员函数（修改状态的函数）不是线程安全的
- 静态函数如`Clock::now()`是线程安全的
- 如果多个线程需要修改同一个Duration/TimePoint/DateTime对象，需要外部同步

## 完整示例

```cpp
#include "timelib/timelib.h"
#include <iostream>

using namespace timelib;
using namespace timelib::literals;

int main() {
    // 获取当前时间并格式化
    auto now = DateTime::now();
    std::cout << "当前时间: " << now.format("%Y-%m-%d %H:%M:%S") << std::endl;
    std::cout << "星期: " << now.weekday() << std::endl;
    
    // 计算未来时间
    auto meeting_time = now + 2_h + 30_min;
    std::cout << "会议时间: " << meeting_time << std::endl;
    
    // 性能测量
    Timer timer;
    sleep_for(100_ms);
    std::cout << "实际睡眠时间: " << timer.elapsed() << std::endl;
    
    // 倒计时
    auto target = SystemClock::now() + 5_s;
    while (SystemClock::now() < target) {
        auto remaining = target - SystemClock::now();
        std::cout << "剩余时间: " << remaining << "\r" << std::flush;
        sleep_for(100_ms);
    }
    std::cout << "\n倒计时结束！" << std::endl;
    
    return 0;
}
```

