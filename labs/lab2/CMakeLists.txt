# Barsotion KOy 2018-2026

project(lab2)

find_package(Python 3.8 COMPONENTS Interpreter REQUIRED )
execute_process(COMMAND ${Python_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/../../scripts/yaml_parser.py ${CMAKE_CURRENT_SOURCE_DIR}/lab_config.yaml OUTPUT_VARIABLE CONFIG_JSON)
message(DEBUG ${CONFIG_JSON})
string(JSON PINMAP_JSON GET ${CONFIG_JSON} pinmap)
string(JSON SETTINGS_JSON GET ${CONFIG_JSON} settings)

string(JSON LED_PORT GET ${PINMAP_JSON} led_port)
string(JSON LED_PIN GET ${PINMAP_JSON} led_pin)
string(JSON BUTTON_PORT GET ${PINMAP_JSON} button_port)
string(JSON BUTTON_PIN GET ${PINMAP_JSON} button_pin)
add_compile_definitions(LED_PORT=${LED_PORT})
add_compile_definitions(LED_PIN=${LED_PIN})
add_compile_definitions(BUTTON_PORT=${BUTTON_PORT})
add_compile_definitions(BUTTON_PIN=${BUTTON_PIN})
add_compile_definitions(LED_GPIO_CLK_EN=__HAL_RCC_${LED_PORT}_CLK_ENABLE)
add_compile_definitions(LED_GPIO_CLK_DIS=__HAL_RCC_${LED_PORT}_CLK_DISABLE)
add_compile_definitions(BUTTON_GPIO_CLK_EN=__HAL_RCC_${BUTTON_PORT}_CLK_ENABLE)
add_compile_definitions(BUTTON_GPIO_CLK_DIS=__HAL_RCC_${BUTTON_PORT}_CLK_DISABLE)
string(JSON BUTTON_STATE_PRESSED GET ${SETTINGS_JSON} button_state_pressed)
string(JSON BUTTON_BOUNCE_PROTECT_TIME_MS GET ${SETTINGS_JSON} button_bounce_protect_time_ms)
add_compile_definitions(BUTTON_STATE_PRESSED=${BUTTON_STATE_PRESSED})
if (BUTTON_STATE_PRESSED STREQUAL "GPIO_PIN_SET")
    add_compile_definitions(BUTTON_STATE_RELEASED=GPIO_PIN_RESET)
elseif (BUTTON_STATE_PRESSED STREQUAL "GPIO_PIN_RESET")
    add_compile_definitions(BUTTON_STATE_RELEASED=GPIO_PIN_SET)
else()
    message(FATAL_ERROR "Incorrect 'button_state_pressed' value: ${BUTTON_STATE_PRESSED}")
endif()
add_compile_definitions(BUTTON_BOUNCE_PROTECT_TIME_MS=${BUTTON_BOUNCE_PROTECT_TIME_MS})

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
