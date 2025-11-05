#ifndef TIMELIB_TIMEPOINT_H
#define TIMELIB_TIMEPOINT_H

#include "duration.h"
#include <chrono>
#include <ostream>

namespace timelib {

// 时间点类 - 表示一个具体的时刻
// 内部使用Unix纪元（1970-01-01 00:00:00 UTC）以来的纳秒数
class TimePoint {
public:
    // 构造函数
    constexpr TimePoint() noexcept : nanoseconds_since_epoch_(0) {}
    
    constexpr explicit TimePoint(int64_t nanoseconds_since_epoch) noexcept 
        : nanoseconds_since_epoch_(nanoseconds_since_epoch) {}

    // 静态工厂方法
    static constexpr TimePoint epoch() noexcept {
        return TimePoint(0);
    }

    static constexpr TimePoint from_nanoseconds_since_epoch(int64_t ns) noexcept {
        return TimePoint(ns);
    }

    static constexpr TimePoint from_seconds_since_epoch(int64_t s) noexcept {
        return TimePoint(s * 1000000000);
    }

    static constexpr TimePoint from_seconds_since_epoch(double s) noexcept {
        return TimePoint(static_cast<int64_t>(s * 1000000000.0));
    }

    // 获取相对于纪元的时间
    constexpr Duration time_since_epoch() const noexcept {
        return Duration(nanoseconds_since_epoch_);
    }

    constexpr int64_t nanoseconds_since_epoch() const noexcept {
        return nanoseconds_since_epoch_;
    }

    constexpr int64_t seconds_since_epoch() const noexcept {
        return nanoseconds_since_epoch_ / 1000000000;
    }

    constexpr double seconds_since_epoch_double() const noexcept {
        return static_cast<double>(nanoseconds_since_epoch_) / 1000000000.0;
    }

    // 时间运算
    constexpr TimePoint operator+(const Duration& d) const noexcept {
        return TimePoint(nanoseconds_since_epoch_ + d.to_nanoseconds());
    }

    constexpr TimePoint operator-(const Duration& d) const noexcept {
        return TimePoint(nanoseconds_since_epoch_ - d.to_nanoseconds());
    }

    constexpr Duration operator-(const TimePoint& other) const noexcept {
        return Duration(nanoseconds_since_epoch_ - other.nanoseconds_since_epoch_);
    }

    // 复合赋值运算符
    constexpr TimePoint& operator+=(const Duration& d) noexcept {
        nanoseconds_since_epoch_ += d.to_nanoseconds();
        return *this;
    }

    constexpr TimePoint& operator-=(const Duration& d) noexcept {
        nanoseconds_since_epoch_ -= d.to_nanoseconds();
        return *this;
    }

    // 比较运算符
    constexpr bool operator==(const TimePoint& other) const noexcept {
        return nanoseconds_since_epoch_ == other.nanoseconds_since_epoch_;
    }

    constexpr bool operator!=(const TimePoint& other) const noexcept {
        return nanoseconds_since_epoch_ != other.nanoseconds_since_epoch_;
    }

    constexpr bool operator<(const TimePoint& other) const noexcept {
        return nanoseconds_since_epoch_ < other.nanoseconds_since_epoch_;
    }

    constexpr bool operator<=(const TimePoint& other) const noexcept {
        return nanoseconds_since_epoch_ <= other.nanoseconds_since_epoch_;
    }

    constexpr bool operator>(const TimePoint& other) const noexcept {
        return nanoseconds_since_epoch_ > other.nanoseconds_since_epoch_;
    }

    constexpr bool operator>=(const TimePoint& other) const noexcept {
        return nanoseconds_since_epoch_ >= other.nanoseconds_since_epoch_;
    }

    // 与std::chrono互操作
    template<typename Clock, typename Duration>
    static TimePoint from_chrono(const std::chrono::time_point<Clock, Duration>& tp) {
        auto ns = std::chrono::duration_cast<std::chrono::nanoseconds>(
            tp.time_since_epoch()).count();
        return TimePoint(ns);
    }

    template<typename Clock>
    std::chrono::time_point<Clock> to_chrono() const {
        return std::chrono::time_point<Clock>(
            std::chrono::nanoseconds(nanoseconds_since_epoch_));
    }

private:
    int64_t nanoseconds_since_epoch_;
};

// 友元运算符（Duration在左边）
inline constexpr TimePoint operator+(const Duration& d, const TimePoint& tp) noexcept {
    return tp + d;
}

// 输出流支持
inline std::ostream& operator<<(std::ostream& os, const TimePoint& tp) {
    return os << "TimePoint(" << tp.seconds_since_epoch_double() << "s since epoch)";
}

} // namespace timelib

#endif // TIMELIB_TIMEPOINT_H

