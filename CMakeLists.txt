cmake_minimum_required(VERSION 3.15)
project(rates_pricing_cpp LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
add_compile_options(-Wall -Wextra -Wpedantic)

add_library(rates src/black76.cpp src/curve.cpp)
target_include_directories(rates PUBLIC include)

add_executable(demo src/main.cpp)
target_link_libraries(demo PRIVATE rates)

enable_testing()
add_executable(tests tests/tests.cpp)
target_link_libraries(tests PRIVATE rates)
add_test(NAME unit COMMAND tests)
