# TimeLib 项目结构

本文档详细说明了 TimeLib 项目的目录结构和文件组织。

## 📁 目录树

```
TimeLib/
├── .github/                    # GitHub配置
│   └── workflows/
│       └── ci.yml              # CI/CD工作流配置
│
├── cmake/                      # CMake配置文件
│   └── TimeLibConfig.cmake.in # 包配置模板
│
├── docs/                       # 📚 文档目录
│   ├── README.md               # 文档导航
│   ├── QUICKSTART.md           # 快速入门指南
│   ├── USAGE.md                # 详细使用指南
│   ├── API.md                  # API参考手册
│   └── DESIGN.md               # 设计文档
│
├── examples/                   # 💡 示例程序
│   ├── main.cpp                # 功能演示
│   └── benchmark.cpp           # 性能基准测试
│
├── include/                    # 📦 头文件
│   └── timelib/
│       ├── clock.h             # 时钟类
│       ├── datetime.h          # 日历时间类
│       ├── duration.h          # 时间段类
│       ├── sleep.h             # 睡眠功能
│       ├── timelib.h           # 主头文件（包含所有组件）
│       ├── timepoint.h         # 时间点类
│       └── timezone.h          # 时区类
│
├── src/                        # 🔧 实现文件
│   ├── clock.cpp               # 时钟实现
│   ├── datetime.cpp            # 日历时间实现
│   ├── sleep.cpp               # 睡眠功能实现
│   └── timezone.cpp            # 时区实现
│
├── tests/                      # 🧪 单元测试
│   ├── test_duration.cpp       # Duration测试
│   └── test_datetime.cpp       # DateTime测试
│
├── .clang-format               # 代码格式化配置
├── .gitignore                  # Git忽略规则
├── build.bat                   # Windows构建脚本
├── build.sh                    # Linux/macOS构建脚本
├── CMakeLists.txt              # CMake主配置文件
├── LICENSE                     # MIT许可证
└── README.md                   # 项目主README
```

## 📂 目录说明

### `.github/`
GitHub相关配置文件，包含CI/CD工作流定义。
- **workflows/ci.yml**: 自动化构建和测试配置

### `cmake/`
CMake配置文件和模板。
- **TimeLibConfig.cmake.in**: 用于生成包配置文件的模板

### `docs/` ⭐
**所有文档集中在这里**，便于查找和维护。

| 文件 | 用途 | 目标读者 |
|-----|------|---------|
| README.md | 文档导航和索引 | 所有用户 |
| QUICKSTART.md | 5分钟快速上手 | 新手 |
| USAGE.md | 详细使用指南 | 所有用户 |
| API.md | API参考手册 | 开发者 |
| DESIGN.md | 架构和设计文档 | 贡献者/深度用户 |

### `examples/`
示例程序展示TimeLib的各种功能。

| 文件 | 说明 |
|-----|------|
| main.cpp | 展示所有核心功能的使用方法 |
| benchmark.cpp | 性能基准测试，对比各操作的性能 |

### `include/timelib/`
**公共头文件目录**，包含所有对外接口。

#### 核心组件
| 头文件 | 描述 | 主要类/函数 |
|--------|------|------------|
| duration.h | 时间段类 | Duration, 字面量 |
| timepoint.h | 时间点类 | TimePoint |
| clock.h | 时钟类 | SystemClock, SteadyClock, HighResolutionClock |
| datetime.h | 日历时间类 | DateTime, Weekday, Month |
| timezone.h | 时区类 | TimeZone |
| sleep.h | 睡眠功能 | sleep_for, sleep_until, busy_sleep_for |
| timelib.h | 主头文件 | 包含所有组件，Timer, ScopedTimer |

#### 使用建议
```cpp
// 方式1：包含主头文件（推荐）
#include "timelib/timelib.h"

// 方式2：按需包含
#include "timelib/duration.h"
#include "timelib/clock.h"
```

