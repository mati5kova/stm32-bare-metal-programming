cmake_minimum_required(VERSION 3.22)

# Project
project(stm32h750b-dk_bare_metal LANGUAGES C ASM)

# Helpful for clangd / IDE indexing
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Default build type only for single-config generators (Ninja/Unix Makefiles)
if(NOT CMAKE_CONFIGURATION_TYPES AND NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
endif()

message(STATUS "Build type: ${CMAKE_BUILD_TYPE}")

# Your ELF target
add_executable(${PROJECT_NAME})

# Target-level language standard
set_target_properties(${PROJECT_NAME} PROPERTIES
    C_STANDARD 11
    C_STANDARD_REQUIRED YES
    C_EXTENSIONS YES
)

# CubeMX generated CMake target(s)
add_subdirectory(cmake/stm32cubemx)

# --- Your sources (keep one authoritative list) -----------------------------
set(APP_SOURCES
    Core/Src/main.c
    # All user created source files
)

set(HAL_EXTRA_SOURCES
    # All HAL drivers added into project folder after initial CubeMX init
)

set(BSP_SOURCES
    # All BSP source files added into project folder after initial CubeMX init
)

set(UTILITIES_SOURCES 
    # Utilities source files
)

set(PLATFORM_SOURCES 
    # Platform source files
    platform/Src/bm_gpio.c
    platform/Src/bm_usart.c
    platform/Src/bm_redirect.c
)

target_sources(${PROJECT_NAME} PRIVATE
    ${APP_SOURCES}
    ${HAL_EXTRA_SOURCES}
    ${BSP_SOURCES}
    ${UTILITIES_SOURCES}
    ${PLATFORM_SOURCES}
    # Aditional sources
)

# --- Includes ---------------------------------------------------------------
target_include_directories(${PROJECT_NAME} PRIVATE
    Core/Inc
    Drivers/BSP/STM32H750B-DK
    platform/common
    platform/Inc
    # All include files added into project folder after initial CubeMX init
)

# --- Definitions / warnings -------------------------------------------------
target_compile_definitions(${PROJECT_NAME} PRIVATE
    # e.g. USE_HAL_DRIVER STM32H750xx (often already set by Cube target)
)

# Optional but recommended: common warnings
target_compile_options(${PROJECT_NAME} PRIVATE
    -Wall -Wextra -Wshadow -Wdouble-promotion
    $<$<COMPILE_LANGUAGE:C>:-Wstrict-prototypes>
)

# printf float support
target_link_options(${PROJECT_NAME} PRIVATE
    -Wl,-u,_printf_float
)

# CubeMX target link (keeps startup, linker script, core flags, etc.)
target_link_libraries(${PROJECT_NAME} stm32cubemx)


# If you ever add C++ later, this hack is generally not needed if toolchain is clean.
# Remove wrong libob.a library dependency when using cpp files
list(REMOVE_ITEM CMAKE_C_IMPLICIT_LINK_LIBRARIES ob)

# --- Flash target (configurable tool path) -----------------------------
# Set to location of STM32_Programmer_CLI on your computer
set(STM32_PROGRAMMER_CLI
    "/Applications/STMicroelectronics/STM32Cube/STM32CubeProgrammer/STM32CubeProgrammer.app/Contents/Resources/bin/STM32_Programmer_CLI"
    CACHE FILEPATH "Path to STM32_Programmer_CLI"
)

# Add custom target 'flash', it runs STM32_PROGRAMMER_CLI to load .elf file to stm32 via SWD
add_custom_target(flash
    COMMAND "${STM32_PROGRAMMER_CLI}"
        -c port=SWD mode=UR reset=HWrst
        -w $<TARGET_FILE:${PROJECT_NAME}>
        -rst
    DEPENDS ${PROJECT_NAME}
    USES_TERMINAL
    VERBATIM
)
