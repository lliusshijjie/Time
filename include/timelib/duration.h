#ifndef TIMELIB_DURATION_H
#define TIMELIB_DURATION_H

#include <cstdint>
#include <ratio>
#include <type_traits>
#include <ostream>
#include <chrono>

namespace timelib {

// 时间段类 - 表示时间间隔
// 使用纳秒作为内部表示单位，提供高精度
class Duration {
public:
    // 构造函数
    constexpr Duration() noexcept : nanoseconds_(0) {}
    constexpr explicit Duration(int64_t nanoseconds) noexcept : nanoseconds_(nanoseconds) {}

    // 静态工厂方法 - 从不同时间单位创建Duration
    static constexpr Duration nanoseconds(int64_t ns) noexcept {
        return Duration(ns);
    }

    static constexpr Duration microseconds(int64_t us) noexcept {
        return Duration(us * 1000);
    }

    static constexpr Duration milliseconds(int64_t ms) noexcept {
        return Duration(ms * 1000000);
    }

    static constexpr Duration seconds(int64_t s) noexcept {
        return Duration(s * 1000000000);
    }

    static constexpr Duration minutes(int64_t m) noexcept {
        return Duration(m * 60000000000);
    }

    static constexpr Duration hours(int64_t h) noexcept {
        return Duration(h * 3600000000000);
    }

    static constexpr Duration days(int64_t d) noexcept {
        return Duration(d * 86400000000000);
    }

    static constexpr Duration weeks(int64_t w) noexcept {
        return Duration(w * 604800000000000);
    }

    // 浮点数版本
    static constexpr Duration seconds(double s) noexcept {
        return Duration(static_cast<int64_t>(s * 1000000000.0));
    }

    static constexpr Duration milliseconds(double ms) noexcept {
        return Duration(static_cast<int64_t>(ms * 1000000.0));
    }

    // 获取时间值（不同单位）
    constexpr int64_t to_nanoseconds() const noexcept { return nanoseconds_; }
    constexpr int64_t to_microseconds() const noexcept { return nanoseconds_ / 1000; }
    constexpr int64_t to_milliseconds() const noexcept { return nanoseconds_ / 1000000; }
    constexpr int64_t to_seconds() const noexcept { return nanoseconds_ / 1000000000; }
    constexpr int64_t to_minutes() const noexcept { return nanoseconds_ / 60000000000; }
    constexpr int64_t to_hours() const noexcept { return nanoseconds_ / 3600000000000; }
    constexpr int64_t to_days() const noexcept { return nanoseconds_ / 86400000000000; }

    // 浮点数版本
    constexpr double to_seconds_double() const noexcept { 
        return static_cast<double>(nanoseconds_) / 1000000000.0; 
    }
    
    constexpr double to_milliseconds_double() const noexcept { 
        return static_cast<double>(nanoseconds_) / 1000000.0; 
    }

    // 算术运算符
    constexpr Duration operator+(const Duration& other) const noexcept {
        return Duration(nanoseconds_ + other.nanoseconds_);
    }

    constexpr Duration operator-(const Duration& other) const noexcept {
        return Duration(nanoseconds_ - other.nanoseconds_);
    }

    constexpr Duration operator*(int64_t scalar) const noexcept {
        return Duration(nanoseconds_ * scalar);
    }

    constexpr Duration operator/(int64_t scalar) const noexcept {
        return Duration(nanoseconds_ / scalar);
    }

    constexpr int64_t operator/(const Duration& other) const noexcept {
        return nanoseconds_ / other.nanoseconds_;
    }

    constexpr Duration operator%(const Duration& other) const noexcept {
        return Duration(nanoseconds_ % other.nanoseconds_);
    }

    constexpr Duration operator-() const noexcept {
        return Duration(-nanoseconds_);
    }

    // 复合赋值运算符
    constexpr Duration& operator+=(const Duration& other) noexcept {
        nanoseconds_ += other.nanoseconds_;
        return *this;
    }

    constexpr Duration& operator-=(const Duration& other) noexcept {
        nanoseconds_ -= other.nanoseconds_;
        return *this;
    }

    constexpr Duration& operator*=(int64_t scalar) noexcept {
        nanoseconds_ *= scalar;
        return *this;
    }

    constexpr Duration& operator/=(int64_t scalar) noexcept {
        nanoseconds_ /= scalar;
        return *this;
    }

    // 比较运算符
    constexpr bool operator==(const Duration& other) const noexcept {
        return nanoseconds_ == other.nanoseconds_;
    }

