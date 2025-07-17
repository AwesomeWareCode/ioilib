project(ioilib)

set(CMAKE_C_STANDARD 23)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

FILE(GLOB_RECURSE SOURCES src/*.cpp src/*.hpp src/*.c src/*.h)

set(Rust_TOOLCHAIN nightly)
include(FetchContent)
FetchContent_Declare(
    Corrosion
    GIT_REPOSITORY https://github.com/corrosion-rs/corrosion.git
    GIT_TAG v0.5 # Optionally specify a commit hash, version tag or branch here
)
FetchContent_MakeAvailable(Corrosion)

corrosion_import_crate(MANIFEST_PATH ${CMAKE_CURRENT_SOURCE_DIR}/src/utils/print/Cargo.toml)
corrosion_import_crate(MANIFEST_PATH ${CMAKE_CURRENT_SOURCE_DIR}/src/image/Cargo.toml)

include_directories(${PROJECT_NAME} PUBLIC include)

set(ENABLE_OPT "0" CACHE STRING "")
add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/glslang/)
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/glslang/glslang/Include)
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/glslang/glslang/Public)

add_library(${PROJECT_NAME} SHARED ${SOURCES})

target_link_libraries(${PROJECT_NAME} vulkan internal_rust_print image_rs glslang glslang-default-resource-limits SPIRV)

message("SYSTEM NAME: "${CMAKE_SYSTEM_NAME})

if(${CMAKE_SYSTEM_NAME} STREQUAL "Windows")
else()
target_link_libraries(${PROJECT_NAME} xcb xcb-icccm xcb-keysyms xkbcommon)
endif()


if (CMAKE_BUILD_TYPE STREQUAL "Debug")
target_compile_definitions(${PROJECT_NAME} PUBLIC IOILIB_DEBUG=1)
endif()

target_compile_options(${PROJECT_NAME} PUBLIC -fno-exceptions)
