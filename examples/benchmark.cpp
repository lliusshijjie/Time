#include "timelib/timelib.h"
#include <iostream>
#include <iomanip>
#include <vector>
#include <algorithm>
#include <chrono>

using namespace timelib;
using namespace timelib::literals;

// 基准测试框架
class Benchmark {
public:
    Benchmark(const std::string& name, int iterations = 1000000)
        : name_(name), iterations_(iterations) {}
    
    template<typename Func>
    void run(Func func) {
        std::cout << "\n=== " << name_ << " ===" << std::endl;
        std::cout << "迭代次数: " << iterations_ << std::endl;
        
        // 预热
        for (int i = 0; i < iterations_ / 10; ++i) {
            func();
        }
        
        // 多次运行取平均值
        std::vector<Duration> times;
        const int runs = 5;
        
        for (int run = 0; run < runs; ++run) {
            Timer timer;
            for (int i = 0; i < iterations_; ++i) {
                func();
            }
            times.push_back(timer.elapsed());
        }
        
        // 排序并计算统计信息
        std::sort(times.begin(), times.end());
        
        Duration min_time = times.front();
        Duration max_time = times.back();
        Duration median_time = times[times.size() / 2];
        
        int64_t total_ns = 0;
        for (const auto& t : times) {
            total_ns += t.to_nanoseconds();
        }
        Duration avg_time = Duration::nanoseconds(total_ns / runs);
        
        std::cout << "最小耗时: " << min_time << std::endl;
        std::cout << "最大耗时: " << max_time << std::endl;
        std::cout << "中位数耗时: " << median_time << std::endl;
        std::cout << "平均耗时: " << avg_time << std::endl;
        
        double avg_ns_per_op = static_cast<double>(avg_time.to_nanoseconds()) / iterations_;
        std::cout << "每次操作平均耗时: " << std::fixed << std::setprecision(2) 
                  << avg_ns_per_op << " 纳秒" << std::endl;
        
        double ops_per_sec = 1e9 / avg_ns_per_op;
        std::cout << "每秒操作次数: " << std::fixed << std::setprecision(0) 
                  << ops_per_sec << " ops/s" << std::endl;
    }
    
private:
    std::string name_;
    int iterations_;
};

void benchmark_duration_creation() {
    Benchmark bench("Duration 创建");
    bench.run([]() {
        volatile auto d = Duration::seconds(int64_t(123));
    });
}

void benchmark_duration_arithmetic() {
    Benchmark bench("Duration 算术运算");
    auto d1 = 100_ms;
    auto d2 = 50_ms;
    bench.run([&]() {
        volatile auto result = d1 + d2;
    });
}

void benchmark_duration_comparison() {
    Benchmark bench("Duration 比较");
    auto d1 = 100_ms;
    auto d2 = 50_ms;
    bench.run([&]() {
        volatile bool result = d1 > d2;
    });
}

void benchmark_system_clock() {
    Benchmark bench("SystemClock::now()");
    bench.run([]() {
        volatile auto now = SystemClock::now();
    });
}

void benchmark_steady_clock() {
    Benchmark bench("SteadyClock::now()");
    bench.run([]() {
        volatile auto now = SteadyClock::now();
    });
}

void benchmark_high_resolution_clock() {
    Benchmark bench("HighResolutionClock::now()");
    bench.run([]() {
        volatile auto now = HighResolutionClock::now();
    });
}

void benchmark_timepoint_arithmetic() {
    Benchmark bench("TimePoint 算术运算");
    auto tp = SystemClock::now();
    auto d = 100_ms;
    bench.run([&]() {
        volatile auto result = tp + d;
    });
}

void benchmark_timepoint_difference() {
    Benchmark bench("TimePoint 差值计算");
    auto tp1 = SystemClock::now();
    auto tp2 = tp1 + 100_ms;
    bench.run([&]() {
        volatile auto diff = tp2 - tp1;
    });
}

void benchmark_datetime_now() {
    Benchmark bench("DateTime::now()", 100000);
    bench.run([]() {
        volatile auto dt = DateTime::now();
    });
}

void benchmark_datetime_creation() {
    Benchmark bench("DateTime 创建", 100000);
    bench.run([]() {
        volatile auto dt = DateTime(2024, 1, 1, 12, 0, 0);
    });
}

void benchmark_datetime_to_timepoint() {
    Benchmark bench("DateTime::to_timepoint()", 100000);
    auto dt = DateTime(2024, 1, 1, 12, 0, 0);
    bench.run([&]() {
        volatile auto tp = dt.to_timepoint();
    });
}

void benchmark_datetime_format() {
    Benchmark bench("DateTime::format()", 10000);
    auto dt = DateTime::now();
    bench.run([&]() {
        volatile auto str = dt.format("%Y-%m-%d %H:%M:%S");
    });
}

void benchmark_datetime_weekday() {
    Benchmark bench("DateTime::weekday()", 100000);
    auto dt = DateTime(2024, 1, 1);
    bench.run([&]() {
        volatile auto wd = dt.weekday();
    });
}

