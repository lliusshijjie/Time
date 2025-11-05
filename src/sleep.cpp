#include "timelib/sleep.h"
#include "timelib/clock.h"
#include <thread>
#include <chrono>

namespace timelib {

void sleep_for(const Duration& duration) {
    if (duration.is_negative() || duration.is_zero()) {
        return;
    }
    
    auto chrono_duration = std::chrono::nanoseconds(duration.to_nanoseconds());
    std::this_thread::sleep_for(chrono_duration);
}

void sleep_until(const TimePoint& time_point) {
    auto now = SystemClock::now();
    if (time_point <= now) {
        return;
    }
    
    Duration duration = time_point - now;
    sleep_for(duration);
}

void busy_sleep_for(const Duration& duration) {
    if (duration.is_negative() || duration.is_zero()) {
        return;
    }
    
    auto start = HighResolutionClock::now();
    while ((HighResolutionClock::now() - start) < duration) {
        // 忙等待
    }
}

void yield() {
    std::this_thread::yield();
}

} // namespace timelib

