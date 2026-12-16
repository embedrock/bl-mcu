cmake_minimum_required(VERSION 3.24)

list(APPEND CMAKE_MODULE_PATH "${CMAKE_SOURCE_DIR}/cmake")

file(READ "${CMAKE_SOURCE_DIR}/VERSION" FW_VERSION_RAW)
string(STRIP "${FW_VERSION_RAW}" FW_VERSION)

project(bl-mcu VERSION ${FW_VERSION} LANGUAGES C CXX ASM)

#add_compile_definitions(PRINTF_RTT) # not for QEMU

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON) 

if(NOT DEFINED TARGET)
    message(FATAL_ERROR "TARGET not specified: ${TARGET}")
endif()

set(MAIN_EXECUTABLE "bl-mcu")
add_executable(${MAIN_EXECUTABLE})

include(cmake/version.cmake)
generate_version_header()

add_subdirectory(targets)
add_subdirectory(modules)
add_subdirectory(port)
add_subdirectory(app)

target_link_libraries(${MAIN_EXECUTABLE} 
    app_obj
    mcuboot_support
    bsp_drivers
)

add_custom_command(TARGET ${MAIN_EXECUTABLE} POST_BUILD
    COMMAND arm-none-eabi-objcopy -O ihex $<TARGET_FILE:${MAIN_EXECUTABLE}> ${MAIN_EXECUTABLE}.hex
    COMMAND arm-none-eabi-objcopy -O binary $<TARGET_FILE:${MAIN_EXECUTABLE}> ${MAIN_EXECUTABLE}.bin
    BYPRODUCTS ${MAIN_EXECUTABLE}.hex ${MAIN_EXECUTABLE}.bin
    COMMENT "Generating ${MAIN_EXECUTABLE}.hex and ${MAIN_EXECUTABLE}.bin"
)

add_custom_command(TARGET ${MAIN_EXECUTABLE} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E make_directory ${CMAKE_BINARY_DIR}/graph
    COMMAND ${CMAKE_COMMAND} --graphviz=${CMAKE_BINARY_DIR}/graph/graph.dot ${CMAKE_BINARY_DIR}
    COMMAND sed -i "/subgraph clusterLegend/,/^}/d" ${CMAKE_BINARY_DIR}/graph/graph.dot
    COMMAND dot -Tsvg ${CMAKE_BINARY_DIR}/graph/graph.dot -o ${CMAKE_BINARY_DIR}/graph.svg
    COMMENT "Generating dependency: graph.svg"
    VERBATIM
)
