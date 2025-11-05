// TimeLib - Duration 单元测试
#include "timelib/duration.h"
#include <cassert>
#include <iostream>

using namespace timelib;
using namespace timelib::literals;

void test_duration_creation() {
    std::cout << "测试 Duration 创建..." << std::endl;
    
    auto d1 = Duration::seconds(int64_t(5));
    assert(d1.to_seconds() == 5);
    
    auto d2 = 300_ms;
    assert(d2.to_milliseconds() == 300);
    
    auto d3 = 1_h;
    assert(d3.to_hours() == 1);
    
    std::cout << "  ✓ Duration 创建测试通过" << std::endl;
}

void test_duration_arithmetic() {
    std::cout << "测试 Duration 算术运算..." << std::endl;
    
    auto d1 = 5_s;
    auto d2 = 3_s;
    
    // 加法
    auto sum = d1 + d2;
    assert(sum.to_seconds() == 8);
    
    // 减法
    auto diff = d1 - d2;
    assert(diff.to_seconds() == 2);
    
    // 乘法
    auto mult = d1 * 2;
    assert(mult.to_seconds() == 10);
    
    // 除法
    auto div = d1 / 2;
    assert(div.to_seconds() == 2);
    
    // 取模
    auto mod = 5_s % 2_s;
    assert(mod.to_seconds() == 1);
    
    std::cout << "  ✓ Duration 算术运算测试通过" << std::endl;
}

void test_duration_comparison() {
    std::cout << "测试 Duration 比较..." << std::endl;
    
    auto d1 = 5_s;
    auto d2 = 3_s;
    auto d3 = 5_s;
    
    assert(d1 > d2);
    assert(d2 < d1);
    assert(d1 == d3);
    assert(d1 != d2);
    assert(d1 >= d3);
    assert(d2 <= d1);
    
    std::cout << "  ✓ Duration 比较测试通过" << std::endl;
}

void test_duration_conversion() {
    std::cout << "测试 Duration 单位转换..." << std::endl;
    
    auto d = 1_h + 30_min + 45_s;
    
    assert(d.to_seconds() == 5445);
    assert(d.to_minutes() == 90);
    assert(d.to_hours() == 1);
    
    auto d2 = 1500_ms;
    assert(d2.to_seconds() == 1);
    assert(d2.to_milliseconds() == 1500);
    
    std::cout << "  ✓ Duration 单位转换测试通过" << std::endl;
}

void test_duration_utility() {
    std::cout << "测试 Duration 实用方法..." << std::endl;
    
    auto d1 = -5_s;
    assert(d1.is_negative());
    assert(d1.abs().to_seconds() == 5);
    
    auto d2 = Duration::seconds(int64_t(0));
    assert(d2.is_zero());
    
    std::cout << "  ✓ Duration 实用方法测试通过" << std::endl;
}

void test_duration_constexpr() {
    std::cout << "测试 Duration constexpr..." << std::endl;
    
    constexpr auto d1 = Duration::seconds(int64_t(5));
    constexpr auto d2 = Duration::seconds(int64_t(3));
    constexpr auto sum = d1 + d2;
    
    static_assert(sum.to_seconds() == 8, "constexpr 加法失败");
    static_assert(d1 > d2, "constexpr 比较失败");
    
    std::cout << "  ✓ Duration constexpr 测试通过" << std::endl;
}

int main() {
    std::cout << "=== Duration 单元测试 ===" << std::endl;
    std::cout << std::endl;
    
    try {
        test_duration_creation();
        test_duration_arithmetic();
        test_duration_comparison();
        test_duration_conversion();
        test_duration_utility();
        test_duration_constexpr();
        
        std::cout << std::endl;
        std::cout << "✅ 所有 Duration 测试通过！" << std::endl;
        return 0;
        
    } catch (const std::exception& e) {
        std::cerr << "❌ 测试失败: " << e.what() << std::endl;
        return 1;
    }
}

