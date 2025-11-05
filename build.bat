@echo off
REM TimeLib Windows 构建脚本

echo =======================================
echo TimeLib - 构建脚本
echo =======================================

REM 检查CMake是否安装
where cmake >nul 2>nul
if %ERRORLEVEL% NEQ 0 (
    echo 错误: 未找到CMake，请先安装CMake
    exit /b 1
)

REM 创建构建目录
if not exist build mkdir build
cd build

echo.
echo [1/3] 配置项目...
cmake .. -DCMAKE_BUILD_TYPE=Release
if %ERRORLEVEL% NEQ 0 (
    echo 错误: CMake配置失败
    cd ..
    exit /b 1
)

echo.
echo [2/3] 编译项目...
cmake --build . --config Release
if %ERRORLEVEL% NEQ 0 (
    echo 错误: 编译失败
    cd ..
    exit /b 1
)

echo.
echo [3/3] 构建完成！
echo.
echo 可执行文件:
echo   - bin\example.exe      (示例程序)
echo   - bin\benchmark.exe    (性能测试)
echo   - bin\tests\*.exe      (单元测试)
echo.
echo 运行示例: cd build\bin ^&^& example.exe
echo 运行基准测试: cd build\bin ^&^& benchmark.exe
echo 运行测试: cd build ^&^& ctest --output-on-failure
echo.

cd ..

