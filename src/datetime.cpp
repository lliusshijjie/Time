#include "timelib/datetime.h"
#include "timelib/clock.h"
#include <sstream>
#include <iomanip>
#include <ctime>
#include <cmath>

namespace timelib {

// 辅助函数：判断闰年
bool DateTime::is_leap_year(int year) noexcept {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

bool DateTime::is_leap_year() const noexcept {
    return is_leap_year(year_);
}

// 辅助函数：获取某月的天数
static int get_days_in_month(int year, int month) noexcept {
    static const int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (month == 2 && DateTime::is_leap_year(year)) {
        return 29;
    }
    return days[month - 1];
}

// 构造函数
DateTime::DateTime() noexcept 
    : year_(1970), month_(1), day_(1)
    , hour_(0), minute_(0), second_(0), nanosecond_(0)
    , is_local_(false) {
}

DateTime::DateTime(int year, int month, int day, 
                   int hour, int minute, int second, int nanosecond) noexcept
    : year_(year), month_(month), day_(day)
    , hour_(hour), minute_(minute), second_(second), nanosecond_(nanosecond)
    , is_local_(true) {
    normalize();
}

DateTime::DateTime(const TimePoint& tp, bool local) noexcept 
    : is_local_(local) {
    std::time_t t = tp.seconds_since_epoch();
    std::tm tm_struct;
    
    if (local) {
#ifdef _WIN32
        localtime_s(&tm_struct, &t);
#else
        localtime_r(&t, &tm_struct);
#endif
    } else {
#ifdef _WIN32
        gmtime_s(&tm_struct, &t);
#else
        gmtime_r(&t, &tm_struct);
#endif
    }
    
    year_ = tm_struct.tm_year + 1900;
    month_ = tm_struct.tm_mon + 1;
    day_ = tm_struct.tm_mday;
    hour_ = tm_struct.tm_hour;
    minute_ = tm_struct.tm_min;
    second_ = tm_struct.tm_sec;
    nanosecond_ = static_cast<int>(tp.nanoseconds_since_epoch() % 1000000000);
}

// 静态工厂方法
DateTime DateTime::now() noexcept {
    return DateTime(SystemClock::now(), true);
}

DateTime DateTime::now_utc() noexcept {
    return DateTime(SystemClock::now(), false);
}

DateTime DateTime::from_timepoint(const TimePoint& tp, bool local) noexcept {
    return DateTime(tp, local);
}

// 转换为TimePoint
TimePoint DateTime::to_timepoint() const noexcept {
    std::tm tm_struct = {};
    tm_struct.tm_year = year_ - 1900;
    tm_struct.tm_mon = month_ - 1;
    tm_struct.tm_mday = day_;
    tm_struct.tm_hour = hour_;
    tm_struct.tm_min = minute_;
    tm_struct.tm_sec = second_;
    tm_struct.tm_isdst = -1;
    
    std::time_t t;
    if (is_local_) {
        t = std::mktime(&tm_struct);
    } else {
#ifdef _WIN32
        t = _mkgmtime(&tm_struct);
#else
        t = timegm(&tm_struct);
#endif
    }
    
    int64_t ns = static_cast<int64_t>(t) * 1000000000 + nanosecond_;
    return TimePoint::from_nanoseconds_since_epoch(ns);
}

// 格式化输出
std::string DateTime::format(const std::string& fmt) const {
    std::tm tm_struct = {};
    tm_struct.tm_year = year_ - 1900;
    tm_struct.tm_mon = month_ - 1;
    tm_struct.tm_mday = day_;
    tm_struct.tm_hour = hour_;
    tm_struct.tm_min = minute_;
    tm_struct.tm_sec = second_;
    tm_struct.tm_isdst = -1;
    
    char buffer[256];
    std::strftime(buffer, sizeof(buffer), fmt.c_str(), &tm_struct);
    return std::string(buffer);
}

std::string DateTime::to_string() const {
    return format("%Y-%m-%d %H:%M:%S");
}

std::string DateTime::to_iso8601() const {
    std::ostringstream oss;
    oss << std::setfill('0')
        << std::setw(4) << year_ << '-'
        << std::setw(2) << month_ << '-'
        << std::setw(2) << day_ << 'T'
        << std::setw(2) << hour_ << ':'
        << std::setw(2) << minute_ << ':'
        << std::setw(2) << second_;
    
    if (nanosecond_ > 0) {
        oss << '.' << std::setw(9) << nanosecond_;
    }
    
    if (!is_local_) {
        oss << 'Z';
    }
    
    return oss.str();
}

// 日历计算
Weekday DateTime::weekday() const noexcept {
    // Zeller公式
    int y = year_;
    int m = month_;
    if (m < 3) {
        m += 12;
        y -= 1;
    }
    
    int c = y / 100;
    int k = y % 100;
    int h = (day_ + (13 * (m + 1)) / 5 + k + k / 4 + c / 4 - 2 * c) % 7;
    
    // 转换为Weekday枚举（0=Sunday）
    int wd = (h + 6) % 7;
    return static_cast<Weekday>(wd);
}

int DateTime::day_of_year() const noexcept {
    int doy = day_;
    for (int m = 1; m < month_; ++m) {
        doy += get_days_in_month(year_, m);
    }
    return doy;
}

int DateTime::days_in_month() const noexcept {
    return get_days_in_month(year_, month_);
}

// 时间运算
DateTime DateTime::operator+(const Duration& d) const noexcept {
    TimePoint tp = to_timepoint() + d;
    return DateTime(tp, is_local_);
}

DateTime DateTime::operator-(const Duration& d) const noexcept {
    TimePoint tp = to_timepoint() - d;
    return DateTime(tp, is_local_);
}

Duration DateTime::operator-(const DateTime& other) const noexcept {
    return to_timepoint() - other.to_timepoint();
}

DateTime& DateTime::operator+=(const Duration& d) noexcept {
    *this = *this + d;
    return *this;
}

DateTime& DateTime::operator-=(const Duration& d) noexcept {
    *this = *this - d;
    return *this;
}

// 比较运算符
bool DateTime::operator==(const DateTime& other) const noexcept {
    return year_ == other.year_ && month_ == other.month_ && day_ == other.day_ &&
           hour_ == other.hour_ && minute_ == other.minute_ && second_ == other.second_ &&
           nanosecond_ == other.nanosecond_;
}

bool DateTime::operator!=(const DateTime& other) const noexcept {
    return !(*this == other);
}

bool DateTime::operator<(const DateTime& other) const noexcept {
    if (year_ != other.year_) return year_ < other.year_;
    if (month_ != other.month_) return month_ < other.month_;
    if (day_ != other.day_) return day_ < other.day_;
    if (hour_ != other.hour_) return hour_ < other.hour_;
    if (minute_ != other.minute_) return minute_ < other.minute_;
    if (second_ != other.second_) return second_ < other.second_;
    return nanosecond_ < other.nanosecond_;
}

bool DateTime::operator<=(const DateTime& other) const noexcept {
    return *this < other || *this == other;
}

bool DateTime::operator>(const DateTime& other) const noexcept {
    return !(*this <= other);
}

bool DateTime::operator>=(const DateTime& other) const noexcept {
    return !(*this < other);
}

// 验证
bool DateTime::is_valid() const noexcept {
    if (month_ < 1 || month_ > 12) return false;
    if (day_ < 1 || day_ > get_days_in_month(year_, month_)) return false;
    if (hour_ < 0 || hour_ > 23) return false;
    if (minute_ < 0 || minute_ > 59) return false;
    if (second_ < 0 || second_ > 59) return false;
    if (nanosecond_ < 0 || nanosecond_ > 999999999) return false;
    return true;
}

// 规范化
void DateTime::normalize() noexcept {
    // 简单的规范化实现
    // 实际应用中可能需要更复杂的处理
    
    // 处理纳秒溢出
    if (nanosecond_ >= 1000000000) {
        second_ += nanosecond_ / 1000000000;
        nanosecond_ %= 1000000000;
    }
    
    // 处理秒溢出
    if (second_ >= 60) {
        minute_ += second_ / 60;
        second_ %= 60;
    }
    
    // 处理分钟溢出
    if (minute_ >= 60) {
        hour_ += minute_ / 60;
        minute_ %= 60;
    }
    
    // 处理小时溢出
    if (hour_ >= 24) {
        day_ += hour_ / 24;
        hour_ %= 24;
    }
    
    // 处理天溢出
    while (day_ > get_days_in_month(year_, month_)) {
        day_ -= get_days_in_month(year_, month_);
        month_++;
        if (month_ > 12) {
            month_ = 1;
            year_++;
        }
    }
}

// 解析（简化版本）
DateTime DateTime::parse(const std::string& str, const std::string& format) {
    // 这里提供一个简化的实现
    // 实际应用中应该使用更完善的解析器
    
    std::tm tm_struct = {};
    std::istringstream ss(str);
    ss >> std::get_time(&tm_struct, format.c_str());
    
    if (ss.fail()) {
        return DateTime();  // 返回默认DateTime
    }
    
    return DateTime(
        tm_struct.tm_year + 1900,
        tm_struct.tm_mon + 1,
        tm_struct.tm_mday,
        tm_struct.tm_hour,
        tm_struct.tm_min,
        tm_struct.tm_sec,
        0
    );
}

// 输出流支持
std::ostream& operator<<(std::ostream& os, const DateTime& dt) {
    return os << dt.to_string();
}

std::ostream& operator<<(std::ostream& os, Weekday wd) {
    static const char* names[] = {
        "Sunday", "Monday", "Tuesday", "Wednesday",
        "Thursday", "Friday", "Saturday"
    };
    return os << names[static_cast<int>(wd)];
}

std::ostream& operator<<(std::ostream& os, Month m) {
    static const char* names[] = {
        "", "January", "February", "March", "April", "May", "June",
        "July", "August", "September", "October", "November", "December"
    };
    return os << names[static_cast<int>(m)];
}

} // namespace timelib

