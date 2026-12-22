cmake_minimum_required(VERSION 3.10)
project(BTreeAssignment CXX)
set(CMAKE_CXX_STANDARD 17)
file(GLOB SRC_FILES ${CMAKE_SOURCE_DIR}/src/*.cpp)   # every .cpp in src/
add_executable(BTreeAssignment ${SRC_FILES})