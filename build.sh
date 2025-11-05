#!/bin/bash
# TimeLib Unix/Linux 构建脚本

echo "======================================="
echo "TimeLib - 构建脚本"
echo "======================================="

# 检查CMake是否安装
if ! command -v cmake &> /dev/null; then
    echo "错误: 未找到CMake，请先安装CMake"
    exit 1
fi

# 创建构建目录
mkdir -p build
cd build

echo ""
echo "[1/3] 配置项目..."
cmake .. -DCMAKE_BUILD_TYPE=Release
if [ $? -ne 0 ]; then
    echo "错误: CMake配置失败"
    cd ..
    exit 1
fi

echo ""
echo "[2/3] 编译项目..."
cmake --build . --config Release
if [ $? -ne 0 ]; then
    echo "错误: 编译失败"
    cd ..
    exit 1
fi

echo ""
echo "[3/3] 构建完成！"
echo ""
echo "可执行文件:"
echo "  - bin/example      (示例程序)"
echo "  - bin/benchmark    (性能测试)"
echo "  - bin/tests/*      (单元测试)"
echo ""
echo "运行示例: cd build/bin && ./example"
echo "运行基准测试: cd build/bin && ./benchmark"
echo "运行测试: cd build && ctest --output-on-failure"
echo ""

cd ..

