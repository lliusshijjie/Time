#ifndef TIMELIB_DATETIME_H
#define TIMELIB_DATETIME_H

#include "timepoint.h"
#include "duration.h"
#include <string>
#include <ctime>

namespace timelib {

// 星期枚举
enum class Weekday {
    Sunday = 0,
    Monday = 1,
    Tuesday = 2,
    Wednesday = 3,
    Thursday = 4,
    Friday = 5,
    Saturday = 6
};

// 月份枚举
enum class Month {
    January = 1,
    February = 2,
    March = 3,
    April = 4,
    May = 5,
    June = 6,
    July = 7,
    August = 8,
    September = 9,
    October = 10,
    November = 11,
    December = 12
};

// 日历时间类 - 表示年月日时分秒
class DateTime {
public:
    // 构造函数
    DateTime() noexcept;
    DateTime(int year, int month, int day, 
             int hour = 0, int minute = 0, int second = 0, 
             int nanosecond = 0) noexcept;
    
    explicit DateTime(const TimePoint& tp, bool local = true) noexcept;

    // 静态工厂方法
    static DateTime now() noexcept;
    static DateTime now_utc() noexcept;
    static DateTime from_timepoint(const TimePoint& tp, bool local = true) noexcept;
    
    // 从日期字符串解析
    static DateTime parse(const std::string& str, const std::string& format);

    // 访问器
    int year() const noexcept { return year_; }
    int month() const noexcept { return month_; }
    int day() const noexcept { return day_; }
    int hour() const noexcept { return hour_; }
    int minute() const noexcept { return minute_; }
    int second() const noexcept { return second_; }
    int nanosecond() const noexcept { return nanosecond_; }
    
    // 设置器
    void set_year(int year) noexcept { year_ = year; }
    void set_month(int month) noexcept { month_ = month; }
    void set_day(int day) noexcept { day_ = day; }
    void set_hour(int hour) noexcept { hour_ = hour; }
    void set_minute(int minute) noexcept { minute_ = minute; }
    void set_second(int second) noexcept { second_ = second; }
    void set_nanosecond(int nanosecond) noexcept { nanosecond_ = nanosecond; }

    // 转换为TimePoint
    TimePoint to_timepoint() const noexcept;
    
    // 格式化输出
    std::string format(const std::string& fmt) const;
    std::string to_string() const;
    std::string to_iso8601() const;

    // 日历计算
    Weekday weekday() const noexcept;
    int day_of_year() const noexcept;
    int days_in_month() const noexcept;
    
    // 闰年判断
    bool is_leap_year() const noexcept;
    static bool is_leap_year(int year) noexcept;

    // 时间运算
    DateTime operator+(const Duration& d) const noexcept;
    DateTime operator-(const Duration& d) const noexcept;
    Duration operator-(const DateTime& other) const noexcept;

    DateTime& operator+=(const Duration& d) noexcept;
    DateTime& operator-=(const Duration& d) noexcept;

    // 比较运算符
    bool operator==(const DateTime& other) const noexcept;
    bool operator!=(const DateTime& other) const noexcept;
    bool operator<(const DateTime& other) const noexcept;
    bool operator<=(const DateTime& other) const noexcept;
    bool operator>(const DateTime& other) const noexcept;
    bool operator>=(const DateTime& other) const noexcept;

    // 验证
    bool is_valid() const noexcept;

private:
    int year_;
    int month_;       // 1-12
    int day_;         // 1-31
    int hour_;        // 0-23
    int minute_;      // 0-59
    int second_;      // 0-59
    int nanosecond_;  // 0-999999999
    bool is_local_;   // true表示本地时间，false表示UTC

    void normalize() noexcept;
    
    friend class TimeZone;
};

// 输出流支持
std::ostream& operator<<(std::ostream& os, const DateTime& dt);
std::ostream& operator<<(std::ostream& os, Weekday wd);
std::ostream& operator<<(std::ostream& os, Month m);

} // namespace timelib

#endif // TIMELIB_DATETIME_H