void benchmark_timer() {
    Benchmark bench("Timer::elapsed()");
    Timer timer;
    bench.run([&]() {
        volatile auto e = timer.elapsed();
    });
}

void benchmark_std_chrono_comparison() {
    std::cout << "\n=== 与 std::chrono 性能对比 ===" << std::endl;
    
    const int iterations = 1000000;
    
    // TimeLib
    {
        Timer timer;
        for (int i = 0; i < iterations; ++i) {
            volatile auto now = SystemClock::now();
        }
        auto elapsed = timer.elapsed();
        std::cout << "TimeLib SystemClock::now(): " 
                  << (elapsed.to_nanoseconds() / iterations) << " ns/op" << std::endl;
    }
    
    // std::chrono
    {
        auto start = std::chrono::high_resolution_clock::now();
        for (int i = 0; i < iterations; ++i) {
            volatile auto now = std::chrono::system_clock::now();
        }
        auto end = std::chrono::high_resolution_clock::now();
        auto elapsed = std::chrono::duration_cast<std::chrono::nanoseconds>(end - start).count();
        std::cout << "std::chrono system_clock::now(): " 
                  << (elapsed / iterations) << " ns/op" << std::endl;
    }
    
    // Duration运算
    {
        auto d1 = 100_ms;
        auto d2 = 50_ms;
        Timer timer;
        Duration sum;
        for (int i = 0; i < iterations; ++i) {
            sum = d1 + d2;
        }
        auto elapsed = timer.elapsed();
        std::cout << "\nTimeLib Duration 加法: " 
                  << (elapsed.to_nanoseconds() / iterations) << " ns/op" << std::endl;
    }
    
    {
        auto d1 = std::chrono::milliseconds(100);
        auto d2 = std::chrono::milliseconds(50);
        auto start = std::chrono::high_resolution_clock::now();
        std::chrono::milliseconds sum;
        for (int i = 0; i < iterations; ++i) {
            sum = d1 + d2;
        }
        auto end = std::chrono::high_resolution_clock::now();
        auto elapsed = std::chrono::duration_cast<std::chrono::nanoseconds>(end - start).count();
        std::cout << "std::chrono duration 加法: " 
                  << (elapsed / iterations) << " ns/op" << std::endl;
    }
}

void benchmark_memory_footprint() {
    std::cout << "\n=== 内存占用 ===" << std::endl;
    std::cout << "sizeof(Duration): " << sizeof(Duration) << " 字节" << std::endl;
    std::cout << "sizeof(TimePoint): " << sizeof(TimePoint) << " 字节" << std::endl;
    std::cout << "sizeof(DateTime): " << sizeof(DateTime) << " 字节" << std::endl;
    std::cout << "sizeof(TimeZone): " << sizeof(TimeZone) << " 字节" << std::endl;
    std::cout << "sizeof(Timer): " << sizeof(Timer) << " 字节" << std::endl;
    
    std::cout << "\n对比 std::chrono:" << std::endl;
    std::cout << "sizeof(std::chrono::nanoseconds): " 
              << sizeof(std::chrono::nanoseconds) << " 字节" << std::endl;
    std::cout << "sizeof(std::chrono::system_clock::time_point): " 
              << sizeof(std::chrono::system_clock::time_point) << " 字节" << std::endl;
}

int main() {
    std::cout << "TimeLib 性能基准测试\n" << std::endl;
    std::cout << "编译器: "
#ifdef _MSC_VER
              << "MSVC " << _MSC_VER
#elif defined(__GNUC__)
              << "GCC " << __GNUC__ << "." << __GNUC_MINOR__
#elif defined(__clang__)
              << "Clang " << __clang_major__ << "." << __clang_minor__
#endif
              << std::endl;
    
    std::cout << "优化级别: "
#ifdef NDEBUG
              << "Release (优化开启)"
#else
              << "Debug (优化关闭)"
#endif
              << std::endl;
    
    try {
        // Duration基准测试
        benchmark_duration_creation();
        benchmark_duration_arithmetic();
        benchmark_duration_comparison();
        
        // Clock基准测试
        benchmark_system_clock();
        benchmark_steady_clock();
        benchmark_high_resolution_clock();
        
        // TimePoint基准测试
        benchmark_timepoint_arithmetic();
        benchmark_timepoint_difference();
        
        // DateTime基准测试
        benchmark_datetime_now();
        benchmark_datetime_creation();
        benchmark_datetime_to_timepoint();
        benchmark_datetime_format();
        benchmark_datetime_weekday();
        
        // Timer基准测试
        benchmark_timer();
        
        // 与std::chrono对比
        benchmark_std_chrono_comparison();
        
        // 内存占用
        benchmark_memory_footprint();
        
        std::cout << "\n所有基准测试完成！" << std::endl;
        
    } catch (const std::exception& e) {
        std::cerr << "错误: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}

