#!/bin/bash
# TimeLib - 运行所有单元测试

echo "======================================="
echo "TimeLib - 单元测试运行器"
echo "======================================="
echo ""

# 颜色定义
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
NC='\033[0m' # No Color

# 测试计数
TOTAL_TESTS=0
PASSED_TESTS=0
FAILED_TESTS=0

# 运行单个测试
run_test() {
    local test_name=$1
    local test_executable=$2
    
    echo "运行测试: $test_name"
    TOTAL_TESTS=$((TOTAL_TESTS + 1))
    
    if $test_executable; then
        echo -e "${GREEN}✓ $test_name 通过${NC}"
        PASSED_TESTS=$((PASSED_TESTS + 1))
        return 0
    else
        echo -e "${RED}✗ $test_name 失败${NC}"
        FAILED_TESTS=$((FAILED_TESTS + 1))
        return 1
    fi
    echo ""
}

# 检查构建目录
if [ ! -d "../build" ]; then
    echo -e "${RED}错误: 构建目录不存在，请先运行 build.sh${NC}"
    exit 1
fi

cd ../build/bin/tests || exit 1

# 运行所有测试
run_test "Duration测试" "./test_duration"
run_test "DateTime测试" "./test_datetime"

# 输出总结
echo ""
echo "======================================="
echo "测试总结"
echo "======================================="
echo "总测试数: $TOTAL_TESTS"
echo -e "${GREEN}通过: $PASSED_TESTS${NC}"
if [ $FAILED_TESTS -gt 0 ]; then
    echo -e "${RED}失败: $FAILED_TESTS${NC}"
    exit 1
else
    echo -e "${GREEN}✓ 所有测试通过！${NC}"
    exit 0
fi

