# Specify minimum CMake version #
cmake_minimum_required(VERSION 3.21)

project("c-filesystem")

message("set build outputdir: ${OUTPUT_DIRECTORY}")
set(OUTPUT_DIR ${OUTPUT_DIRECTORY})
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${OUTPUT_DIRECTORY})
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${OUTPUT_DIRECTORY})
set(CMAKE_ARCHVE_OUTPUT_DIRECTORY ${OUTPUT_DIRECTORY})

project(CFilesystem LANGUAGES C)

add_executable(${EXECUTABLE_NAME})

# todo: only on debug
target_include_directories(${EXECUTABLE_NAME} PRIVATE timer)
add_subdirectory(filesystem)

target_sources(${EXECUTABLE_NAME} PRIVATE
    profile.c
)


