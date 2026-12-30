cmake_minimum_required(VERSION 3.20)

if(APPLE)
  enable_language(OBJCXX)
endif()


# undocumented for a reason! this is here only for the rust crate
option(IOILIB_IGNORE_IN_SOURCE OFF)

if("${CMAKE_BINARY_DIR}" MATCHES "${CMAKE_CURRENT_SOURCE_DIR}" AND NOT ${IOILIB_IGNORE_IN_SOURCE})
  message(FATAL_ERROR "In-source builds are not allowed.")
endif()

message("SYSTEM NAME: "${CMAKE_SYSTEM_NAME})
message("BUILD TYPE: "${CMAKE_BUILD_TYPE})

project(ioilib)

# Options for shared/static library.
# Default to shared, but don't even allow that on web because it's not a thing.
if(NOT EMSCRIPTEN)
  option(IOILIB_SHARED "Build as a shared library" ON)
  option(IOILIB_STATIC "Build as a static library" OFF)
else()
  option(IOILIB_STATIC "Build as a static library" ON)
endif()
if(IOILIB_STATIC)
  if(CMAKE_SYSTEM_NAME STREQUAL "Linux")
    message(WARNING "Gamepads disabled when linking ioilib statically on Linux")
    option(IOILIB_NO_GAMEPAD "Disable gamepad support" ON)
    option(IOILIB_NO_DRM "Disable kmsdrm support" ON)
  else()
    option(IOILIB_NO_GAMEPAD "Disable gamepad support" OFF)
    option(IOILIB_NO_DRM "Disable kmsdrm support" OFF)
  endif()
else()
  option(IOILIB_NO_GAMEPAD "Disable gamepad support" OFF)
endif()


option(BUILD_IOILIB_TEST_PROGRAM "Build the ioilib test program" OFF)

if(CMAKE_SYSTEM_NAME STREQUAL "Linux")
  option(IOILIB_KWINPP "Allow usage of KWin scripting to move the window" ON)
endif()

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_DISABLE_SOURCE_CHANGES ON)
if(IOILIB_IGNORE_IN_SOURCE)
  set(CMAKE_DISABLE_IN_SOURCE_BUILD ON)
endif()
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}")

if(NOT MSVC)
  set(CIRCUMSIZING_FLAGS "-fvisibility=hidden -fvisibility-inlines-hidden -ffunction-sections -fdata-sections")
  set(CMAKE_C_FLAGS_RELEASE "${CMAKE_C_FLAGS_RELEASE} ${CIRCUMSIZING_FLAGS}")
  set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} ${CIRCUMSIZING_FLAGS}")
  set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -Wl,--gc-sections")
endif()

