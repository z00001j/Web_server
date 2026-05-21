cmake_minimum_required(VERSION 3.10)
project(WebServer VERSION 1.0 LANGUAGES CXX)

# C++ 标准
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 编译选项
add_compile_options(-Wall -Wextra)

# 头文件目录
include_directories(${PROJECT_SOURCE_DIR}/include)

# 源文件
file(GLOB SOURCES "src/*.cpp")
# 排除 main.cpp（库不需要）
list(REMOVE_ITEM SOURCES "${PROJECT_SOURCE_DIR}/src/main.cpp")

# 构建库（方便测试链接）
add_library(webserver_lib STATIC ${SOURCES})

# 构建可执行文件
add_executable(webserver src/main.cpp)
target_link_libraries(webserver webserver_lib)

# 启用测试
enable_testing()
add_subdirectory(tests)