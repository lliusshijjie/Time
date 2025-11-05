#include "timelib/timelib.h"
#include <iostream>
#include <cassert>

using namespace timelib;

int main() {
    std::cout << "=== TimeLib Simple Test ===" << std::endl << std::endl;
    
    // Test 1: Duration creation
    std::cout << "Test 1: Duration creation" << std::endl;
    auto d1 = Duration::seconds(int64_t(10));
    assert(d1.to_seconds() == 10);
    std::cout << "  Duration: " << d1 << std::endl;
    std::cout << "  PASSED" << std::endl << std::endl;
    
    // Test 2: Duration arithmetic
    std::cout << "Test 2: Duration arithmetic" << std::endl;
    auto d2 = Duration::minutes(int64_t(5));
    auto sum = d1 + d2;
    assert(sum.to_seconds() == 310);  // 10 + 300 = 310
    std::cout << "  10s + 5min = " << sum << std::endl;
    std::cout << "  PASSED" << std::endl << std::endl;
    
    // Test 3: TimePoint
    std::cout << "Test 3: TimePoint" << std::endl;
    auto tp1 = TimePoint::from_seconds_since_epoch(int64_t(1000000));
    auto tp2 = tp1 + Duration::seconds(int64_t(100));
    auto diff = tp2 - tp1;
    assert(diff.to_seconds() == 100);
    std::cout << "  TimePoint difference: " << diff << std::endl;
    std::cout << "  PASSED" << std::endl << std::endl;
    
    // Test 4: DateTime
    std::cout << "Test 4: DateTime" << std::endl;
    DateTime dt(2025, 11, 5, 16, 30, 0);
    std::cout << "  DateTime: " << dt.to_string() << std::endl;
    std::cout << "  Year: " << dt.year() << std::endl;
    std::cout << "  Month: " << dt.month() << std::endl;
    std::cout << "  Day: " << dt.day() << std::endl;
    std::cout << "  Is valid: " << (dt.is_valid() ? "Yes" : "No") << std::endl;
    std::cout << "  PASSED" << std::endl << std::endl;
    
    // Test 5: Clock
    std::cout << "Test 5: Clock" << std::endl;
    auto now = SystemClock::now();
    std::cout << "  Current time (seconds since epoch): " << now.seconds_since_epoch() << std::endl;
    std::cout << "  PASSED" << std::endl << std::endl;
    
    // Test 6: TimeZone
    std::cout << "Test 6: TimeZone" << std::endl;
    auto utc = TimeZone::utc();
    auto local = TimeZone::local();
    std::cout << "  UTC: " << utc.name() << std::endl;
    std::cout << "  Local: " << local.name() << std::endl;
    std::cout << "  PASSED" << std::endl << std::endl;
    
    std::cout << "=== All Tests PASSED ===" << std::endl;
    return 0;
}

