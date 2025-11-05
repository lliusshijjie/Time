#include "timelib/timelib.h"
#include <iostream>
#include <cassert>

using namespace timelib;

int main() {
    std::cout << "=== TimeLib Time Calculation Demo ===" << std::endl << std::endl;
    
    // ============================================
    // 1. 两个时间戳相减 -> 得到时间段
    // ============================================
    std::cout << "1. Two TimePoints Subtraction (TimePoint - TimePoint = Duration)" << std::endl;
    
    auto time1 = TimePoint::from_seconds_since_epoch(int64_t(1000)); // 1970-01-01 00:16:40 UTC
    auto time2 = TimePoint::from_seconds_since_epoch(int64_t(1500)); // 1970-01-01 00:25:00 UTC
    
    Duration diff = time2 - time1;
    
    std::cout << "  Time1: " << time1 << std::endl;
    std::cout << "  Time2: " << time2 << std::endl;
    std::cout << "  Difference: " << diff << std::endl;
    std::cout << "  Difference in seconds: " << diff.to_seconds() << "s" << std::endl;
    assert(diff.to_seconds() == 500);
    std::cout << "  PASSED!" << std::endl << std::endl;
    
    // ============================================
    // 2. 时间戳加时间段 -> 得到新时间戳
    // ============================================
    std::cout << "2. TimePoint + Duration = New TimePoint" << std::endl;
    
    auto start_time = TimePoint::from_seconds_since_epoch(int64_t(0)); // Unix epoch
    auto duration = Duration::hours(int64_t(24));  // 1 day = 24 hours
    
    auto new_time = start_time + duration;
    
    std::cout << "  Start Time: " << start_time << std::endl;
    std::cout << "  Add Duration: " << duration << std::endl;
    std::cout << "  New Time: " << new_time << std::endl;
    std::cout << "  New Time (seconds): " << new_time.seconds_since_epoch() << "s" << std::endl;
    assert(new_time.seconds_since_epoch() == 86400);  // 24*60*60 = 86400
    std::cout << "  PASSED!" << std::endl << std::endl;
    
    // ============================================
    // 3. 时间戳减时间段 -> 得到新时间戳
    // ============================================
    std::cout << "3. TimePoint - Duration = New TimePoint" << std::endl;
    
    auto current = TimePoint::from_seconds_since_epoch(int64_t(10000));
    auto subtract_duration = Duration::minutes(int64_t(10));  // 10 minutes
    
    auto past_time = current - subtract_duration;
    
    std::cout << "  Current Time: " << current << std::endl;
    std::cout << "  Subtract Duration: " << subtract_duration << std::endl;
    std::cout << "  Past Time: " << past_time << std::endl;
    std::cout << "  Difference: " << (current - past_time).to_seconds() << "s" << std::endl;
    assert((current - past_time).to_seconds() == 600);  // 10*60 = 600
    std::cout << "  PASSED!" << std::endl << std::endl;
    
    // ============================================
    // 4. 复合赋值运算符 (+=, -=)
    // ============================================
    std::cout << "4. Compound Assignment Operators (+=, -=)" << std::endl;
    
    auto mutable_time = TimePoint::from_seconds_since_epoch(int64_t(5000));
    std::cout << "  Initial Time: " << mutable_time << std::endl;
    
    mutable_time += Duration::hours(int64_t(1));
    std::cout << "  After += 1 hour: " << mutable_time << std::endl;
    assert(mutable_time.seconds_since_epoch() == 5000 + 3600);
    
    mutable_time -= Duration::minutes(int64_t(30));
    std::cout << "  After -= 30 minutes: " << mutable_time << std::endl;
    assert(mutable_time.seconds_since_epoch() == 5000 + 3600 - 1800);
    std::cout << "  PASSED!" << std::endl << std::endl;
    
    // ============================================
    // 5. 实际应用场景示例
    // ============================================
    std::cout << "5. Practical Example: Calculate Meeting Duration" << std::endl;
    
    // 会议开始时间: 2024-01-01 09:00:00 (假设的时间戳)
    auto meeting_start = TimePoint::from_seconds_since_epoch(int64_t(1704096000));
    
    // 会议结束时间: 开始时间 + 90分钟
    auto meeting_duration = Duration::minutes(int64_t(90));
    auto meeting_end = meeting_start + meeting_duration;
    
    std::cout << "  Meeting Start: " << meeting_start << std::endl;
    std::cout << "  Meeting Duration: " << meeting_duration << std::endl;
    std::cout << "  Meeting End: " << meeting_end << std::endl;
    
    // 计算会议持续时间
    auto actual_duration = meeting_end - meeting_start;
    std::cout << "  Actual Duration: " << actual_duration.to_minutes() << " minutes" << std::endl;
    assert(actual_duration.to_minutes() == 90);
    std::cout << "  PASSED!" << std::endl << std::endl;
    
    // ============================================
    // 6. Duration 之间的运算
    // ============================================
    std::cout << "6. Duration Arithmetic Operations" << std::endl;
    
    auto duration1 = Duration::hours(int64_t(2));
    auto duration2 = Duration::minutes(int64_t(30));
    
    auto total_duration = duration1 + duration2;
    std::cout << "  2 hours + 30 minutes = " << total_duration.to_minutes() << " minutes" << std::endl;
    assert(total_duration.to_minutes() == 150);
    
    auto diff_duration = duration1 - duration2;
    std::cout << "  2 hours - 30 minutes = " << diff_duration.to_minutes() << " minutes" << std::endl;
    assert(diff_duration.to_minutes() == 90);
    
    auto multiplied = duration2 * 3;
    std::cout << "  30 minutes * 3 = " << multiplied.to_minutes() << " minutes" << std::endl;
    assert(multiplied.to_minutes() == 90);
    
    std::cout << "  PASSED!" << std::endl << std::endl;
    
    // ============================================
    std::cout << "=== All Tests PASSED! ===" << std::endl;
    std::cout << "\nSupported Operations Summary:" << std::endl;
    std::cout << "  - TimePoint - TimePoint = Duration" << std::endl;
    std::cout << "  - TimePoint + Duration = TimePoint" << std::endl;
    std::cout << "  - TimePoint - Duration = TimePoint" << std::endl;
    std::cout << "  - TimePoint += Duration" << std::endl;
    std::cout << "  - TimePoint -= Duration" << std::endl;
    std::cout << "  - Duration + Duration = Duration" << std::endl;
    std::cout << "  - Duration - Duration = Duration" << std::endl;
    std::cout << "  - Duration * scalar = Duration" << std::endl;
    std::cout << "  - Duration / scalar = Duration" << std::endl;
    
    return 0;
}

