# TimeLib API 参考文档

## 目录
- [Duration](#duration)
- [TimePoint](#timepoint)
- [Clock](#clock)
- [DateTime](#datetime)
- [TimeZone](#timezone)
- [Sleep](#sleep)
- [Timer](#timer)
- [Literals](#literals)

---

## Duration

表示一段时间间隔。内部使用纳秒（int64_t）作为存储单位。

### 构造函数

```cpp
constexpr Duration() noexcept;
constexpr explicit Duration(int64_t nanoseconds) noexcept;
```

### 静态工厂方法

```cpp
static constexpr Duration nanoseconds(int64_t ns) noexcept;
static constexpr Duration microseconds(int64_t us) noexcept;
static constexpr Duration milliseconds(int64_t ms) noexcept;
static constexpr Duration seconds(int64_t s) noexcept;
static constexpr Duration minutes(int64_t m) noexcept;
static constexpr Duration hours(int64_t h) noexcept;
static constexpr Duration days(int64_t d) noexcept;
static constexpr Duration weeks(int64_t w) noexcept;

// 浮点数版本
static constexpr Duration seconds(double s) noexcept;
static constexpr Duration milliseconds(double ms) noexcept;
```

### 单位转换

```cpp
constexpr int64_t to_nanoseconds() const noexcept;
constexpr int64_t to_microseconds() const noexcept;
constexpr int64_t to_milliseconds() const noexcept;
constexpr int64_t to_seconds() const noexcept;
constexpr int64_t to_minutes() const noexcept;
constexpr int64_t to_hours() const noexcept;
constexpr int64_t to_days() const noexcept;

constexpr double to_seconds_double() const noexcept;
constexpr double to_milliseconds_double() const noexcept;
```

### 算术运算

```cpp
constexpr Duration operator+(const Duration& other) const noexcept;
constexpr Duration operator-(const Duration& other) const noexcept;
constexpr Duration operator*(int64_t scalar) const noexcept;
constexpr Duration operator/(int64_t scalar) const noexcept;
constexpr int64_t operator/(const Duration& other) const noexcept;
constexpr Duration operator%(const Duration& other) const noexcept;
constexpr Duration operator-() const noexcept;

constexpr Duration& operator+=(const Duration& other) noexcept;
constexpr Duration& operator-=(const Duration& other) noexcept;
constexpr Duration& operator*=(int64_t scalar) noexcept;
constexpr Duration& operator/=(int64_t scalar) noexcept;
```

### 比较运算

```cpp
constexpr bool operator==(const Duration& other) const noexcept;
constexpr bool operator!=(const Duration& other) const noexcept;
constexpr bool operator<(const Duration& other) const noexcept;
constexpr bool operator<=(const Duration& other) const noexcept;
constexpr bool operator>(const Duration& other) const noexcept;
constexpr bool operator>=(const Duration& other) const noexcept;
```

### 实用方法

```cpp
constexpr Duration abs() const noexcept;
constexpr bool is_zero() const noexcept;
constexpr bool is_negative() const noexcept;
```

### 与std::chrono互操作

```cpp
template<typename Rep, typename Period>
static Duration from_chrono(const std::chrono::duration<Rep, Period>& d);

template<typename Rep, typename Period>
std::chrono::duration<Rep, Period> to_chrono() const;
```

---

## TimePoint

表示一个具体的时刻。内部使用Unix纪元以来的纳秒数（int64_t）。

### 构造函数

```cpp
constexpr TimePoint() noexcept;
constexpr explicit TimePoint(int64_t nanoseconds_since_epoch) noexcept;
```

### 静态工厂方法

```cpp
static constexpr TimePoint epoch() noexcept;
static constexpr TimePoint from_nanoseconds_since_epoch(int64_t ns) noexcept;
static constexpr TimePoint from_seconds_since_epoch(int64_t s) noexcept;
static constexpr TimePoint from_seconds_since_epoch(double s) noexcept;
```

### 访问器

```cpp
constexpr Duration time_since_epoch() const noexcept;
constexpr int64_t nanoseconds_since_epoch() const noexcept;
constexpr int64_t seconds_since_epoch() const noexcept;
constexpr double seconds_since_epoch_double() const noexcept;
```

### 算术运算

```cpp
constexpr TimePoint operator+(const Duration& d) const noexcept;
constexpr TimePoint operator-(const Duration& d) const noexcept;
constexpr Duration operator-(const TimePoint& other) const noexcept;

constexpr TimePoint& operator+=(const Duration& d) noexcept;
constexpr TimePoint& operator-=(const Duration& d) noexcept;
```

### 比较运算

```cpp
constexpr bool operator==(const TimePoint& other) const noexcept;
constexpr bool operator!=(const TimePoint& other) const noexcept;
constexpr bool operator<(const TimePoint& other) const noexcept;
constexpr bool operator<=(const TimePoint& other) const noexcept;
constexpr bool operator>(const TimePoint& other) const noexcept;
constexpr bool operator>=(const TimePoint& other) const noexcept;
```

### 与std::chrono互操作

```cpp
template<typename Clock, typename Duration>
static TimePoint from_chrono(const std::chrono::time_point<Clock, Duration>& tp);

template<typename Clock>
std::chrono::time_point<Clock> to_chrono() const;
```

---

## Clock

提供当前时间点的时钟类。

### SystemClock

系统时钟，表示实时时钟（wall-clock time）。

```cpp
class SystemClock {
public:
    static constexpr bool is_steady = false;
    
    static TimePoint now() noexcept;
    static TimePoint from_time_t(std::time_t t) noexcept;
    static std::time_t to_time_t(const TimePoint& tp) noexcept;
};
```

### SteadyClock

稳定时钟，单调递增，不受系统时间调整影响。

```cpp
class SteadyClock {
public:
    static constexpr bool is_steady = true;
    
    static TimePoint now() noexcept;
};
```

### HighResolutionClock

高精度时钟，提供最高精度。

```cpp
class HighResolutionClock {
public:
    static constexpr bool is_steady = SteadyClock::is_steady;
    
    static TimePoint now() noexcept;
};
```

---

## DateTime

表示日历时间（年月日时分秒）。

### 枚举类型

```cpp
enum class Weekday {
    Sunday = 0, Monday = 1, Tuesday = 2, Wednesday = 3,
    Thursday = 4, Friday = 5, Saturday = 6
};

enum class Month {
    January = 1, February = 2, March = 3, April = 4,
    May = 5, June = 6, July = 7, August = 8,
    September = 9, October = 10, November = 11, December = 12
};
```

### 构造函数

```cpp
DateTime() noexcept;
DateTime(int year, int month, int day, 
         int hour = 0, int minute = 0, int second = 0, 
         int nanosecond = 0) noexcept;
explicit DateTime(const TimePoint& tp, bool local = true) noexcept;
```

### 静态工厂方法

```cpp
static DateTime now() noexcept;
static DateTime now_utc() noexcept;
static DateTime from_timepoint(const TimePoint& tp, bool local = true) noexcept;
static DateTime parse(const std::string& str, const std::string& format);
```

### 访问器

```cpp
int year() const noexcept;
int month() const noexcept;
int day() const noexcept;
int hour() const noexcept;
int minute() const noexcept;
int second() const noexcept;
int nanosecond() const noexcept;
```

### 设置器

```cpp
void set_year(int year) noexcept;
void set_month(int month) noexcept;
void set_day(int day) noexcept;
void set_hour(int hour) noexcept;
void set_minute(int minute) noexcept;
void set_second(int second) noexcept;
void set_nanosecond(int nanosecond) noexcept;
```

### 转换

```cpp
TimePoint to_timepoint() const noexcept;
std::string format(const std::string& fmt) const;
std::string to_string() const;
std::string to_iso8601() const;
```

### 日历计算

```cpp
Weekday weekday() const noexcept;
int day_of_year() const noexcept;
int days_in_month() const noexcept;
bool is_leap_year() const noexcept;
static bool is_leap_year(int year) noexcept;
```

### 算术运算

```cpp
DateTime operator+(const Duration& d) const noexcept;
DateTime operator-(const Duration& d) const noexcept;
Duration operator-(const DateTime& other) const noexcept;

DateTime& operator+=(const Duration& d) noexcept;
DateTime& operator-=(const Duration& d) noexcept;
```

### 比较运算

```cpp
bool operator==(const DateTime& other) const noexcept;
bool operator!=(const DateTime& other) const noexcept;
bool operator<(const DateTime& other) const noexcept;
bool operator<=(const DateTime& other) const noexcept;
bool operator>(const DateTime& other) const noexcept;
bool operator>=(const DateTime& other) const noexcept;
```

### 验证

```cpp
bool is_valid() const noexcept;
```

---

## TimeZone

处理时区和UTC/本地时间转换。

### 构造函数

```cpp
TimeZone() noexcept;
explicit TimeZone(const Duration& offset) noexcept;
```

### 静态工厂方法

```cpp
static TimeZone utc() noexcept;
static TimeZone local() noexcept;
static TimeZone from_offset(int hours, int minutes = 0) noexcept;
```

### 访问器

```cpp
Duration offset() const noexcept;
int offset_hours() const noexcept;
int offset_minutes() const noexcept;
std::string name() const;
std::string abbreviation() const;
```

### 时间转换

```cpp
TimePoint to_utc(const TimePoint& local_time) const noexcept;
TimePoint to_local(const TimePoint& utc_time) const noexcept;
DateTime to_utc(const DateTime& local_time) const noexcept;
DateTime to_local(const DateTime& utc_time) const noexcept;
```

### 比较运算

```cpp
bool operator==(const TimeZone& other) const noexcept;
bool operator!=(const TimeZone& other) const noexcept;
```

---

## Sleep

线程睡眠和定时功能。

```cpp
void sleep_for(const Duration& duration);
void sleep_until(const TimePoint& time_point);
void busy_sleep_for(const Duration& duration);
void yield();
```

---

## Timer

性能测量计时器。

### Timer

```cpp
class Timer {
public:
    Timer();
    
    void reset();
    Duration elapsed() const;
    double elapsed_seconds() const;
    double elapsed_milliseconds() const;
};
```

### ScopedTimer

```cpp
class ScopedTimer {
public:
    using Callback = void(*)(const Duration&);
    
    explicit ScopedTimer(Callback callback);
    ~ScopedTimer();
    
    ScopedTimer(const ScopedTimer&) = delete;
    ScopedTimer& operator=(const ScopedTimer&) = delete;
};
```

### 实用函数

```cpp
Duration elapsed(const TimePoint& start, const TimePoint& end);
Duration elapsed_since(const TimePoint& start);
```

### 宏

```cpp
TIMELIB_MEASURE(name, code)
```

---

## Literals

用户定义字面量，位于`timelib::literals`命名空间中。

```cpp
namespace timelib::literals {
    constexpr Duration operator""_ns(unsigned long long ns);
    constexpr Duration operator""_us(unsigned long long us);
    constexpr Duration operator""_ms(unsigned long long ms);
    constexpr Duration operator""_s(unsigned long long s);
    constexpr Duration operator""_min(unsigned long long m);
    constexpr Duration operator""_h(unsigned long long h);
    constexpr Duration operator""_d(unsigned long long d);
    
    // 浮点数版本
    constexpr Duration operator""_s(long double s);
    constexpr Duration operator""_ms(long double ms);
}
```

使用示例：

```cpp
using namespace timelib::literals;

auto d1 = 5_s;        // 5秒
auto d2 = 300_ms;     // 300毫秒
auto d3 = 2.5_s;      // 2.5秒
auto d4 = 1_h + 30_min; // 1小时30分钟
```

---

## 版本信息

```cpp
constexpr int VERSION_MAJOR = 1;
constexpr int VERSION_MINOR = 0;
constexpr int VERSION_PATCH = 0;

const char* version_string();  // 返回 "1.0.0"
```

---

## 线程安全

- 所有`const`成员函数都是线程安全的
- 非`const`成员函数不是线程安全的
- 静态函数（如`Clock::now()`）是线程安全的
- 多线程修改同一对象需要外部同步

## 性能特性

- **零开销抽象**：Duration和TimePoint只是int64_t的包装
- **内联函数**：所有关键函数都是inline或constexpr
- **编译时优化**：大量使用constexpr支持编译时计算
- **高效实现**：避免不必要的内存分配和拷贝

## 平台支持

- **Windows**：完全支持（MSVC）
- **Linux**：完全支持（GCC, Clang）
- **macOS**：完全支持（Clang）
- **标准**：C++17或更高

## 依赖

- C++17标准库
- 标准时间库（`<chrono>`, `<ctime>`）
- 线程库（`<thread>`）

## 错误处理

TimeLib使用以下错误处理策略：

1. **不抛出异常**：大多数函数标记为`noexcept`
2. **边界检查**：在Debug模式下进行断言检查
3. **合理默认值**：无效输入返回合理的默认值
4. **验证函数**：提供`is_valid()`等验证函数

