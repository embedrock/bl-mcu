add_library(segger_rtt STATIC
    ${CMAKE_SOURCE_DIR}/modules/RTT/RTT/SEGGER_RTT.c
    ${CMAKE_SOURCE_DIR}/modules/RTT/RTT/SEGGER_RTT_printf.c
)

target_compile_definitions(segger_rtt PUBLIC
    USE_SEGGER_RTT
    SEGGER_RTT_BUFFER_SECTION=".rtt"
)

target_include_directories(segger_rtt PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}                    
    ${CMAKE_SOURCE_DIR}/modules/RTT/RTT           
)
