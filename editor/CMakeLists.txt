project(azer_editor VERSION 0.1.0)

cmake_minimum_required(VERSION 3.14)

set(AZER_ENABLE_DOCKING ON CACHE BOOL "" FORCE)

# Azer Engine 路径（可以通过命令行参数覆盖）
if(NOT DEFINED AZER_ENGINE_PATH)
    set(AZER_ENGINE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/../../Azer-Core" CACHE PATH "Path to Azer Engine")
endif()

add_executable(azer_editor
        src/main.cpp
        src/editor_layer.cpp
        src/editor_layer.h
        src/commands/Command.h
        src/commands/CommandHistory.cpp
        src/commands/CommandHistory.h
        src/commands/PropertyCommand.h
        src/commands/CreateObjectCommand.h
        src/commands/DeleteObjectCommand.h
        src/commands/TextureCommand.h
        src/gizmo/MoveGizmo.cpp
        src/gizmo/MoveGizmo.h
        src/panels/scene_panel.cpp
        src/panels/scene_panel.h
        src/panels/console_panel.cpp
        src/panels/console_panel.h
        src/panels/scene_hierarchy_panel.cpp
        src/panels/scene_hierarchy_panel.h
        src/panels/inspector_panel.cpp
        src/panels/inspector_panel.h
        src/panels/asset_browser_panel.cpp
        src/panels/asset_browser_panel.h
)

target_link_libraries(azer_editor Azer vendor)

target_include_directories(azer_editor PRIVATE
        ./src
        ./src/commands
        ${AZER_ENGINE_PATH}/Azer/src
        ${AZER_ENGINE_PATH}/Azer/src/base
        ${AZER_ENGINE_PATH}/Azer/src/renderer
)