# because we are so lazy that it starts to take effort: get a glob of every file in the src directory, and then filter out the platform directory and add it back later based on the platform.
FILE(GLOB_RECURSE _SOURCES src/*.cpp src/*.c)
list(FILTER _SOURCES EXCLUDE REGEX "src\/platform\/(.*).(cpp|c)$")
list(FILTER _SOURCES EXCLUDE REGEX "src\/audio\/(.*).(cpp|c)$")
list(FILTER _SOURCES EXCLUDE REGEX "target/(.*)$")

if(WIN32)
  FILE(GLOB_RECURSE SOURCES ${_SOURCES} src/platform/shared/*.cpp src/platform/shared/*.c src/platform/win32/*.cpp src/platform/win32/*.c src/audio/miniaudio/*.cpp src/audio/miniaudio/*.c)
endif()
if(${CMAKE_SYSTEM_NAME} STREQUAL "Linux")
  FILE(GLOB_RECURSE SOURCES ${_SOURCES} src/platform/shared/*.cpp src/platform/shared/*.c src/platform/linux/*.cpp src/platform/linux/*.c src/audio/miniaudio/*.cpp src/audio/miniaudio/*.c)
endif()
if(${CMAKE_SYSTEM_NAME} STREQUAL "Darwin")
  FILE(GLOB_RECURSE SOURCES ${_SOURCES}
        src/platform/shared/*.cpp   src/platform/shared/*.c
        src/platform/apple/*.cpp    src/platform/apple/*.c
        src/platform/apple/*.mm     src/platform/apple/*.m
        src/audio/miniaudio/*.cpp src/audio/miniaudio/*.c
    )
endif()
if(EMSCRIPTEN)
  list(FILTER _SOURCES EXCLUDE REGEX "src\/audio\/miniaudio\/(.*).(cpp|c)$")
  list(FILTER _SOURCES EXCLUDE REGEX "src\/renderer\/vulkan\/(.*).(cpp|c)$")
  FILE(GLOB_RECURSE SOURCES ${_SOURCES}
        src/platform/shared/*.cpp   src/platform/shared/*.c
        src/platform/web/*.cpp    src/platform/web/*.c
        src/audio/web/*.cpp src/audio/web/*.c
    )
  set(Rust_CARGO_TARGET wasm32-unknown-emscripten)
  set(CMAKE_C_FLAGS_RELEASE "${CMAKE_C_FLAGS_RELEASE} -Oz")
  set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} -Oz")
endif()

set(Rust_TOOLCHAIN nightly)
include(FetchContent)
FetchContent_Declare(
    Corrosion
    GIT_REPOSITORY https://github.com/corrosion-rs/corrosion.git
    GIT_TAG v0.6.0
)
FetchContent_MakeAvailable(Corrosion)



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
# note that we don't need this on web platforms.
if(NOT EMSCRIPTEN)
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
endif()

if(IOILIB_STATIC)
  add_library(${PROJECT_NAME} ${SOURCES})
elseif(IOILIB_SHARED)
  add_library(${PROJECT_NAME} SHARED ${SOURCES})
else()
  message(FATAL_ERROR "Both IOILIB_STATIC and IOILIB_SHARED somehow disabled, don't know what to output")
endif()

target_link_libraries(${PROJECT_NAME} PRIVATE ioilib_rust ${GLSLANG_LINK_ARGS})

if(${CMAKE_SYSTEM_NAME} STREQUAL "Linux")
  if(IOILIB_KWINPP)
    set(KWINPP_SHARED OFF)
    set(KWINPP_EXAMPLES OFF)
    add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/submodules/kwinpp)
    target_link_libraries(${PROJECT_NAME} PUBLIC kwinpp)
    target_include_directories(${PROJECT_NAME} PUBLIC
      ${CMAKE_CURRENT_SOURCE_DIR}/submodules/kwinpp/include)
    target_compile_definitions(${PROJECT_NAME} PUBLIC IOILIB_KWINPP=1)
  endif()
endif()

# so corrosion is supposed to let us selectively add features after a
# crate is imported? it just doesn't work for me.
# idk it's 12am i cba i'm just gonna manually account for the 1-2
# feature flags we actually have and if we ever add more i'll fix this
if(CMAKE_SYSTEM_NAME STREQUAL "Linux")
  if(IOILIB_NO_GAMEPAD AND IOILIB_NO_DRM)
    corrosion_import_crate(
    MANIFEST_PATH ${CMAKE_CURRENT_SOURCE_DIR}/src/Cargo.toml
    NO_DEFAULT_FEATURES
  )
  elseif(IOILIB_NO_GAMEPAD AND NOT IOILIB_NO_DRM)
    corrosion_import_crate(
    MANIFEST_PATH ${CMAKE_CURRENT_SOURCE_DIR}/src/Cargo.toml
    NO_DEFAULT_FEATURES
    FEATURES drm
  )
  elseif(IOILIB_NO_DRM AND NOT IOILIB_NO_GAMEPAD)
    corrosion_import_crate(
    MANIFEST_PATH ${CMAKE_CURRENT_SOURCE_DIR}/src/Cargo.toml
    NO_DEFAULT_FEATURES
    FEATURES gamepad
  )
  else()
    corrosion_import_crate(
    MANIFEST_PATH ${CMAKE_CURRENT_SOURCE_DIR}/src/Cargo.toml
    NO_DEFAULT_FEATURES
    FEATURES gamepad drm
  )
  endif()
else()
  if(IOILIB_NO_GAMEPAD)
    corrosion_import_crate(
      MANIFEST_PATH ${CMAKE_CURRENT_SOURCE_DIR}/src/Cargo.toml
      NO_DEFAULT_FEATURES
    )
  else()
    corrosion_import_crate(
      MANIFEST_PATH ${CMAKE_CURRENT_SOURCE_DIR}/src/Cargo.toml
    )
  endif()
endif()

if(IOILIB_NO_DRM)
  target_compile_definitions(${PROJECT_NAME} PUBLIC IOILIB_NO_DRM=1)
else()
  list(APPEND CORR_FEATURES "drm ")
endif()

corrosion_set_features(${PROJECT_NAME} NO_DEFAULT_FEATURES FEATURES ${CORR_FEATURES})

target_link_directories(${PROJECT_NAME} PUBLIC ${CMAKE_BINARY_DIR})

if(EMSCRIPTEN)
  target_compile_definitions(${PROJECT_NAME} PUBLIC IOILIB_WEB)
endif()

if (NOT ${CMAKE_BUILD_TYPE} STREQUAL "Release")
  target_compile_definitions(${PROJECT_NAME} PUBLIC IOILIB_DEBUG=1)
endif()

if(WIN32)
  set(CMAKE_EXE_LINKER_FLAGS_INIT "-fuse-ld=lld")
  set(CMAKE_MODULE_LINKER_FLAGS_INIT "-fuse-ld=lld")
  set(CMAKE_SHARED_LINKER_FLAGS_INIT "-fuse-ld=lld")
endif()

target_include_directories(${PROJECT_NAME} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src/renderer/vulkan/include/)
if(MSVC)
  target_compile_options(${PROJECT_NAME} PRIVATE /wd4244 /wd4267 /std:c++20)
  target_link_libraries(${PROJECT_NAME} PRIVATE ws2_32 dwmapi)
elseif(MINGW)
  link_directories(/usr/x86_64-w64-mingw32/sys-root/mingw/bin/)
  include_directories(/usr/x86_64-w64-mingw32/sys-root/mingw/include/)
  target_compile_options(${PROJECT_NAME} PRIVATE -fno-exceptions)
  target_link_libraries(${PROJECT_NAME} PRIVATE ws2_32 dwmapi)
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
elseif(EMSCRIPTEN)
  # We can't use these at all on Emscripten
  target_compile_options(${PROJECT_NAME} PRIVATE -fno-exceptions -fno-rtti)
  target_link_options(${PROJECT_NAME} PRIVATE -Wl,--max-memory=134217728 -Wl,-z,stack-size=1048576)
  target_link_options(${PROJECT_NAME} PUBLIC -sERROR_ON_UNDEFINED_SYMBOLS=0)
  target_link_options(${PROJECT_NAME} PUBLIC -sASSERTIONS=2)
  target_link_options(${PROJECT_NAME} PUBLIC -sSAFE_HEAP=1)
  target_link_options(${PROJECT_NAME} PUBLIC -sFULL_ES3=1)
  target_link_options(${PROJECT_NAME} PUBLIC -sMIN_WEBGL_VERSION=2)
  target_link_options(${PROJECT_NAME} PUBLIC -sMAX_WEBGL_VERSION=2)
  target_link_options(${PROJECT_NAME} PUBLIC -sGL_ENABLE_GET_PROC_ADDRESS)
  set_target_properties(${PROJECT_NAME} PROPERTIES LINK_FLAGS "--no-entry --allow-undefined --export-all --import-memory")

else()
  # use pkg-config to get the include directories for gtk/qt (though we do not link to them, we dlopen them).
  find_package(PkgConfig REQUIRED)

  pkg_check_modules(GTK REQUIRED IMPORTED_TARGET gtk+-3.0)
  target_include_directories(${PROJECT_NAME} PRIVATE ${GTK_INCLUDE_DIRS})

  target_compile_options(${PROJECT_NAME} PRIVATE -fno-exceptions -Wno-nullability-completeness)
  include_directories(${Vulkan_INCLUDE_DIRS})
  target_link_libraries(${PROJECT_NAME} PRIVATE )


  if(${CMAKE_SYSTEM_NAME} STREQUAL "Linux")
    if (CMAKE_BUILD_TYPE STREQUAL "Release")
      add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
          COMMAND ${CMAKE_STRIP} -x $<TARGET_FILE:${PROJECT_NAME}>
          COMMENT "Stripping unexported symbols"
          VERBATIM
      )
    else()
      find_package(X11)
      if(${X11_xcb_FOUND})
        target_link_libraries(${PROJECT_NAME} PRIVATE xcb xcb-icccm xcb-keysyms xcb-cursor xkbcommon-x11)
        target_compile_definitions(${PROJECT_NAME} PUBLIC HAS_XCB)
      else()
        message(WARNING "X11 not found! Debug build will not have it.")
      endif()
      find_package(Libinput REQUIRED)
      target_link_libraries(${PROJECT_NAME} PRIVATE Libinput::Libinput)
      target_link_libraries(${PROJECT_NAME} PRIVATE wayland-client wayland-server)
    endif()
  endif()
endif()

if(BUILD_IOILIB_TEST_PROGRAM)
  add_subdirectory(ioilib_test_program)
endif()

include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)
