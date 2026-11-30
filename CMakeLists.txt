cmake_minimum_required(VERSION 3.10)
project(Forge CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)

file(GLOB SOURCES "src/*.cpp")

add_executable(forge ${SOURCES})

install(TARGETS forge DESTINATION bin)

enable_testing()
add_test(NAME language COMMAND ${CMAKE_SOURCE_DIR}/tests/run_tests.sh $<TARGET_FILE:forge>)
