#include "timelib/timelib.h"
#include <iostream>
#include <iomanip>

using namespace timelib;
using namespace timelib::literals;

void example_duration() {
    std::cout << "=== Duration 示例 ===" << std::endl;
    
    // 创建时间段
    auto d1 = 5_s;
    auto d2 = 300_ms;
    auto d3 = 1_h + 30_min;
    
    std::cout << "5秒: " << d1 << std::endl;
    std::cout << "300毫秒: " << d2 << std::endl;
    std::cout << "1小时30分钟: " << d3 << std::endl;
    
    // 时间段运算
    auto d4 = d1 + d2;
    std::cout << "5秒 + 300毫秒 = " << d4 << std::endl;
    
    auto d5 = d3 * 2;
    std::cout << "1小时30分钟 * 2 = " << d5 << std::endl;
    
    // 转换单位
    std::cout << "5秒 = " << d1.to_milliseconds() << " 毫秒" << std::endl;
    std::cout << "1小时30分钟 = " << d3.to_minutes() << " 分钟" << std::endl;
    
    std::cout << std::endl;
}

void example_clock_and_timepoint() {
    std::cout << "=== Clock 和 TimePoint 示例 ===" << std::endl;
    
    // 获取当前时间
    auto now = SystemClock::now();
    std::cout << "当前系统时间: " << now << std::endl;
    
    // 时间运算
    auto future = now + 1_h;
    auto past = now - 30_min;
    
    std::cout << "1小时后: " << future << std::endl;
    std::cout << "30分钟前: " << past << std::endl;
    
    // 计算时间差
    auto diff = future - past;
    std::cout << "时间差: " << diff << std::endl;
    
    std::cout << std::endl;
}

void example_datetime() {
    std::cout << "=== DateTime 示例 ===" << std::endl;
    
    // 获取当前日期时间
    auto now = DateTime::now();
    std::cout << "当前时间: " << now << std::endl;
    std::cout << "ISO8601格式: " << now.to_iso8601() << std::endl;
    
    // 创建特定日期
    DateTime birthday(2000, 1, 1, 12, 0, 0);
    std::cout << "生日: " << birthday << std::endl;
    
    // 日历信息
    std::cout << "年份: " << now.year() << std::endl;
    std::cout << "月份: " << now.month() << std::endl;
    std::cout << "日期: " << now.day() << std::endl;
    std::cout << "星期: " << now.weekday() << std::endl;
    std::cout << "是否闰年: " << (now.is_leap_year() ? "是" : "否") << std::endl;
    std::cout << "本月天数: " << now.days_in_month() << std::endl;
    std::cout << "年中第几天: " << now.day_of_year() << std::endl;
    
    // 格式化输出
    std::cout << "自定义格式: " << now.format("%Y年%m月%d日 %H:%M:%S") << std::endl;
    
    // 时间运算
    auto next_week = now + 7_d;
    std::cout << "一周后: " << next_week << std::endl;
    
    std::cout << std::endl;
}

void example_timezone() {
    std::cout << "=== TimeZone 示例 ===" << std::endl;
    
    // 创建时区
    auto utc = TimeZone::utc();
    auto local = TimeZone::local();
    auto tokyo = TimeZone::from_offset(9, 0);  // UTC+9
    
    std::cout << "UTC时区: " << utc << std::endl;
    std::cout << "本地时区: " << local << std::endl;
    std::cout << "东京时区: " << tokyo << std::endl;
    
    // 时区转换
    auto now_local = DateTime::now();
    auto now_utc = local.to_utc(now_local);
    
    std::cout << "本地时间: " << now_local << std::endl;
    std::cout << "UTC时间: " << now_utc << std::endl;
    
    std::cout << std::endl;
}

void example_timer() {
    std::cout << "=== Timer 示例 ===" << std::endl;
    
    // 简单计时器
    Timer timer;
    
    // 模拟一些工作
    sleep_for(100_ms);
    
    std::cout << "耗时: " << timer.elapsed() << std::endl;
    std::cout << "耗时(毫秒): " << timer.elapsed_milliseconds() << " ms" << std::endl;
    
    // 作用域计时器
    {
        ScopedTimer scoped_timer([](const Duration& d) {
            std::cout << "作用域代码块耗时: " << d << std::endl;
        });
        
        sleep_for(50_ms);
    }
    
    std::cout << std::endl;
}

void example_sleep() {
    std::cout << "=== Sleep 示例 ===" << std::endl;
    
    std::cout << "开始睡眠 500ms..." << std::endl;
    auto start = SystemClock::now();
    sleep_for(500_ms);
    auto elapsed = SystemClock::now() - start;
    std::cout << "实际耗时: " << elapsed << std::endl;
    
    // 睡眠直到指定时间点
    auto wake_time = SystemClock::now() + 300_ms;
    std::cout << "睡眠直到指定时间点..." << std::endl;
    sleep_until(wake_time);
    std::cout << "醒来！" << std::endl;
    
    std::cout << std::endl;
}

void example_performance() {
    std::cout << "=== 性能示例 ===" << std::endl;
    
    // 测量操作性能
    const int iterations = 1000000;
    
    Timer timer;
    for (int i = 0; i < iterations; ++i) {
        auto now = SystemClock::now();
        (void)now;  // 防止优化掉
    }
    auto elapsed = timer.elapsed();
    
    std::cout << "SystemClock::now() 调用 " << iterations << " 次" << std::endl;
    std::cout << "总耗时: " << elapsed << std::endl;
    std::cout << "平均耗时: " << (elapsed.to_nanoseconds() / iterations) << " 纳秒/次" << std::endl;
    
    // Duration运算性能
    timer.reset();
    Duration sum;
    for (int i = 0; i < iterations; ++i) {
        sum += Duration::milliseconds(int64_t(i % 1000));
    }
    elapsed = timer.elapsed();
    
    std::cout << "\nDuration加法运算 " << iterations << " 次" << std::endl;
    std::cout << "总耗时: " << elapsed << std::endl;
    std::cout << "平均耗时: " << (elapsed.to_nanoseconds() / iterations) << " 纳秒/次" << std::endl;
    
    std::cout << std::endl;
}

int main() {
    std::cout << "TimeLib v" << version_string() << " - 示例程序\n" << std::endl;
    
    try {
        example_duration();
        example_clock_and_timepoint();
        example_datetime();
        example_timezone();
        example_timer();
        example_sleep();
        example_performance();
        
        std::cout << "所有示例运行完成！" << std::endl;
        
    } catch (const std::exception& e) {
        std::cerr << "错误: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}

