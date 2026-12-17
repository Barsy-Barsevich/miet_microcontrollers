# Barsotion KOy 2018-2026

project(lab7)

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
string(JSON BRIGHT_CHANGE_PERIODE_S GET ${SETTINGS_JSON} bright_change_periode_s)
string(JSON TIMER_PERIODE_US GET ${SETTINGS_JSON} timer_periode_us)
string(JSON OCR_BOTTOM_BORDER_US GET ${SETTINGS_JSON} ocr_bottom_border_value_us)
string(JSON OCR_TOP_BORDER_US GET ${SETTINGS_JSON} ocr_top_border_value_us)
add_compile_definitions(BRIGHT_CHANGE_PERIODE_S=${BRIGHT_CHANGE_PERIODE_S})
add_compile_definitions(TIMER_PERIODE_US=${TIMER_PERIODE_US})
add_compile_definitions(OCR_BOTTOM_BORDER_US=${OCR_BOTTOM_BORDER_US})
add_compile_definitions(OCR_TOP_BORDER_US=${OCR_TOP_BORDER_US})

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
)
