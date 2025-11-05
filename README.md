# TimeLib - 高效C++时间库

<div align="center">

**一个现代、高性能的C++时间库**

[![C++17](https://img.shields.io/badge/C%2B%2B-17-blue.svg)](https://en.cppreference.com/w/cpp/17)
[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](LICENSE)
[![Platform](https://img.shields.io/badge/platform-Windows%20%7C%20Linux%20%7C%20macOS-lightgrey.svg)](https://github.com)

</div>

---

## ✨ 特性

TimeLib提供完整的时间处理功能，具有以下特点：

### 核心功能
- 🕐 **时间点（TimePoint）** - 表示具体的时间点，精确到纳秒
- ⏱️ **时间段（Duration）** - 表示时间间隔，支持纳秒到周的各种单位
- ⏰ **时钟（Clock）** - 系统时钟、稳定时钟、高精度时钟
- 🌍 **时区支持** - 本地时间和UTC之间的转换
- 📅 **日历操作** - 年月日时分秒、闰年、星期几计算
- 🎨 **格式化与解析** - 灵活的时间字符串转换（strftime风格）
- ➕ **时间运算** - 完整的加减乘除支持
- 💤 **睡眠和定时** - 线程休眠和等待功能

### 性能特性
- ⚡ **零开销抽象** - Duration和TimePoint只是int64_t的包装
- 🚀 **编译时优化** - 大量使用constexpr支持编译时计算
- 📦 **内联函数** - 所有关键函数都是inline或constexpr
- 💾 **无动态内存分配** - 避免堆分配开销
- 🎯 **高精度** - 支持纳秒级精度

### 易用性
- 📝 **直观的API** - 简洁易懂的接口设计
- 🔤 **字面量支持** - `5_s`, `300_ms`, `1_h + 30_min`
- 🔄 **std::chrono互操作** - 与标准库无缝集成
- 📚 **完善的文档** - 详细的使用指南和API参考
- 🎓 **丰富的示例** - 涵盖各种实际应用场景

## 🚀 快速开始

### 安装

**1. 克隆仓库**
```bash
git clone https://github.com/yourusername/TimeLib.git
cd TimeLib
```

**2. 构建项目**

Windows:
```cmd
build.bat
```

Linux/macOS:
```bash
chmod +x build.sh
./build.sh
```

**3. 运行示例**
```bash
cd build
./example        # Linux/macOS
Release\example.exe   # Windows
```

### 基本使用

```cpp
#include "timelib/timelib.h"

using namespace timelib;
using namespace timelib::literals;

int main() {
    // 1. 创建时间段
    auto duration = 5_s + 300_ms;
    auto long_time = 1_h + 30_min + 45_s;
    
    // 2. 获取当前时间
    auto now = SystemClock::now();
    auto future = now + 2_h;
    
    // 3. 日期时间操作
    auto dt = DateTime::now();
    std::cout << "当前时间: " << dt.format("%Y-%m-%d %H:%M:%S") << std::endl;
    std::cout << "星期: " << dt.weekday() << std::endl;
    std::cout << "是否闰年: " << (dt.is_leap_year() ? "是" : "否") << std::endl;
    
    // 4. 性能测量
    Timer timer;
    // ... 执行一些操作 ...
    std::cout << "耗时: " << timer.elapsed() << std::endl;
    
    // 5. 睡眠
    sleep_for(500_ms);
    
    return 0;
}
```

更多示例请查看 [快速入门指南](QUICKSTART.md)。

## 📖 文档

- **[快速入门](docs/QUICKSTART.md)** - 5分钟快速上手
- **[使用指南](docs/USAGE.md)** - 详细的使用说明和最佳实践
- **[API参考](docs/API.md)** - 完整的API文档
- **[设计文档](docs/DESIGN.md)** - 架构设计和实现细节
- **[项目结构](DIRECTORY_STRUCTURE.md)** - 目录结构详细说明

## 💡 使用场景

### 1. 性能测量
```cpp
Timer timer;
expensive_function();
std::cout << "耗时: " << timer.elapsed_milliseconds() << " ms" << std::endl;
```

### 2. 超时控制
```cpp
auto deadline = SystemClock::now() + 5_s;
while (SystemClock::now() < deadline) {
    if (check_condition()) break;
    sleep_for(10_ms);
}
```

### 3. 日志时间戳
```cpp
auto now = DateTime::now();
std::cout << "[" << now.format("%Y-%m-%d %H:%M:%S") << "] " 
          << "日志消息" << std::endl;
```

### 4. 日期计算
```cpp
auto birthday = DateTime(2000, 1, 1);
auto today = DateTime::now();
auto age_days = (today - birthday).to_days();
```

更多使用场景请查看 [examples/](examples/) 目录。

## 🎯 性能基准

在Release模式下的性能（参考值）：

| 操作 | 平均耗时 |
|-----|---------|
| Duration创建和运算 | < 5 ns |
| SystemClock::now() | < 50 ns |
| TimePoint加减运算 | < 5 ns |
| DateTime::now() | < 200 ns |
| DateTime::format() | < 2000 ns |

运行性能测试：
```bash
cd build
./benchmark        # Linux/macOS
Release\benchmark.exe   # Windows
```

## 🛠️ 技术细节

### 内存占用
```
sizeof(Duration)   = 8 bytes
sizeof(TimePoint)  = 8 bytes
sizeof(DateTime)   ≈ 32 bytes
sizeof(TimeZone)   ≈ 16 bytes
sizeof(Timer)      = 8 bytes
```

### 线程安全
- ✅ 所有const成员函数都是线程安全的
- ✅ 静态函数（如`Clock::now()`）是线程安全的
- ⚠️ 非const成员函数需要外部同步

### 平台支持
- ✅ Windows (MSVC)
- ✅ Linux (GCC, Clang)
- ✅ macOS (Clang)

## 📦 在项目中集成

### 使用CMake

在你的`CMakeLists.txt`中：

```cmake
# 添加TimeLib子目录
add_subdirectory(path/to/TimeLib)

# 链接到你的目标
target_link_libraries(your_target timelib)
```

### 手动集成

1. 将`include/timelib`目录复制到你的项目
2. 将`src/*.cpp`文件添加到你的项目
3. 确保编译器支持C++17

## 🤝 贡献

欢迎贡献代码、报告问题或提出建议！

1. Fork本仓库
2. 创建特性分支 (`git checkout -b feature/AmazingFeature`)
3. 提交更改 (`git commit -m 'Add some AmazingFeature'`)
4. 推送到分支 (`git push origin feature/AmazingFeature`)
5. 开启Pull Request

## 📋 需求

- **编译器**: 支持C++17的编译器
  - MSVC 2017或更高
  - GCC 7或更高
  - Clang 5或更高
- **构建工具**: CMake 3.15+

## 📄 许可证

本项目采用 MIT 许可证 - 详见 [LICENSE](LICENSE) 文件

## 🙏 致谢

TimeLib的设计受到以下项目的启发：
- C++ `<chrono>` 标准库
- Boost.DateTime
- Howard Hinnant的date库

## 📞 联系方式

- 项目主页: [GitHub](https://github.com/yourusername/TimeLib)
- 问题反馈: [Issues](https://github.com/yourusername/TimeLib/issues)

---

<div align="center">

**如果这个项目对你有帮助，请给一个 ⭐️**

Made with ❤️ using C++17

</div>

