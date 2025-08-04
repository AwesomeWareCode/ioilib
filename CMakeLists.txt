if("${CMAKE_CURRENT_BINARY_DIR}" MATCHES "${CMAKE_CURRENT_SOURCE_DIR}")
   message(FATAL_ERROR "In-source builds are not allowed.")
endif()

project(ioilib)

set(CMAKE_C_STANDARD 23)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_DISABLE_SOURCE_CHANGES ON)
set(CMAKE_DISABLE_IN_SOURCE_BUILD ON)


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

set(RUST_LINK_ARGS internal_rust_print image_rs)

include_directories(${PROJECT_NAME} PUBLIC include)

# glslang
set(ENABLE_OPT OFF CACHE BOOL "Enables spirv-opt capability if present" FORCE)
set(ENABLE_HLSL OFF CACHE BOOL "Enables HLSL input support" FORCE)
set(ENABLE_EXCEPTIONS OFF CACHE BOOL "Enables Exceptions" FORCE)
set(ENABLE_RTTI OFF CACHE BOOL "Enables RTTI" FORCE)
add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/submodules/glslang/)
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/submodules/glslang/glslang/Include)
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/submodules/glslang/glslang/Public)

set(GLSLANG_LINK_ARGS glslang glslang-default-resource-limits)

# hairetsu
if (CMAKE_BUILD_TYPE STREQUAL "Debug")
set(HAIRETSU_BUILD_FLAG debug)
else()
set(HAIRETSU_BUILD_FLAG release)
endif()

if(${CMAKE_SYSTEM_NAME} STREQUAL "Windows")
set(HAIRETSU_ARGS build --build=${HAIRETSU_BUILD_FLAG} --config=win32-dynamic --root=${CMAKE_CURRENT_SOURCE_DIR}/submodules/hairetsu)
else()
set(HAIRETSU_ARGS build --build=${HAIRETSU_BUILD_FLAG} --config=posix-dynamic --root=${CMAKE_CURRENT_SOURCE_DIR}/submodules/hairetsu)
endif()
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/submodules/hairetsu/res/)
set(HAIRETSU_BUILD_PATH ${CMAKE_CURRENT_SOURCE_DIR}/submodules/hairetsu/out/)
add_custom_command(
    OUTPUT ${CMAKE_CURRENT_BUILD_DIR}/submodules/hairetsu/out/libhairetsu.so
    COMMAND dub ${HAIRETSU_ARGS} --force
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/submodules/hairetsu/
)
add_custom_target(hairetsu_build ALL DEPENDS ${CMAKE_CURRENT_BUILD_DIR}/submodules/hairetsu/out/libhairetsu.so)
set(HAIRETSU_LINK_ARGS PUBLIC hairetsu)

add_library(${PROJECT_NAME} SHARED ${SOURCES})

add_dependencies(${PROJECT_NAME} hairetsu_build)

target_link_directories(${PROJECT_NAME} PUBLIC ${HAIRETSU_BUILD_PATH})
target_link_libraries(${PROJECT_NAME} PUBLIC ${GLSLANG_LINK_ARGS} ${RUST_LINK_ARGS} ${HAIRETSU_LINK_ARGS})

if (CMAKE_BUILD_TYPE STREQUAL "Debug")
target_compile_definitions(${PROJECT_NAME} PUBLIC IOILIB_DEBUG=1)
endif()
if (CMAKE_BUILD_TYPE STREQUAL "RelWithDebInfo")
target_compile_definitions(${PROJECT_NAME} PUBLIC IOILIB_DEBUG=1)
endif()

#target_compile_options(${PROJECT_NAME} PUBLIC -fno-exceptions -fno-rtti)

message("SYSTEM NAME: "${CMAKE_SYSTEM_NAME})

# why the fuck does mingw randomly rename vulkan to vulkan-1 😭
if(${CMAKE_SYSTEM_NAME} STREQUAL "Windows")
target_link_libraries(${PROJECT_NAME} vulkan-1 ws2_32)
else()
target_link_libraries(${PROJECT_NAME} vulkan xcb xcb-icccm xcb-keysyms xkbcommon)
endif()
