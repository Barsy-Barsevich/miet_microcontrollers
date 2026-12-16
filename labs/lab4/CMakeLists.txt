# Barsotion KOy 2018-2026

project(lab4)

find_package(Python 3.8 COMPONENTS Interpreter REQUIRED )
execute_process(COMMAND ${Python_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/../../scripts/yaml_parser.py ${CMAKE_CURRENT_SOURCE_DIR}/lab_config.yaml OUTPUT_VARIABLE CONFIG_JSON)
message(DEBUG ${CONFIG_JSON})
string(JSON PINMAP_JSON GET ${CONFIG_JSON} pinmap)
string(JSON SETTINGS_JSON GET ${CONFIG_JSON} settings)

string(JSON LED_PORT GET ${PINMAP_JSON} led_port)
string(JSON LED_PIN GET ${PINMAP_JSON} led_pin)
add_compile_definitions(LED_PORT=${LED_PORT})
add_compile_definitions(LED_PIN=${LED_PIN})
add_compile_definitions(LED_GPIO_CLK_EN=__HAL_RCC_${LED_PORT}_CLK_ENABLE)
add_compile_definitions(LED_GPIO_CLK_DIS=__HAL_RCC_${LED_PORT}_CLK_DISABLE)
string(JSON APB1_FREQ_MHZ GET ${SETTINGS_JSON} apb1_freq_mhz)
add_compile_definitions(APB1_FREQ_MHZ=${APB1_FREQ_MHZ})

add_subdirectory(timer-micros)

set(SOURCES
    src/interrupt_handler.c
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
        timer-micros
)
