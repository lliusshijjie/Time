cmake_minimum_required(VERSION 3.15)
project(TimeLib VERSION 1.0.0 LANGUAGES CXX)

# 选项
option(TIMELIB_BUILD_TESTS "Build the tests" OFF)
option(TIMELIB_BUILD_EXAMPLES "Build the examples" OFF)
option(TIMELIB_BUILD_BENCHMARK "Build the benchmark" OFF)
option(TIMELIB_ENABLE_WARNINGS "Enable warnings" ON)

# 设置C++标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# 编译选项
if(TIMELIB_ENABLE_WARNINGS)
    if(MSVC)
        add_compile_options(/W4 /wd4819)  # 禁用C4819警告（文件编码）
        if(CMAKE_BUILD_TYPE STREQUAL "Release")
            add_compile_options(/WX)  # 警告视为错误（仅Release模式）
        endif()
    else()
        add_compile_options(-Wall -Wextra -Wpedantic)
        if(CMAKE_BUILD_TYPE STREQUAL "Release")
            add_compile_options(-Werror)  # 警告视为错误（仅Release模式）
        endif()
    endif()
endif()

# 启用优化
if(CMAKE_BUILD_TYPE STREQUAL "Release")
    if(MSVC)
        add_compile_options(/O2)
    else()
        add_compile_options(-O3)
    endif()
    add_definitions(-DNDEBUG)
endif()

# 头文件目录
include_directories(${CMAKE_SOURCE_DIR}/include)

# 库源文件
file(GLOB_RECURSE TIMELIB_SOURCES "src/*.cpp")
add_library(timelib ${TIMELIB_SOURCES})

# 设置库的输出目录
set_target_properties(timelib PROPERTIES
    ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib"
    LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib"
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)

# 头文件接口
target_include_directories(timelib PUBLIC 
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

# 示例程序
if(TIMELIB_BUILD_EXAMPLES)
    add_executable(example examples/main.cpp)
    target_link_libraries(example timelib)
    set_target_properties(example PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
    )
endif()

# 性能测试
if(TIMELIB_BUILD_BENCHMARK)
    add_executable(benchmark examples/benchmark.cpp)
    target_link_libraries(benchmark timelib)
    set_target_properties(benchmark PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
    )
endif()

# 单元测试
if(TIMELIB_BUILD_TESTS)
    enable_testing()
    
    # Duration 测试
    add_executable(test_duration tests/test_duration.cpp)
    target_link_libraries(test_duration timelib)
    add_test(NAME test_duration COMMAND test_duration)
    set_target_properties(test_duration PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin/tests"
    )
    
    # DateTime 测试
    add_executable(test_datetime tests/test_datetime.cpp)
    target_link_libraries(test_datetime timelib)
    add_test(NAME test_datetime COMMAND test_datetime)
    set_target_properties(test_datetime PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin/tests"
    )
endif()

# 安装规则
install(TARGETS timelib
    EXPORT TimeLibTargets
    ARCHIVE DESTINATION lib
    LIBRARY DESTINATION lib
    RUNTIME DESTINATION bin
)

install(DIRECTORY include/ DESTINATION include)

# 导出配置
install(EXPORT TimeLibTargets
    FILE TimeLibTargets.cmake
    NAMESPACE TimeLib::
    DESTINATION lib/cmake/TimeLib
)

# 生成配置文件
include(CMakePackageConfigHelpers)
write_basic_package_version_file(
    "${CMAKE_CURRENT_BINARY_DIR}/TimeLibConfigVersion.cmake"
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY AnyNewerVersion
)

configure_package_config_file(
    "${CMAKE_CURRENT_SOURCE_DIR}/cmake/TimeLibConfig.cmake.in"
    "${CMAKE_CURRENT_BINARY_DIR}/TimeLibConfig.cmake"
    INSTALL_DESTINATION lib/cmake/TimeLib
)

install(FILES
    "${CMAKE_CURRENT_BINARY_DIR}/TimeLibConfig.cmake"
    "${CMAKE_CURRENT_BINARY_DIR}/TimeLibConfigVersion.cmake"
    DESTINATION lib/cmake/TimeLib
)

