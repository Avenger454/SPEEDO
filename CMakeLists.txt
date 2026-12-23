cmake_minimum_required(VERSION 3.5)

include($ENV{IDF_PATH}/tools/cmake/project.cmake)

set(EXTRA_COMPONENT_DIRS
    ./components/bsp_extra
    )

option(SPEEDO_TELEMETRY_PREVIEW "Local telemetry freshness preview (no CAN)" OFF)
add_compile_options(-Wno-format)
project(SPEEDO)
