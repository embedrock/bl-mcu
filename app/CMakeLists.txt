add_library(app_obj OBJECT 
    core/src/app.c 
    core/src/version_check.c
)

target_include_directories(app_obj PUBLIC 
    ${CMAKE_CURRENT_SOURCE_DIR}/core/include
)

target_link_libraries(app_obj PRIVATE 
    mcuboot_support
    app_version
)
