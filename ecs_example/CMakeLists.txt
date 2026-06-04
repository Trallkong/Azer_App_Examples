cmake_minimum_required(VERSION 3.24)

project(ecs_example)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Azer Engine 路径（可以通过命令行参数覆盖）
if(NOT DEFINED AZER_ENGINE_PATH)
    set(AZER_ENGINE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/../../Azer-Core" CACHE PATH "Path to Azer Engine")
endif()

add_executable(ecs_example src/main.cpp)

target_link_libraries(ecs_example Azer vendor)

target_include_directories(ecs_example PRIVATE
        ./src
        ${AZER_ENGINE_PATH}/Azer/src
        ${AZER_ENGINE_PATH}/Azer/src/base
        ${AZER_ENGINE_PATH}/Azer/src/renderer
        ${AZER_ENGINE_PATH}/Azer/src/ecs
)

# 设置输出目录
set_target_properties(ecs_example PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)