### `src/`
**实现文件目录**，包含各个类的实现。

| 文件 | 对应头文件 | 说明 |
|-----|----------|------|
| clock.cpp | clock.h | 时钟实现，与std::chrono接口 |
| datetime.cpp | datetime.h | 日历计算、格式化实现 |
| timezone.cpp | timezone.h | 时区转换实现 |
| sleep.cpp | sleep.h | 睡眠功能实现 |

**注意**: duration.h 和 timepoint.h 是纯头文件实现（header-only）。

### `tests/`
**单元测试目录**，使用简单的断言进行测试。

| 文件 | 测试内容 |
|-----|---------|
| test_duration.cpp | Duration类的所有功能 |
| test_datetime.cpp | DateTime类的所有功能 |

运行测试：
```bash
cd build
ctest --output-on-failure
```

## 📝 配置文件

### `.clang-format`
代码格式化配置，定义代码风格。

使用方法：
```bash
# 格式化所有代码
clang-format -i include/**/*.h src/**/*.cpp

# 检查格式
clang-format --dry-run --Werror include/**/*.h src/**/*.cpp
```

### `.gitignore`
Git版本控制忽略规则，排除：
- 构建目录（build/）
- 编译产物（*.o, *.a, *.exe等）
- IDE配置文件
- 临时文件

### `CMakeLists.txt`
CMake主配置文件，定义：
- 项目设置和依赖
- 编译选项和标志
- 目标定义（库、示例、测试）
- 安装规则

## 🔨 构建脚本

### `build.bat` (Windows)
Windows平台的一键构建脚本。

### `build.sh` (Linux/macOS)
Unix平台的一键构建脚本。

使用方法：
```bash
./build.sh        # 默认Release构建
```

## 📦 构建输出

构建后的目录结构：
```
build/
├── bin/                    # 可执行文件
│   ├── example             # 示例程序
│   ├── benchmark           # 性能测试
│   └── tests/              # 测试程序
│       ├── test_duration
│       └── test_datetime
├── lib/                    # 库文件
│   └── libtimelib.a
└── [其他CMake生成文件]
```

## 🎯 文件查找指南

### 我想...

**学习如何使用TimeLib**
→ 查看 `docs/QUICKSTART.md`

**查找特定API**
→ 查看 `docs/API.md` 或对应的头文件

**了解实现细节**
→ 查看 `docs/DESIGN.md` 和 `src/` 目录

**运行示例**
→ 查看 `examples/main.cpp` 或运行 `build/bin/example`

**运行测试**
→ 执行 `ctest` 在 build 目录中

**修改代码风格**
→ 编辑 `.clang-format`

**添加CI/CD**
→ 修改 `.github/workflows/ci.yml`

## 📊 文件统计

```
头文件 (include/timelib/):  7个
实现文件 (src/):            4个
示例程序 (examples/):       2个
单元测试 (tests/):          2个
文档文件 (docs/):           5个
配置文件 (根目录):          6个
```

## 🔄 添加新功能

### 添加新的时间类
1. 在 `include/timelib/` 创建头文件
2. 在 `src/` 创建实现文件（如需要）
3. 在 `timelib.h` 中包含新头文件
4. 在 `tests/` 添加单元测试
5. 更新 `docs/API.md`

### 添加新示例
1. 在 `examples/` 创建新的cpp文件
2. 在 `CMakeLists.txt` 添加新的可执行目标
3. 更新 README.md 提及新示例

### 添加新测试
1. 在 `tests/` 创建测试文件
2. 在 `CMakeLists.txt` 添加测试目标
3. 使用 `add_test()` 注册测试

## 📚 相关文档

- [README.md](README.md) - 项目概述
- [docs/DESIGN.md](docs/DESIGN.md) - 设计决策和架构
- [CMakeLists.txt](CMakeLists.txt) - 构建配置

---

**保持结构清晰，便于维护！** 🚀

