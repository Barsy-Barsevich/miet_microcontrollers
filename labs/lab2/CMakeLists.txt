# Barsotion KOy 2018-2026

project(test_blink)

set(SOURCES
    #src/interrupt_handler.c
    src/main.c
)

add_library(${PROJECT_NAME} STATIC ${SOURCES})

target_include_directories(${PROJECT_NAME} PUBLIC inc)

target_link_libraries(${PROJECT_NAME}
    PUBLIC
        CMSIS_Core
        STM32H7xx
        STM32H7xx_HAL_Driver
        common_system_init
        common_interrupt_handler
)
