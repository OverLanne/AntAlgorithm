cmake_minimum_required(VERSION 3.10)
project(AntAlgorithm VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} /W4 /utf-8")

include_directories(include)

file(GLOB_RECURSE SOURCES src/*.cpp)

add_executable(AntAlgorithm ${SOURCES})
