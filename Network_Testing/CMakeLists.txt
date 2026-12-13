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
set(sdkVersion 2.3.1)
set(toolchainVersion 15_2_Rel1)
set(picotoolVersion 2.3.1)
set(picoVscode ${USERHOME}/.pico-sdk/cmake/pico-vscode.cmake)
if (EXISTS ${picoVscode})
    include(${picoVscode})
endif()
# ====================================================================================
set(PICO_BOARD pico CACHE STRING "Board type")

# Pull in Raspberry Pi Pico SDK (must be before project)
include(pico_sdk_import.cmake)

project(Network_Testing C CXX ASM)

# Initialise the Raspberry Pi Pico SDK
pico_sdk_init()

# Add executable. Default name is the project name, version 0.1
set(WIZNET_ROOT ${CMAKE_CURRENT_LIST_DIR}/../third_party/WIZnet-PICO-C)
set(WIZNET_DIR ${WIZNET_ROOT}/libraries/ioLibrary_Driver)
set(PORT_DIR ${WIZNET_ROOT}/port)

add_executable(Network_Testing Network_Testing.c )
target_sources(Network_Testing PRIVATE
        ${WIZNET_DIR}/Ethernet/socket.c
        ${WIZNET_DIR}/Ethernet/wizchip_conf.c
        ${WIZNET_DIR}/Ethernet/W5500/w5500.c
        ${WIZNET_DIR}/Internet/httpServer/httpParser.c
        ${WIZNET_DIR}/Internet/httpServer/httpServer.c
        ${WIZNET_DIR}/Internet/httpServer/httpUtil.c
        ${PORT_DIR}/ioLibrary_Driver/src/wizchip_spi.c
)

target_compile_definitions(Network_Testing PRIVATE
        _WIZCHIP_=W5500
        DEVICE_BOARD_NAME=W5500_EVB_PICO
)

pico_set_program_name(Network_Testing "Network_Testing")
pico_set_program_version(Network_Testing "0.1")

# Generate PIO header
pico_generate_pio_header(Network_Testing ${CMAKE_CURRENT_LIST_DIR}/quadrature_encoder.pio)

# Modify the below lines to enable/disable output over UART/USB
pico_enable_stdio_uart(Network_Testing 0)
pico_enable_stdio_usb(Network_Testing 1)

# Add the standard library to the build
target_link_libraries(Network_Testing
        pico_stdlib
        hardware_spi
        hardware_pio
        hardware_dma
        hardware_clocks
        hardware_irq)

# Add the standard include files to the build
target_include_directories(Network_Testing PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}
        ${WIZNET_DIR}/Internet/httpServer
        ${WIZNET_DIR}/Ethernet
        ${WIZNET_DIR}/Ethernet/W5500
        ${PORT_DIR}
        ${PORT_DIR}/ioLibrary_Driver/inc
)

pico_add_extra_outputs(Network_Testing)

