@echo off
REM TimeLib - 运行所有单元测试 (Windows)

echo =======================================
echo TimeLib - 单元测试运行器
echo =======================================
echo.

set TOTAL_TESTS=0
set PASSED_TESTS=0
set FAILED_TESTS=0

REM 检查构建目录
if not exist "..\build\bin\tests" (
    echo 错误: 测试目录不存在，请先运行 build.bat
    exit /b 1
)

cd ..\build\bin\tests

REM 运行 Duration 测试
echo 运行测试: Duration测试
set /A TOTAL_TESTS+=1
test_duration.exe
if %ERRORLEVEL% EQU 0 (
    echo [92m✓ Duration测试 通过[0m
    set /A PASSED_TESTS+=1
) else (
    echo [91m✗ Duration测试 失败[0m
    set /A FAILED_TESTS+=1
)
echo.

REM 运行 DateTime 测试
echo 运行测试: DateTime测试
set /A TOTAL_TESTS+=1
test_datetime.exe
if %ERRORLEVEL% EQU 0 (
    echo [92m✓ DateTime测试 通过[0m
    set /A PASSED_TESTS+=1
) else (
    echo [91m✗ DateTime测试 失败[0m
    set /A FAILED_TESTS+=1
)
echo.

REM 输出总结
echo =======================================
echo 测试总结
echo =======================================
echo 总测试数: %TOTAL_TESTS%
echo 通过: %PASSED_TESTS%
echo 失败: %FAILED_TESTS%

if %FAILED_TESTS% GTR 0 (
    echo [91m测试失败！[0m
    exit /b 1
) else (
    echo [92m✓ 所有测试通过！[0m
    exit /b 0
)

