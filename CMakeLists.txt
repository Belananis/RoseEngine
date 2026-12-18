# ============================================================================
# CMakeLists.txt — Главный CMake-скрипт сборки игрового движка
# ============================================================================
cmake_minimum_required(VERSION 3.16)
project(RoseEngine VERSION 1.0.0 LANGUAGES CXX)

# --- Глобальные настройки ---
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Определяем корень проекта
set(ROSE_ROOT ${CMAKE_CURRENT_SOURCE_DIR})
set(ROSE_BUILD ${CMAKE_BINARY_DIR})
set(ROSE_BIN ${ROSE_BUILD}/bin)

# --- Направления включений ---
include_directories(${ROSE_ROOT})
include_directories(${ROSE_ROOT}/third_party)

# --- Опции сборки ---
option(BUILD_EDITOR "Собрать редактор сцен" ON)
option(BUILD_TESTS  "Собрать юнит-тесты"    ON)
option(BUILD_DLL    "Собрать движок как DLL" ON)

# --- Переменные для платформы ---
if(WIN32)
    add_definitions(-DROSE_PLATFORM_WINDOWS)
    if(MSVC)
        add_definitions(-DROSE_MSVC)
        add_compile_options(/W4 /WX)
    else()
        add_definitions(-DROSE_GCC)
    endif()
elseif(UNIX AND NOT APPLE)
    add_definitions(-DROSE_PLATFORM_LINUX)
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# --- Внешние зависимости ---
find_package(OpenGL REQUIRED)
find_package(glfw3 REQUIRED)

# --- Подключаем подпроекты ---
add_subdirectory(third_party/glad)
add_subdirectory(third_party/glm)
add_subdirectory(third_party/stb)
add_subdirectory(third_party/lua)
add_subdirectory(third_party/miniaudio)
add_subdirectory(third_party/imgui)
add_subdirectory(third_party/fmt)
add_subdirectory(third_party/nlohmann)

# --- Библиотека движка ---
add_subdirectory(engine)

# --- Исполняемый файл движка (DLL) ---
if(BUILD_DLL)
    add_library(RoseEngine SHARED
        ${ROSE_ROOT}/engine/Main.cpp
    )
    target_link_libraries(RoseEngine PRIVATE
        EngineCore
        EngineRenderer
        EngineScene
        EngineAudio
        EnginePhysics
        EngineUI
        EngineNetworking
        EngineScripting
        EngineAnimation
        EngineAsset
        EngineSerialization
        EngineDebug
        EngineWindow
        EngineInput
        EngineEvent
        EngineMath
        EnginePlatform
        glad
        miniaudio::miniaudio
        fmt::fmt
        nlohmann_json::nlohmann_json
    )
    set_target_properties(RoseEngine PROPERTIES
        LIBRARY_OUTPUT_DIRECTORY ${ROSE_BIN}
        RUNTIME_OUTPUT_DIRECTORY ${ROSE_BIN}
    )
endif()

# --- Редактор ---
if(BUILD_EDITOR)
    add_executable(RoseEditor
        ${ROSE_ROOT}/editor/main.cpp
        ${ROSE_ROOT}/editor/Editor.cpp
        ${ROSE_ROOT}/editor/EditorPanel.cpp
        ${ROSE_ROOT}/editor/SceneHierarchy.cpp
        ${ROSE_ROOT}/editor/Inspector.cpp
        ${ROSE_ROOT}/editor/Toolbar.cpp
        ${ROSE_ROOT}/editor/AssetBrowser.cpp
        ${ROSE_ROOT}/editor/Console.cpp
    )
    target_link_libraries(RoseEditor PRIVATE
        EngineCore
        EngineRenderer
        EngineScene
        EngineUI
        imgui
        glad
        glfw
    )
    set_target_properties(RoseEditor PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY ${ROSE_BIN}
    )
endif()

# --- Тесты ---
if(BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()

# --- Копирование ассетов ---
file(COPY ${ROSE_ROOT}/assets DESTINATION ${ROSE_BIN})
