cmake_minimum_required(VERSION 3.16)
project(group23_tms LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

file(GLOB SRC_FILES "${CMAKE_SOURCE_DIR}/src/*.cpp")
add_executable(group23 ${SRC_FILES})

target_include_directories(group23 PRIVATE ${CMAKE_SOURCE_DIR}/include)