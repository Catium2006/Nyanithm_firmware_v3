# Generated Cmake Pico project file

cmake_minimum_required(VERSION 3.13)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Initialise pico_sdk from installed location
# (note this can come from environment, CMake cache etc)

# == DO NOT EDIT THE FOLLOWING LINES for the Raspberry Pi Pico VS Code Extension to work ==
if(WIN32)
    set(USERHOME $ENV{USERPROFILE})
else()
    set(USERHOME $ENV{HOME})
endif()
set(sdkVersion 2.2.0)
set(toolchainVersion 14_2_Rel1)
set(picotoolVersion 2.2.0)
set(picoVscode ${USERHOME}/.pico-sdk/cmake/pico-vscode.cmake)
if (EXISTS ${picoVscode})
    include(${picoVscode})
endif()
# ====================================================================================
set(PICO_BOARD pico CACHE STRING "Board type")

# Pull in Raspberry Pi Pico SDK (must be before project)
include(pico_sdk_import.cmake)

set(PROJECT_NAME Nyanithm_v3)

project(${PROJECT_NAME} C CXX ASM)

# Initialise the Raspberry Pi Pico SDK
pico_sdk_init()

# Add executable. Default name is the project name, version 0.1
add_executable(${PROJECT_NAME} 
        ${CMAKE_CURRENT_LIST_DIR}/src/Nyanithm.cpp
        ${CMAKE_CURRENT_LIST_DIR}/src/pca954x.cpp
        ${CMAKE_CURRENT_LIST_DIR}/src/usb_device.cpp
        ${CMAKE_CURRENT_LIST_DIR}/src/usb_descriptors.c
        ${CMAKE_CURRENT_LIST_DIR}/src/i2c_port.cpp
        ${CMAKE_CURRENT_LIST_DIR}/src/vl53l0x.cpp
        ${CMAKE_CURRENT_LIST_DIR}/src/controller_config.cpp
        ${CMAKE_CURRENT_LIST_DIR}/src/hw_devices.cpp
        ${CMAKE_CURRENT_LIST_DIR}/src/serial_io.cpp
        ${CMAKE_CURRENT_LIST_DIR}/src/boot_mode.cpp
        ${CMAKE_CURRENT_LIST_DIR}/src/rainbow.cpp
        ${CMAKE_CURRENT_LIST_DIR}/src/other_modes.cpp
        ${CMAKE_CURRENT_LIST_DIR}/src/lamp_array.cpp
        ${CMAKE_CURRENT_LIST_DIR}/src/psoc.cpp
        ${CMAKE_CURRENT_LIST_DIR}/src/ws2812.cpp
        )

pico_set_program_name(${PROJECT_NAME} "${PROJECT_NAME}")

pico_set_program_version(${PROJECT_NAME} "3.0")

# generate pio header file
pico_generate_pio_header(${PROJECT_NAME} "${CMAKE_CURRENT_LIST_DIR}/src/ws2812.pio")


# Modify the below lines to enable/disable output over UART/USB
pico_enable_stdio_uart(${PROJECT_NAME} 0)
pico_enable_stdio_usb(${PROJECT_NAME} 0)
# Add the standard library to the build
target_link_libraries(${PROJECT_NAME}
        pico_stdlib
        tinyusb_device
        tinyusb_board
        hardware_pio
        )


# Add the standard include files to the build
target_include_directories(${PROJECT_NAME} PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}
        ${CMAKE_CURRENT_LIST_DIR}/src/
        ${CMAKE_CURRENT_LIST_DIR}/include/
        ${CMAKE_CURRENT_LIST_DIR}/include/usb/
        ${CMAKE_CURRENT_LIST_DIR}/include/device/
        ${CMAKE_CURRENT_LIST_DIR}/include/config/
        ${CMAKE_CURRENT_LIST_DIR}/include/share/
        ${CMAKE_CURRENT_LIST_DIR}/include/software/
        ${CMAKE_CURRENT_LIST_DIR}/include/pio/
        )

# Add any user requested libraries
target_link_libraries(${PROJECT_NAME} 
        hardware_i2c
        hardware_spi
        pico_multicore
        pico_flash
        )

pico_add_extra_outputs(${PROJECT_NAME})


add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD

        COMMAND ${CMAKE_COMMAND} -E make_directory ${CMAKE_SOURCE_DIR}/distribute/
 
        COMMAND ${CMAKE_COMMAND} -E copy $<TARGET_FILE_DIR:${PROJECT_NAME}>/${PROJECT_NAME}.uf2 ${CMAKE_SOURCE_DIR}/distribute/

        COMMAND ${CMAKE_COMMAND} -E echo "generated files has been copied to ${CMAKE_SOURCE_DIR}/distribute/"

        VERBATIM
)
