#include "timelib/timezone.h"
#include <ctime>

namespace timelib {

TimeZone::TimeZone() noexcept 
    : offset_(Duration::seconds(int64_t(0))), is_local_(false) {
}

TimeZone::TimeZone(const Duration& offset) noexcept 
    : offset_(offset), is_local_(false) {
}

TimeZone TimeZone::utc() noexcept {
    return TimeZone(Duration::seconds(int64_t(0)));
}

TimeZone TimeZone::local() noexcept {
    // 获取本地时区偏移
    std::time_t now = std::time(nullptr);
    std::tm local_tm;
    std::tm utc_tm;
    
#ifdef _WIN32
    localtime_s(&local_tm, &now);
    gmtime_s(&utc_tm, &now);
#else
    localtime_r(&now, &local_tm);
    gmtime_r(&now, &utc_tm);
#endif
    
    // 计算偏移（秒）
    std::time_t local_time = std::mktime(&local_tm);
#ifdef _WIN32
    std::time_t utc_time = _mkgmtime(&utc_tm);
#else
    std::time_t utc_time = timegm(&utc_tm);
#endif
    
    int64_t offset_seconds = static_cast<int64_t>(local_time - utc_time);
    
    TimeZone tz(Duration::seconds(offset_seconds));
    tz.is_local_ = true;
    return tz;
}

TimeZone TimeZone::from_offset(int hours, int minutes) noexcept {
    int64_t total_seconds = hours * 3600 + minutes * 60;
    return TimeZone(Duration::seconds(total_seconds));
}

int TimeZone::offset_hours() const noexcept {
    return static_cast<int>(offset_.to_seconds() / 3600);
}

int TimeZone::offset_minutes() const noexcept {
    return static_cast<int>((offset_.to_seconds() % 3600) / 60);
}

TimePoint TimeZone::to_utc(const TimePoint& local_time) const noexcept {
    return local_time - offset_;
}

TimePoint TimeZone::to_local(const TimePoint& utc_time) const noexcept {
    return utc_time + offset_;
}

DateTime TimeZone::to_utc(const DateTime& local_time) const noexcept {
    TimePoint tp = local_time.to_timepoint() - offset_;
    return DateTime(tp, false);
}

DateTime TimeZone::to_local(const DateTime& utc_time) const noexcept {
    TimePoint tp = utc_time.to_timepoint() + offset_;
    return DateTime(tp, true);
}

std::string TimeZone::name() const {
    if (offset_.is_zero()) {
        return "UTC";
    }
    
    int hours = offset_hours();
    int minutes = offset_minutes();
    
    char buffer[16];
    snprintf(buffer, sizeof(buffer), "UTC%+03d:%02d", hours, minutes);
    return std::string(buffer);
}

std::string TimeZone::abbreviation() const {
    if (offset_.is_zero()) {
        return "UTC";
    }
    
    if (is_local_) {
#ifdef _WIN32
        // Windows实现 - 简化版本
        return name();
#else
        // Unix/Linux实现
        std::time_t now = std::time(nullptr);
        std::tm local_tm;
        localtime_r(&now, &local_tm);
        return std::string(local_tm.tm_zone ? local_tm.tm_zone : "");
#endif
    }
    
    return name();
}

bool TimeZone::operator==(const TimeZone& other) const noexcept {
    return offset_ == other.offset_;
}

bool TimeZone::operator!=(const TimeZone& other) const noexcept {
    return !(*this == other);
}

std::ostream& operator<<(std::ostream& os, const TimeZone& tz) {
    return os << tz.name();
}

} // namespace timelib

