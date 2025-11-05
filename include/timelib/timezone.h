#ifndef TIMELIB_TIMEZONE_H
#define TIMELIB_TIMEZONE_H

#include "timepoint.h"
#include "datetime.h"
#include "duration.h"
#include <string>

namespace timelib {

// 时区类 - 处理UTC和本地时间之间的转换
class TimeZone {
public:
    // 构造函数
    TimeZone() noexcept;
    explicit TimeZone(const Duration& offset) noexcept;

    // 静态工厂方法
    static TimeZone utc() noexcept;
    static TimeZone local() noexcept;
    static TimeZone from_offset(int hours, int minutes = 0) noexcept;

    // 时区偏移（相对于UTC）
    Duration offset() const noexcept { return offset_; }
    int offset_hours() const noexcept;
    int offset_minutes() const noexcept;

    // 时间转换
    TimePoint to_utc(const TimePoint& local_time) const noexcept;
    TimePoint to_local(const TimePoint& utc_time) const noexcept;

    DateTime to_utc(const DateTime& local_time) const noexcept;
    DateTime to_local(const DateTime& utc_time) const noexcept;

    // 获取时区名称
    std::string name() const;
    std::string abbreviation() const;

    // 比较
    bool operator==(const TimeZone& other) const noexcept;
    bool operator!=(const TimeZone& other) const noexcept;

private:
    Duration offset_;  // 相对于UTC的偏移
    bool is_local_;
};

// 输出流支持
std::ostream& operator<<(std::ostream& os, const TimeZone& tz);

} // namespace timelib

#endif // TIMELIB_TIMEZONE_H

