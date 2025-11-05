#ifndef TIMELIB_SLEEP_H
#define TIMELIB_SLEEP_H

#include "duration.h"
#include "timepoint.h"

namespace timelib {

// 让当前线程睡眠指定时间段
void sleep_for(const Duration& duration);

// 让当前线程睡眠直到指定时间点
void sleep_until(const TimePoint& time_point);

// 高精度睡眠（使用忙等待，适合非常短的延迟）
void busy_sleep_for(const Duration& duration);

// 让出当前线程的CPU时间片
void yield();

} // namespace timelib

#endif // TIMELIB_SLEEP_H

