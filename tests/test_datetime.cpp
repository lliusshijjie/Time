// TimeLib - DateTime 单元测试
#include "timelib/datetime.h"
#include "timelib/duration.h"
#include <cassert>
#include <iostream>

using namespace timelib;
using namespace timelib::literals;

void test_datetime_creation() {
    std::cout << "测试 DateTime 创建..." << std::endl;
    
    auto dt = DateTime(2024, 1, 1, 12, 30, 45);
    assert(dt.year() == 2024);
    assert(dt.month() == 1);
    assert(dt.day() == 1);
    assert(dt.hour() == 12);
    assert(dt.minute() == 30);
    assert(dt.second() == 45);
    
    std::cout << "  ✓ DateTime 创建测试通过" << std::endl;
}

void test_datetime_validation() {
    std::cout << "测试 DateTime 验证..." << std::endl;
    
    auto dt1 = DateTime(2024, 1, 1);
    assert(dt1.is_valid());
    
    auto dt2 = DateTime(2024, 13, 1);  // 无效月份
    assert(!dt2.is_valid());
    
    auto dt3 = DateTime(2024, 2, 30);  // 无效日期
    assert(!dt3.is_valid());
    
    std::cout << "  ✓ DateTime 验证测试通过" << std::endl;
}

void test_datetime_leap_year() {
    std::cout << "测试闰年判断..." << std::endl;
    
    assert(DateTime::is_leap_year(2024));   // 能被4整除
    assert(!DateTime::is_leap_year(2023));  // 不能被4整除
    assert(!DateTime::is_leap_year(1900));  // 能被100整除但不能被400整除
    assert(DateTime::is_leap_year(2000));   // 能被400整除
    
    auto dt1 = DateTime(2024, 1, 1);
    assert(dt1.is_leap_year());
    
    auto dt2 = DateTime(2023, 1, 1);
    assert(!dt2.is_leap_year());
    
    std::cout << "  ✓ 闰年判断测试通过" << std::endl;
}

void test_datetime_weekday() {
    std::cout << "测试星期计算..." << std::endl;
    
    // 2024年1月1日是星期一
    auto dt = DateTime(2024, 1, 1);
    assert(dt.weekday() == Weekday::Monday);
    
    // 2024年1月7日是星期日
    auto dt2 = DateTime(2024, 1, 7);
    assert(dt2.weekday() == Weekday::Sunday);
    
    std::cout << "  ✓ 星期计算测试通过" << std::endl;
}

void test_datetime_days_in_month() {
    std::cout << "测试月份天数..." << std::endl;
    
    auto dt1 = DateTime(2024, 1, 1);
    assert(dt1.days_in_month() == 31);  // 1月
    
    auto dt2 = DateTime(2024, 2, 1);
    assert(dt2.days_in_month() == 29);  // 2月（闰年）
    
    auto dt3 = DateTime(2023, 2, 1);
    assert(dt3.days_in_month() == 28);  // 2月（平年）
    
    auto dt4 = DateTime(2024, 4, 1);
    assert(dt4.days_in_month() == 30);  // 4月
    
    std::cout << "  ✓ 月份天数测试通过" << std::endl;
}

void test_datetime_day_of_year() {
    std::cout << "测试年中第几天..." << std::endl;
    
    auto dt1 = DateTime(2024, 1, 1);
    assert(dt1.day_of_year() == 1);
    
    auto dt2 = DateTime(2024, 1, 31);
    assert(dt2.day_of_year() == 31);
    
    auto dt3 = DateTime(2024, 2, 1);
    assert(dt3.day_of_year() == 32);
    
    std::cout << "  ✓ 年中第几天测试通过" << std::endl;
}

void test_datetime_arithmetic() {
    std::cout << "测试 DateTime 算术运算..." << std::endl;
    
    auto dt = DateTime(2024, 1, 1, 12, 0, 0);
    
    // 加1小时
    auto dt2 = dt + 1_h;
    assert(dt2.hour() == 13);
    
    // 加1天
    auto dt3 = dt + 1_d;
    assert(dt3.day() == 2);
    
    // 减1小时
    auto dt4 = dt - 1_h;
    assert(dt4.hour() == 11);
    
    std::cout << "  ✓ DateTime 算术运算测试通过" << std::endl;
}

void test_datetime_comparison() {
    std::cout << "测试 DateTime 比较..." << std::endl;
    
    auto dt1 = DateTime(2024, 1, 1, 12, 0, 0);
    auto dt2 = DateTime(2024, 1, 1, 13, 0, 0);
    auto dt3 = DateTime(2024, 1, 1, 12, 0, 0);
    
    assert(dt2 > dt1);
    assert(dt1 < dt2);
    assert(dt1 == dt3);
    assert(dt1 != dt2);
    
    std::cout << "  ✓ DateTime 比较测试通过" << std::endl;
}

void test_datetime_format() {
    std::cout << "测试 DateTime 格式化..." << std::endl;
    
    auto dt = DateTime(2024, 1, 1, 12, 30, 45);
    
    auto str1 = dt.format("%Y-%m-%d");
    assert(str1 == "2024-01-01");
    
    auto str2 = dt.format("%H:%M:%S");
    assert(str2 == "12:30:45");
    
    std::cout << "  ✓ DateTime 格式化测试通过" << std::endl;
}

int main() {
    std::cout << "=== DateTime 单元测试 ===" << std::endl;
    std::cout << std::endl;
    
    try {
        test_datetime_creation();
        test_datetime_validation();
        test_datetime_leap_year();
        test_datetime_weekday();
        test_datetime_days_in_month();
        test_datetime_day_of_year();
        test_datetime_arithmetic();
        test_datetime_comparison();
        test_datetime_format();
        
        std::cout << std::endl;
        std::cout << "✅ 所有 DateTime 测试通过！" << std::endl;
        return 0;
        
    } catch (const std::exception& e) {
        std::cerr << "❌ 测试失败: " << e.what() << std::endl;
        return 1;
    }
}

