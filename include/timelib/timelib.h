#ifndef TIMELIB_H
#define TIMELIB_H

// TimeLib - 高效C++时间库
// 提供完整的时间处理功能

// 核心组件
#include "timelib/duration.h"     // 时间段
#include "timelib/timepoint.h"    // 时间点
#include "timelib/clock.h"        // 时钟
#include "timelib/datetime.h"     // 日历时间
#include "timelib/timezone.h"     // 时区
#include "timelib/sleep.h"        // 睡眠和定时

// 所有功能都在timelib命名空间中
namespace timelib {

// 版本信息
constexpr int VERSION_MAJOR = 1;
constexpr int VERSION_MINOR = 0;
constexpr int VERSION_PATCH = 0;

inline const char* version_string() {
    return "1.0.0";
}

// 实用函数
inline Duration elapsed(const TimePoint& start, const TimePoint& end) {
    return end - start;
}

inline Duration elapsed_since(const TimePoint& start) {
    return SystemClock::now() - start;
}

// 计时器类 - 用于简单的性能测量
class Timer {
public:
    Timer() : start_(HighResolutionClock::now()) {}
    
    void reset() {
        start_ = HighResolutionClock::now();
    }
    
    Duration elapsed() const {
        return HighResolutionClock::now() - start_;
    }
    
    double elapsed_seconds() const {
        return elapsed().to_seconds_double();
    }
    
    double elapsed_milliseconds() const {
        return elapsed().to_milliseconds_double();
    }
    
private:
    TimePoint start_;
};

// RAII 作用域计时器
class ScopedTimer {
public:
    using Callback = void(*)(const Duration&);
    
    explicit ScopedTimer(Callback callback) 
        : callback_(callback), start_(HighResolutionClock::now()) {}
    
    ~ScopedTimer() {
        if (callback_) {
            callback_(HighResolutionClock::now() - start_);
        }
    }
    
    ScopedTimer(const ScopedTimer&) = delete;
    ScopedTimer& operator=(const ScopedTimer&) = delete;
    
private:
    Callback callback_;
    TimePoint start_;
};

// 简化的计时宏
#define TIMELIB_MEASURE(name, code) \
    do { \
        auto _start = timelib::HighResolutionClock::now(); \
        code; \
        auto _elapsed = timelib::HighResolutionClock::now() - _start; \
        std::cout << name << " took: " << _elapsed << std::endl; \
    } while(0)

} // namespace timelib

// 导出字面量到全局作用域（可选）
// 取消注释以下行来启用
// using namespace timelib::literals;

#endif // TIMELIB_H

