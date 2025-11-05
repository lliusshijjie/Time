#ifndef TIMELIB_CLOCK_H
#define TIMELIB_CLOCK_H

#include "duration.h"
#include <chrono>

namespace timelib {

// 前向声明
class TimePoint;

// 时钟基类特征
template<typename Derived>
class ClockBase {
public:
    using duration = Duration;
    using time_point = TimePoint;
    
    static constexpr bool is_steady = false;
    
    // 获取当前时间点
    static TimePoint now() noexcept;
};

// 系统时钟 - 代表系统的实时时钟（wall-clock time）
// 可能会受到系统时间调整的影响
class SystemClock : public ClockBase<SystemClock> {
public:
    static constexpr bool is_steady = false;
    
    static TimePoint now() noexcept;
    
    // 与time_t互操作
    static TimePoint from_time_t(std::time_t t) noexcept;
    static std::time_t to_time_t(const TimePoint& tp) noexcept;
};

// 稳定时钟 - 单调递增，不受系统时间调整影响
// 适合用于测量时间间隔
class SteadyClock : public ClockBase<SteadyClock> {
public:
    static constexpr bool is_steady = true;
    
    static TimePoint now() noexcept;
};

// 高精度时钟 - 提供最高精度的时钟
// 通常是SteadyClock或SystemClock的别名
class HighResolutionClock : public ClockBase<HighResolutionClock> {
public:
    static constexpr bool is_steady = SteadyClock::is_steady;
    
    static TimePoint now() noexcept;
};

} // namespace timelib

#endif // TIMELIB_CLOCK_H

