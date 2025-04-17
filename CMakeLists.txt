project(ioilib)

set(CMAKE_C_COMPILER "/usr/bin/clang")
set(CMAKE_CXX_COMPILER "/usr/bin/clang++")
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

FILE(GLOB_RECURSE SOURCES src/*.cpp src/*.hpp src/*.c src/*.h)

include(FetchContent)
FetchContent_Declare(
    VkBootstrap
    GIT_REPOSITORY https://github.com/charles-lunarg/vk-bootstrap.git
    GIT_TAG v1.4.311
)

FetchContent_MakeAvailable(VkBootstrap)

FetchContent_GetProperties(VkBootstrap SOURCE_DIR VkBootstrap_SOURCE_DIR)

add_library(${PROJECT_NAME} ${SOURCES})

target_link_directories(${PROJECT_NAME} PRIVATE ${VkBootstrap_SOURCE_DIR}/build)
target_link_libraries(${PROJECT_NAME} wayland-client vk-bootstrap vulkan)

target_include_directories(${PROJECT_NAME} PUBLIC include)

function(shader_compile shader_folder)
    set(glsl_folder ${CMAKE_CURRENT_SOURCE_DIR}/${shader_folder})
    FILE(GLOB_RECURSE glsl_sources ${glsl_folder}/*.comp)
    foreach(scm_source ${glsl_sources})
        get_filename_component(comp ${scm_source} NAME_WE)
        set(spv "${comp}.spv")
        set(comp "${comp}.comp")
        message(STATUS ${comp})
        execute_process(COMMAND glslc ${glsl_folder}/${comp} -o ${glsl_folder}/${spv})
        add_custom_command(
                OUTPUT ${spv}
                COMMAND glslc ${glsl_folder}/${comp} ${glsl_folder}/${spv}
                DEPENDS ${scm_source}
                VERBATIM
        )
        list(APPEND scm_c_files ${file_c})
    endforeach()    
endfunction(shader_compile)
