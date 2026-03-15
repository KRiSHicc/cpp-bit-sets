cmake_minimum_required(VERSION 3.14)
project(SetTests)


set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Скачиваем GTest напрямую с GitHub
include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/03597a01ee50ed33e9dfd640b249b4be3799d395.zip
)

add_executable(run_tests tests.cpp)

# Линкуем с библиотекой GTest
target_link_libraries(run_tests PRIVATE gtest gtest_main)

# Включаем поддержку тестирования в CMake
include(GoogleTest)
gtest_discover_tests(run_tests)
