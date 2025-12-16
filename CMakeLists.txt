cmake_minimum_required(VERSION 3.21)

if("${CMAKE_BINARY_DIR}" MATCHES "${CMAKE_CURRENT_SOURCE_DIR}")
    message(FATAL_ERROR "In-source builds are not allowed.")
endif()

project(ioilib)

set(CMAKE_C_STANDARD 23)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_DISABLE_SOURCE_CHANGES ON)
set(CMAKE_DISABLE_IN_SOURCE_BUILD ON)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}")

set(CIRCUMSIZING_FLAGS "-fvisibility=hidden -fvisibility-inlines-hidden -ffunction-sections -fdata-sections")
set(CMAKE_C_FLAGS_RELEASE "${CMAKE_C_FLAGS_RELEASE} ${CIRCUMSIZING_FLAGS}")
set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} ${CIRCUMSIZING_FLAGS}")
set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -Wl,--gc-sections")

# because we are so lazy that it starts to take effort: get a glob of every file in the src directory, and then filter out the platform directory and add it back later based on the platform.
FILE(GLOB_RECURSE _SOURCES src/*.cpp src/*.c)
list(FILTER _SOURCES EXCLUDE REGEX "src\/platform\/(.*).(cpp|c)$")
list(FILTER _SOURCES EXCLUDE REGEX "target/(.*)$")

if(${CMAKE_SYSTEM_NAME} STREQUAL "Windows")
    FILE(GLOB_RECURSE SOURCES ${_SOURCES} src/platform/shared/*.cpp src/platform/shared/*.c src/platform/win32/*.cpp src/*.c)
endif()
if(${CMAKE_SYSTEM_NAME} STREQUAL "Linux")
    FILE(GLOB_RECURSE SOURCES ${_SOURCES} src/platform/shared/*.cpp src/platform/shared/*.c src/platform/linux/*.cpp src/platform/linux/*.c)
endif()

set(Rust_TOOLCHAIN nightly)
include(FetchContent)
FetchContent_Declare(
    Corrosion
    GIT_REPOSITORY https://github.com/corrosion-rs/corrosion.git
    GIT_TAG v0.5 # Optionally specify a commit hash, version tag or branch here
)
FetchContent_MakeAvailable(Corrosion)

corrosion_import_crate(MANIFEST_PATH ${CMAKE_CURRENT_SOURCE_DIR}/Cargo.toml)

include_directories(${PROJECT_NAME} PUBLIC include)
# unordered_dense
add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/submodules/unordered_dense)
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/submodules/unordered_dense/include)

# glslang
set(ENABLE_OPT OFF CACHE BOOL "Enables spirv-opt capability if present" FORCE)
set(ENABLE_HLSL OFF CACHE BOOL "Enables HLSL input support" FORCE)
set(ENABLE_EXCEPTIONS OFF CACHE BOOL "Enables Exceptions" FORCE)
set(ENABLE_RTTI OFF CACHE BOOL "Enables RTTI" FORCE)
set(GLSLANG_TESTS OFF CACHE BOOL "Enable glslang testing" FORCE)
set(ENABLE_GLSLANG_BINARIES OFF CACHE BOOL "Builds glslang and spirv-remap" FORCE)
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

set(HAIRETSU_ARGS build --build=${HAIRETSU_BUILD_FLAG} --config=none-dynamic --root=${CMAKE_CURRENT_SOURCE_DIR}/submodules/hairetsu)

if(MSVC)
    set(HAIRETSU_OUTPUT hairetsu.dll)
    add_custom_command(
    OUTPUT ${CMAKE_BINARY_DIR}/${HAIRETSU_OUTPUT}
    COMMAND dub ${HAIRETSU_ARGS} --compiler=ldc2 --force
    COMMAND ${CMAKE_COMMAND} -E copy "${CMAKE_CURRENT_SOURCE_DIR}/submodules/hairetsu/out/hairetsu.dll" "${CMAKE_BINARY_DIR}"
    COMMAND ${CMAKE_COMMAND} -E copy "${CMAKE_CURRENT_SOURCE_DIR}/submodules/hairetsu/out/hairetsu.lib" "${CMAKE_BINARY_DIR}"
    COMMAND ${CMAKE_COMMAND} -E copy "${CMAKE_CURRENT_SOURCE_DIR}/submodules/hairetsu/out/hairetsu.exp" "${CMAKE_BINARY_DIR}"
    COMMAND ${CMAKE_COMMAND} -E copy "${CMAKE_CURRENT_SOURCE_DIR}/submodules/hairetsu/out/hairetsu.pdb" "${CMAKE_BINARY_DIR}"
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/submodules/hairetsu/
)
else()
    set(HAIRETSU_OUTPUT libhairetsu.so)
    add_custom_command(
    OUTPUT ${CMAKE_BINARY_DIR}/${HAIRETSU_OUTPUT}
    COMMAND dub ${HAIRETSU_ARGS} --compiler=ldc2 --force
    COMMAND cp "${CMAKE_CURRENT_SOURCE_DIR}/submodules/hairetsu/out/libhairetsu.so" "${CMAKE_BINARY_DIR}"
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/submodules/hairetsu/
)
endif()

message(STATUS ${COPY_COMMAND})
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/submodules/hairetsu/include/)

add_custom_target(hairetsu_build ALL DEPENDS ${CMAKE_BINARY_DIR}/${HAIRETSU_OUTPUT})

add_library(${PROJECT_NAME} SHARED ${SOURCES})

add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_STRIP} ${CMAKE_LIBRARY_OUTPUT_DIRECTORY}/$<TARGET_FILE_NAME:${PROJECT_NAME}>)

add_dependencies(${PROJECT_NAME} hairetsu_build)

target_link_directories(${PROJECT_NAME} PUBLIC ${CMAKE_BINARY_DIR})
target_link_libraries(${PROJECT_NAME} PUBLIC hairetsu ioilib_rust ${GLSLANG_LINK_ARGS})
set_target_properties(${PROJECT_NAME} PROPERTIES INTERPROCEDURAL_OPTIMIZATION TRUE)

if (CMAKE_BUILD_TYPE STREQUAL "Debug")
    target_compile_definitions(${PROJECT_NAME} PUBLIC IOILIB_DEBUG=1)
endif()
if (CMAKE_BUILD_TYPE STREQUAL "RelWithDebInfo")
    target_compile_definitions(${PROJECT_NAME} PUBLIC IOILIB_DEBUG=1)
endif()

message("SYSTEM NAME: "${CMAKE_SYSTEM_NAME})

if(MSVC)
    find_package(Vulkan REQUIRED)
    target_include_directories(${PROJECT_NAME} PRIVATE ${Vulkan_INCLUDE_DIRS})
    target_compile_options(${PROJECT_NAME} PRIVATE /wd4244 /wd4267)
    target_link_libraries(${PROJECT_NAME} PRIVATE ${Vulkan_LIBRARIES} ws2_32)
elseif(MINGW)
    link_directories(/usr/x86_64-w64-mingw32/sys-root/mingw/bin/)
    include_directories(/usr/x86_64-w64-mingw32/sys-root/mingw/include/)
    target_compile_options(${PROJECT_NAME} PRIVATE -fno-exceptions -fno-rtti)
    target_link_libraries(${PROJECT_NAME} PRIVATE vulkan-1 ws2_32)
else()
    find_package(Vulkan REQUIRED)
    target_include_directories(${PROJECT_NAME} PRIVATE ${Vulkan_INCLUDE_DIRS})
    target_compile_options(${PROJECT_NAME} PRIVATE -fno-exceptions -fno-rtti -Wno-nullability-completeness)
    include_directories(${Vulkan_INCLUDE_DIRS})
    target_link_libraries(${PROJECT_NAME} PRIVATE ${Vulkan_LIBRARIES} xkbcommon udev)

    if (CMAKE_BUILD_TYPE STREQUAL "Debug")
        target_link_libraries(${PROJECT_NAME} PRIVATE ${Vulkan_LIBRARIES} xcb xcb-icccm xcb-keysyms xcb-cursor xkbcommon-x11)
    endif()
endif()
