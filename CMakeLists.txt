# cmakelist.txt
cmake_minimum_required(VERSION 3.10)  # 指定最小 CMake 版本
project(WebServer VERSION 1.0)         # 项目名称和版本

# 设置 C++ 标准
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 设置可执行文件的输出目录
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# 设置包含目录
include_directories(include)

# 查找源文件
file(GLOB_RECURSE SOURCES "src/*.cpp")

# 添加可执行文件
add_executable(webserver ${SOURCES})

# 设置目标属性
target_compile_features(webserver PRIVATE cxx_std_11)