    constexpr bool operator!=(const Duration& other) const noexcept {
        return nanoseconds_ != other.nanoseconds_;
    }

    constexpr bool operator<(const Duration& other) const noexcept {
        return nanoseconds_ < other.nanoseconds_;
    }

    constexpr bool operator<=(const Duration& other) const noexcept {
        return nanoseconds_ <= other.nanoseconds_;
    }

    constexpr bool operator>(const Duration& other) const noexcept {
        return nanoseconds_ > other.nanoseconds_;
    }

    constexpr bool operator>=(const Duration& other) const noexcept {
        return nanoseconds_ >= other.nanoseconds_;
    }

    // 实用方法
    constexpr Duration abs() const noexcept {
        return Duration(nanoseconds_ < 0 ? -nanoseconds_ : nanoseconds_);
    }

    constexpr bool is_zero() const noexcept {
        return nanoseconds_ == 0;
    }

    constexpr bool is_negative() const noexcept {
        return nanoseconds_ < 0;
    }

    // 与std::chrono互操作
    template<typename Rep, typename Period>
    static Duration from_chrono(const std::chrono::duration<Rep, Period>& d) {
        return Duration(std::chrono::duration_cast<std::chrono::nanoseconds>(d).count());
    }

    template<typename Rep, typename Period>
    std::chrono::duration<Rep, Period> to_chrono() const {
        return std::chrono::duration_cast<std::chrono::duration<Rep, Period>>(
            std::chrono::nanoseconds(nanoseconds_));
    }

private:
    int64_t nanoseconds_;
};

// 友元运算符（标量在左边）
inline constexpr Duration operator*(int64_t scalar, const Duration& d) noexcept {
    return d * scalar;
}

// 输出流支持
inline std::ostream& operator<<(std::ostream& os, const Duration& d) {
    int64_t ns = d.to_nanoseconds();
    
    if (ns == 0) {
        return os << "0s";
    }

    bool negative = ns < 0;
    if (negative) {
        os << "-";
        ns = -ns;
    }

    bool first = true;
    
    // 天
    if (ns >= 86400000000000) {
        os << (ns / 86400000000000) << "d";
        ns %= 86400000000000;
        first = false;
    }
    
    // 小时
    if (ns >= 3600000000000) {
        if (!first) os << " ";
        os << (ns / 3600000000000) << "h";
        ns %= 3600000000000;
        first = false;
    }
    
    // 分钟
    if (ns >= 60000000000) {
        if (!first) os << " ";
        os << (ns / 60000000000) << "min";
        ns %= 60000000000;
        first = false;
    }
    
    // 秒
    if (ns >= 1000000000) {
        if (!first) os << " ";
        os << (ns / 1000000000) << "s";
        ns %= 1000000000;
        first = false;
    }
    
    // 毫秒
    if (ns >= 1000000) {
        if (!first) os << " ";
        os << (ns / 1000000) << "ms";
        ns %= 1000000;
        first = false;
    }
    
    // 微秒
    if (ns >= 1000) {
        if (!first) os << " ";
        os << (ns / 1000) << "us";
        ns %= 1000;
        first = false;
    }
    
    // 纳秒
    if (ns > 0) {
        if (!first) os << " ";
        os << ns << "ns";
    }
    
    return os;
}

// 字面量
namespace literals {
    constexpr Duration operator""_ns(unsigned long long ns) {
        return Duration::nanoseconds(static_cast<int64_t>(ns));
    }

    constexpr Duration operator""_us(unsigned long long us) {
        return Duration::microseconds(static_cast<int64_t>(us));
    }

    constexpr Duration operator""_ms(unsigned long long ms) {
        return Duration::milliseconds(static_cast<int64_t>(ms));
    }

    constexpr Duration operator""_s(unsigned long long s) {
        return Duration::seconds(static_cast<int64_t>(s));
    }

    constexpr Duration operator""_min(unsigned long long m) {
        return Duration::minutes(static_cast<int64_t>(m));
    }

    constexpr Duration operator""_h(unsigned long long h) {
        return Duration::hours(static_cast<int64_t>(h));
    }

    constexpr Duration operator""_d(unsigned long long d) {
        return Duration::days(static_cast<int64_t>(d));
    }

    // 浮点数字面量
    constexpr Duration operator""_s(long double s) {
        return Duration::seconds(static_cast<double>(s));
    }

    constexpr Duration operator""_ms(long double ms) {
        return Duration::milliseconds(static_cast<double>(ms));
    }
}

} // namespace timelib

#endif // TIMELIB_DURATION_H

