cmake_minimum_required(VERSION 3.14)
project(RISCSimulator LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra -Wpedantic")
set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} -g -O0")
set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} -O3")

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include_directories(${PROJECT_SOURCE_DIR}/include)

set(SIMULATOR_SOURCES
    src/Instructions.cpp
    src/RegisterFile.cpp
    src/Memory.cpp
    src/Machine.cpp
    src/Assembler.cpp
    )

add_library(risc_simulator STATIC ${SIMULATOR_SOURCES})
target_include_directories(risc_simulator PUBLIC ${PROJECT_SOURCE_DIR}/include)

add_executable(risc_sim src/main.cpp)
target_link_libraries(risc_sim risc_simulator)


#[[
include(FetchContent)
FetchContent_Declare(
    googletest
    GIT_REPOSITORY
    GIT_TAG
)

set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()

set(TEST_SOURCES
    gtest/test_register_file.cpp)

add_executable(risc_tests $(TEST_SOURCES))
target_link_libraries(risc_tests risc_simulator gtest_main)

include(GoogleTest)
gtest_discover_tests(risc_tests)
]]