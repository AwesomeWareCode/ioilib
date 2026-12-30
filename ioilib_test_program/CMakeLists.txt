cmake_minimum_required(VERSION 3.6)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_C_FLAGS_RELEASE "${CMAKE_C_FLAGS_RELEASE} -Oz")
set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} -Oz")

project(ioilibTestProgram)

if(EMSCRIPTEN)
  set(CMAKE_EXECUTABLE_SUFFIX ".html")
endif()

file(GLOB_RECURSE sources src/*.cpp)

add_executable(${PROJECT_NAME} ${sources})

if(EMSCRIPTEN)
  target_link_options(${PROJECT_NAME} PRIVATE "SHELL:--preload-file ${CMAKE_CURRENT_SOURCE_DIR}/assets@/assets")
endif()
target_link_libraries(${PROJECT_NAME} ioilib)
target_compile_options(${PROJECT_NAME} PRIVATE -fno-exceptions -fno-rtti)
