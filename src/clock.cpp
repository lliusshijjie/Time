#include "timelib/clock.h"
#include "timelib/timepoint.h"
#include <chrono>

namespace timelib {

TimePoint SystemClock::now() noexcept {
    auto now = std::chrono::system_clock::now();
    auto ns = std::chrono::duration_cast<std::chrono::nanoseconds>(
        now.time_since_epoch()).count();
    return TimePoint::from_nanoseconds_since_epoch(ns);
}

TimePoint SystemClock::from_time_t(std::time_t t) noexcept {
    return TimePoint::from_seconds_since_epoch(static_cast<int64_t>(t));
}

std::time_t SystemClock::to_time_t(const TimePoint& tp) noexcept {
    return static_cast<std::time_t>(tp.seconds_since_epoch());
}

TimePoint SteadyClock::now() noexcept {
    // 注意：SteadyClock不直接对应Unix纪元
    // 这里我们使用system_clock作为参考点
    // 实际应用中，稳定时钟主要用于测量时间间隔
    auto now = std::chrono::steady_clock::now();
    auto ns = std::chrono::duration_cast<std::chrono::nanoseconds>(
        now.time_since_epoch()).count();
    return TimePoint::from_nanoseconds_since_epoch(ns);
}

TimePoint HighResolutionClock::now() noexcept {
    auto now = std::chrono::high_resolution_clock::now();
    auto ns = std::chrono::duration_cast<std::chrono::nanoseconds>(
        now.time_since_epoch()).count();
    return TimePoint::from_nanoseconds_since_epoch(ns);
}

} // namespace timelib

