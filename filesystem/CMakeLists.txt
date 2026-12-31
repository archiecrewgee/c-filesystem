target_include_directories(
    ${EXECUTABLE_NAME} PRIVATE
        ${CMAKE_CURRENT_BINARY_DIR}
)

target_sources(
    ${EXECUTABLE_NAME} PRIVATE
        vector.c
        filesystem.c
)

target_link_libraries(${EXECUTABLE_NAME} PRIVATE m)