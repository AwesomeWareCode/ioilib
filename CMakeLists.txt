cmake_minimum_required(VERSION 3.21)

if(APPLE)
enable_language(OBJCXX)
endif()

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
    FILE(GLOB_RECURSE SOURCES ${_SOURCES} src/platform/shared/*.cpp src/platform/shared/*.c src/platform/win32/*.cpp src/platform/win32/*.c)
endif()
if(${CMAKE_SYSTEM_NAME} STREQUAL "Linux")
    FILE(GLOB_RECURSE SOURCES ${_SOURCES} src/platform/shared/*.cpp src/platform/shared/*.c src/platform/linux/*.cpp src/platform/linux/*.c)
endif()
if(${CMAKE_SYSTEM_NAME} STREQUAL "Darwin")
    FILE(GLOB_RECURSE SOURCES ${_SOURCES} 
        src/platform/shared/*.cpp   src/platform/shared/*.c 
        src/platform/apple/*.cpp    src/platform/apple/*.c
        src/platform/apple/*.mm     src/platform/apple/*.m
    )
endif()

set(Rust_TOOLCHAIN nightly)
include(FetchContent)
FetchContent_Declare(
    Corrosion
    GIT_REPOSITORY https://github.com/corrosion-rs/corrosion.git
    GIT_TAG v0.6 # Optionally specify a commit hash, version tag or branch here
)
FetchContent_MakeAvailable(Corrosion)

corrosion_import_crate(MANIFEST_PATH ${CMAKE_CURRENT_SOURCE_DIR}/Cargo.toml)

include_directories(${PROJECT_NAME} PUBLIC include)

# on apple (at least, monterery) we need to assure cmake we have unix threads.
IF(APPLE)
    set(CMAKE_THREAD_LIBS_INIT "-lpthread")
    set(CMAKE_HAVE_THREADS_LIBRARY 1)
    set(CMAKE_USE_WIN32_THREADS_INIT 0)
    set(CMAKE_USE_PTHREADS_INIT 1)
    set(THREADS_PREFER_PTHREAD_FLAG ON)
ENDIF()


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

if(MINGW)
set(GLSLANG_LINK_ARGS glslangd glslang-default-resource-limitsd)
else()
set(GLSLANG_LINK_ARGS glslang glslang-default-resource-limits)
endif()

add_library(${PROJECT_NAME} SHARED ${SOURCES})
target_link_libraries(${PROJECT_NAME} PRIVATE ioilib_rust ${GLSLANG_LINK_ARGS})

target_link_directories(${PROJECT_NAME} PUBLIC ${CMAKE_BINARY_DIR})
set_target_properties(${PROJECT_NAME} PROPERTIES INTERPROCEDURAL_OPTIMIZATION TRUE)

if (CMAKE_BUILD_TYPE STREQUAL "Debug")
    target_compile_definitions(${PROJECT_NAME} PUBLIC IOILIB_DEBUG=1)
endif()
if (CMAKE_BUILD_TYPE STREQUAL "RelWithDebInfo")
    target_compile_definitions(${PROJECT_NAME} PUBLIC IOILIB_DEBUG=1)
endif()


# if (CMAKE_BUILD_TYPE STREQUAL "Release" AND NOT WIN32)
#     add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
#     COMMAND ${CMAKE_STRIP} ${CMAKE_LIBRARY_OUTPUT_DIRECTORY}/$<TARGET_FILE_NAME:${PROJECT_NAME}>)
# endif()

message("SYSTEM NAME: "${CMAKE_SYSTEM_NAME})

if(WIN32)
    set(CMAKE_EXE_LINKER_FLAGS_INIT "-fuse-ld=lld")
    set(CMAKE_MODULE_LINKER_FLAGS_INIT "-fuse-ld=lld")
    set(CMAKE_SHARED_LINKER_FLAGS_INIT "-fuse-ld=lld")
endif()


target_include_directories(${PROJECT_NAME} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src/renderer/vulkan/include/)
if(MSVC)
    target_compile_options(${PROJECT_NAME} PRIVATE /wd4244 /wd4267)
    target_link_libraries(${PROJECT_NAME} PRIVATE ws2_32)
elseif(MINGW)
    link_directories(/usr/x86_64-w64-mingw32/sys-root/mingw/bin/)
    include_directories(/usr/x86_64-w64-mingw32/sys-root/mingw/include/)
    target_compile_options(${PROJECT_NAME} PRIVATE -fno-exceptions)
    target_link_libraries(${PROJECT_NAME} PRIVATE ws2_32)
elseif(APPLE)
    find_package(Vulkan REQUIRED)
    target_include_directories(${PROJECT_NAME} PRIVATE ${Vulkan_INCLUDE_DIRS})
    target_compile_options(${PROJECT_NAME} PRIVATE -fno-exceptions -fno-rtti -Wno-nullability-completeness)
    include_directories(${Vulkan_INCLUDE_DIRS})
    target_link_libraries(${PROJECT_NAME} PRIVATE ${Vulkan_LIBRARIES} objc)
    target_link_libraries(${PROJECT_NAME} PRIVATE "-framework Foundation")
    target_link_libraries(${PROJECT_NAME} PRIVATE "-framework Cocoa")
    target_link_libraries(${PROJECT_NAME} PRIVATE "-framework IOKit")
    target_link_libraries(${PROJECT_NAME} PRIVATE "-framework QuartzCore")
    set_target_properties(${PROJECT_NAME} PROPERTIES LINK_FLAGS "-Wl,-F/Library/Frameworks")
else()
    # use pkg-config to get the include directories for gtk/qt (though we do not link to them, we dlopen them).
    find_package(PkgConfig REQUIRED)

    pkg_check_modules(GTK REQUIRED IMPORTED_TARGET gtk+-3.0)
    target_include_directories(${PROJECT_NAME} PRIVATE ${GTK_INCLUDE_DIRS})

    target_compile_options(${PROJECT_NAME} PRIVATE -fno-exceptions -Wno-nullability-completeness)
    include_directories(${Vulkan_INCLUDE_DIRS})
    target_link_libraries(${PROJECT_NAME} PRIVATE )


    if(${CMAKE_SYSTEM_NAME} STREQUAL "Linux")
        if (CMAKE_BUILD_TYPE STREQUAL "Debug" OR CMAKE_BUILD_TYPE STREQUAL "RelWithDebInfo")
            target_link_libraries(${PROJECT_NAME} PRIVATE input xcb xcb-icccm xcb-keysyms xcb-cursor xkbcommon-x11 wayland-client wayland-server)
        endif()
    endif()
endif()
