add_library(ssd1306 "")

target_sources(ssd1306 
    PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}/ssd1306.c
    PUBLIC 
        ${CMAKE_CURRENT_LIST_DIR}/ssd1306.h
) 

target_include_directories(ssd1306 
    PUBLIC 
        ${CMAKE_CURRENT_LIST_DIR}
)

target_link_libraries(ssd1306 pico_stdlib hardware_gpio hardware_i2c)