# TimeLib 快速入门

## 5分钟快速上手

### 步骤 1: 构建项目

**Windows:**
```cmd
build.bat
```

**Linux/macOS:**
```bash
chmod +x build.sh
./build.sh
```

### 步骤 2: 运行示例

```bash
cd build
./example      # Linux/macOS
Release\example.exe   # Windows
```

### 步骤 3: 在你的项目中使用

**CMakeLists.txt:**
```cmake
# 添加TimeLib
add_subdirectory(path/to/TimeLib)
target_link_libraries(your_target timelib)
```

**你的代码:**
```cpp
#include "timelib/timelib.h"

using namespace timelib;
using namespace timelib::literals;

int main() {
    // 就这么简单！
    auto now = DateTime::now();
    std::cout << now.format("%Y-%m-%d %H:%M:%S") << std::endl;
    
    return 0;
}
```

## 常见用例

### 1. 测量代码性能

```cpp
#include "timelib/timelib.h"

using namespace timelib;

int main() {
    Timer timer;
    
    // 你的代码
    expensive_function();
    
    std::cout << "耗时: " << timer.elapsed() << std::endl;
    return 0;
}
```

### 2. 实现超时机制

```cpp
#include "timelib/timelib.h"

using namespace timelib;
using namespace timelib::literals;

bool wait_for_event(Duration timeout) {
    auto deadline = SystemClock::now() + timeout;
    
    while (SystemClock::now() < deadline) {
        if (check_event()) {
            return true;  // 事件发生
        }
        sleep_for(10_ms);
    }
    
    return false;  // 超时
}

int main() {
    if (wait_for_event(5_s)) {
        std::cout << "事件发生" << std::endl;
    } else {
        std::cout << "超时" << std::endl;
    }
    return 0;
}
```

### 3. 格式化日志时间戳

```cpp
#include "timelib/timelib.h"
#include <iostream>

using namespace timelib;

void log(const std::string& message) {
    auto now = DateTime::now();
    std::cout << "[" << now.format("%Y-%m-%d %H:%M:%S") << "] " 
              << message << std::endl;
}

int main() {
    log("程序启动");
    log("处理数据");
    log("程序结束");
    return 0;
}
```

### 4. 计算日期差值

```cpp
#include "timelib/timelib.h"

using namespace timelib;

int main() {
    auto birthday = DateTime(2000, 1, 1);
    auto today = DateTime::now();
    
    auto age = today - birthday;
    int years = age.to_days() / 365;
    
    std::cout << "年龄约: " << years << " 岁" << std::endl;
    
    return 0;
}
```

### 5. 实现定时任务

```cpp
#include "timelib/timelib.h"
#include <iostream>

using namespace timelib;
using namespace timelib::literals;

void scheduled_task() {
    while (true) {
        auto now = DateTime::now();
        std::cout << "任务执行: " << now << std::endl;
        
        // 每小时执行一次
        sleep_for(1_h);
    }
}

int main() {
    scheduled_task();
    return 0;
}
```

### 6. 计算工作日

```cpp
#include "timelib/timelib.h"

using namespace timelib;
using namespace timelib::literals;

bool is_workday(const DateTime& date) {
    auto day = date.weekday();
    return day != Weekday::Saturday && day != Weekday::Sunday;
}

DateTime next_workday(const DateTime& date) {
    auto next = date + 1_d;
    while (!is_workday(next)) {
        next += 1_d;
    }
    return next;
}

int main() {
    auto today = DateTime::now();
    auto next = next_workday(today);
    
    std::cout << "今天: " << today.weekday() << std::endl;
    std::cout << "下个工作日: " << next.weekday() 
              << " (" << next << ")" << std::endl;
    
    return 0;
}
```

### 7. 性能基准测试

```cpp
#include "timelib/timelib.h"
#include <vector>
#include <algorithm>

using namespace timelib;

void benchmark_sort() {
    const int SIZE = 100000;
    std::vector<int> data(SIZE);
    
    // 生成随机数据
    for (int i = 0; i < SIZE; ++i) {
        data[i] = rand();
    }
    
    // 测量排序时间
    Timer timer;
    std::sort(data.begin(), data.end());
    auto elapsed = timer.elapsed();
    
    std::cout << "排序 " << SIZE << " 个元素耗时: " 
              << elapsed.to_milliseconds() << " ms" << std::endl;
}

int main() {
    benchmark_sort();
    return 0;
}
```

### 8. 倒计时程序

```cpp
#include "timelib/timelib.h"
#include <iostream>

using namespace timelib;
using namespace timelib::literals;

void countdown(Duration duration) {
    auto target = SystemClock::now() + duration;
    
    while (SystemClock::now() < target) {
        auto remaining = target - SystemClock::now();
        
        int seconds = remaining.to_seconds();
        std::cout << "\r剩余时间: " << seconds << " 秒   " << std::flush;
        
        sleep_for(100_ms);
    }
    
    std::cout << "\n时间到！" << std::endl;
}

int main() {
    std::cout << "倒计时开始..." << std::endl;
    countdown(10_s);
    return 0;
}
```

## 常见问题

### Q: 如何选择合适的时钟？
**A:** 
- 需要wall-clock时间（日志、时间戳）→ `SystemClock`
- 需要测量性能、超时检测 → `SteadyClock`
- 需要最高精度 → `HighResolutionClock`

### Q: Duration支持哪些时间单位？
**A:** 纳秒、微秒、毫秒、秒、分钟、小时、天、周

### Q: 如何处理时区？
**A:** 
```cpp
auto utc = TimeZone::utc();
auto local = TimeZone::local();
auto tokyo = TimeZone::from_offset(9, 0);

auto utc_time = local.to_utc(local_time);
```

### Q: 是否线程安全？
**A:** const成员函数和静态函数是线程安全的，修改状态的函数不是。

### Q: 性能如何？
**A:** 
- Duration运算: < 5 ns/op
- Clock::now(): < 50 ns/op  
- 零开销抽象，无动态内存分配

## 下一步

- 阅读 [完整使用指南](USAGE.md)
- 查看 [API参考文档](API.md)
- 了解 [设计理念](DESIGN.md)
- 运行性能测试: `./benchmark`

## 获取帮助

- 查看示例代码: `examples/main.cpp`
- 阅读头文件注释
- 参考API文档

## 贡献

欢迎提交Issue和Pull Request！

---

**祝你使用愉快！** 🚀

