cmake_minimum_required(VERSION 3.6)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_C_FLAGS_RELEASE "${CMAKE_C_FLAGS_RELEASE} -Oz")
set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} -Oz")

project(ioilibTestProgram)

file(GLOB_RECURSE sources src/*.cpp)

add_executable(${PROJECT_NAME} ${sources})

target_link_libraries(${PROJECT_NAME} ioilib)
target_compile_options(${PROJECT_NAME} PRIVATE -fno-exceptions -fno-rtti)
