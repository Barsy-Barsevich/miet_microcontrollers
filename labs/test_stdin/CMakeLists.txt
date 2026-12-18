# Barsotion KOy 2018-2026

project(test_stdin)

find_package(Python 3.8 COMPONENTS Interpreter REQUIRED )
execute_process(COMMAND ${Python_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/../../scripts/yaml_parser.py ${CMAKE_CURRENT_SOURCE_DIR}/lab_config.yaml OUTPUT_VARIABLE CONFIG_JSON)
message(DEBUG ${CONFIG_JSON})
string(JSON PINMAP_JSON GET ${CONFIG_JSON} pinmap)
string(JSON SETTINGS_JSON GET ${CONFIG_JSON} settings)

string(JSON BUTTON_PORT GET ${PINMAP_JSON} button_port)
string(JSON BUTTON_PIN GET ${PINMAP_JSON} button_pin)
add_compile_definitions(BUTTON_PORT=${BUTTON_PORT})
add_compile_definitions(BUTTON_PIN=${BUTTON_PIN})
add_compile_definitions(BUTTON_GPIO_CLK_EN=__HAL_RCC_${BUTTON_PORT}_CLK_ENABLE)
add_compile_definitions(BUTTON_GPIO_CLK_DIS=__HAL_RCC_${BUTTON_PORT}_CLK_DISABLE)
string(JSON BUTTON_STATE_PRESSED GET ${SETTINGS_JSON} button_state_pressed)
add_compile_definitions(BUTTON_STATE_PRESSED=${BUTTON_STATE_PRESSED})
if (BUTTON_STATE_PRESSED STREQUAL "GPIO_PIN_SET")
    add_compile_definitions(BUTTON_STATE_RELEASED=GPIO_PIN_RESET)
    add_compile_definitions(BUTTON_PULL=GPIO_PULLDOWN)
    add_compile_definitions(TIM_IC_POLARITY=TIM_INPUTCHANNELPOLARITY_RISING)
elseif (BUTTON_STATE_PRESSED STREQUAL "GPIO_PIN_RESET")
    add_compile_definitions(BUTTON_STATE_RELEASED=GPIO_PIN_SET)
    add_compile_definitions(BUTTON_PULL=GPIO_PULLUP)
    add_compile_definitions(TIM_IC_POLARITY=TIM_INPUTCHANNELPOLARITY_FALLING)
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
        common_stdio_uart
)

# Extra linker flags to enable libc_nano printf float output
target_link_options(${PROJECT_NAME} PUBLIC
    -Wl,-u,vfprintf;
    -Wl,-u,_printf_float;
    -Wl,-u,_scanf_float;
)
