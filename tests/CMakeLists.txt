# Google Test（自动下载）
include(FetchContent)
FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG        v1.14.0
)
FetchContent_MakeAvailable(googletest)

# 编译选项（抑制 gtest 警告）
add_compile_options(-Wno-sign-compare)

# 测试可执行文件
add_executable(test_http_request test_http_request.cpp)
target_link_libraries(test_http_request webserver_lib gtest_main)

add_executable(test_http_response test_http_response.cpp)
target_link_libraries(test_http_response webserver_lib gtest_main)

add_executable(test_router test_router.cpp)
target_link_libraries(test_router webserver_lib gtest_main)

add_executable(test_utils test_utils.cpp)
target_link_libraries(test_utils webserver_lib gtest_main)

# 注册测试
include(GoogleTest)
gtest_discover_tests(test_http_request)
gtest_discover_tests(test_http_response)
gtest_discover_tests(test_router)
gtest_discover_tests(test_utils)