cmake_minimum_required(VERSION 3.5)

include($ENV{IDF_PATH}/tools/cmake/project.cmake)

set(EXTRA_COMPONENT_DIRS
    ./components/bsp_extra
    )

option(SPEEDO_TELEMETRY_PREVIEW "Local telemetry freshness preview (no CAN)" OFF)
option(SPEEDO_CAN_BENCH "Isolated dashboard CAN listen-only bench" OFF)
option(SPEEDO_CAN_CONTROL_BENCH "Enable isolated Dash Control page requests" OFF)
if(SPEEDO_CAN_CONTROL_BENCH AND NOT SPEEDO_CAN_BENCH)
    message(FATAL_ERROR "SPEEDO_CAN_CONTROL_BENCH requires SPEEDO_CAN_BENCH")
endif()
if(SPEEDO_TELEMETRY_PREVIEW AND SPEEDO_CAN_BENCH)
    message(FATAL_ERROR "Choose only one SPEEDO test source")
endif()
add_compile_options(-Wno-format)
project(SPEEDO)
