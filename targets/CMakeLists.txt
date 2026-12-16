add_subdirectory(
    ${CMAKE_CURRENT_SOURCE_DIR}/${TARGET}/cmake/stm32cubemx
)

if(${TARGET} STREQUAL "stm32f4" OR ${TARGET} STREQUAL "qemu")
    set(BSP_SOURCES
        ${TARGET}/Core/Src/Driver_Flash.c
        ${TARGET}/Core/Src/boot_hal.c
        ${TARGET}/Core/Src/common.c
        ${TARGET}/Core/Src/retarget.c
        ${TARGET}/Core/Src/wrapper.c
    )
else()
    message(FATAL_ERROR "select supported target")
endif()

add_library(bsp_drivers OBJECT 
    ${BSP_SOURCES}
)

target_link_libraries(bsp_drivers PRIVATE 
    mcuboot_support
    STM32_Drivers
    segger_rtt
)

target_include_directories(bsp_drivers PUBLIC 
    ${TARGET}/Core/Inc
)