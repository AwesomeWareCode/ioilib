project(ioilib)

set(CMAKE_C_STANDARD 23)
set(CMAKE_CXX_STANDARD 20)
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

add_library(${PROJECT_NAME} ${SOURCES})

target_link_libraries(${PROJECT_NAME} vulkan internal_rust_print image_rs glslang glslang-default-resource-limits SPIRV)

message("SYSTEM NAME: "${CMAKE_SYSTEM_NAME})

if(${CMAKE_SYSTEM_NAME} STREQUAL "Windows")
else()
target_link_libraries(${PROJECT_NAME} xcb xcb-icccm)
endif()


if (CMAKE_BUILD_TYPE STREQUAL "Debug")
target_compile_definitions(${PROJECT_NAME} PUBLIC IOILIB_DEBUG=1)
endif()

function(shader_compile shader_folder)
    set(shader_folder ${CMAKE_CURRENT_SOURCE_DIR}/${shader_folder})
    FILE(GLOB_RECURSE compute_sources ${shader_folder}/*.comp)
    FILE(GLOB_RECURSE fragment_sources ${shader_folder}/*.frag)
    FILE(GLOB_RECURSE vertex_sources ${shader_folder}/*.vert)

    # COMPUTE
    foreach(compute_source ${compute_sources})
        get_filename_component(comp ${compute_source} NAME_WE)
        set(spv "${comp}.comp.spv")
        set(comp "${comp}.comp")
        message(STATUS "Compiling compute shader: "${shader_folder}/${comp}" -> "${shader_folder}/${spv})
        execute_process(COMMAND glslc ${shader_folder}/${comp} -o ${shader_folder}/${spv})
      
    endforeach()    
    # FRAGMENT
    foreach(fragment_source ${fragment_sources})
        get_filename_component(frag ${fragment_source} NAME_WE)
        set(spv "${frag}.frag.spv")
        set(frag "${frag}.frag")
        message(STATUS "Compiling fragment shader: "${shader_folder}/${frag}" -> "${shader_folder}/${spv})
        execute_process(COMMAND glslc ${shader_folder}/${frag} -o ${shader_folder}/${spv})

    endforeach()    
    # VERTEX
    foreach(vertex_source ${vertex_sources})
        get_filename_component(vert ${vertex_source} NAME_WE)
        set(spv "${vert}.vert.spv")
        set(vert "${vert}.vert")
        message(STATUS "Compiling vertex shader: "${shader_folder}/${vert}" -> "${shader_folder}/${spv})
        execute_process(COMMAND glslc ${shader_folder}/${vert} -o ${shader_folder}/${spv})

    endforeach()    
endfunction(shader_compile)
