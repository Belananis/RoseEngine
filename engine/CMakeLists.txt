# ============================================================================
# engine/CMakeLists.txt — CMake-скрипт для сборки библиотеки engine
# ============================================================================

# --- Core ---
add_library(EngineCore
    core/Core.h
    core/Log.h
    core/Log.cpp
)
target_include_directories(EngineCore PUBLIC ${ROSE_ROOT})
target_link_libraries(EngineCore PUBLIC fmt::fmt)

# --- Math ---
add_library(EngineMath INTERFACE)
target_include_directories(EngineMath INTERFACE ${ROSE_ROOT}/engine/math)

# --- Window ---
add_library(EngineWindow
    window/Window.h
    window/GLFWWindow.h
    window/GLFWWindow.cpp
)
target_include_directories(EngineWindow PUBLIC ${ROSE_ROOT})
target_link_libraries(EngineWindow PUBLIC EngineCore glfw)

# --- Event ---
add_library(EngineEvent INTERFACE)
target_include_directories(EngineEvent INTERFACE ${ROSE_ROOT}/engine/event)

# --- Input ---
add_library(EngineInput
    input/InputManager.h
    input/InputManager.cpp
    input/KeyCodes.h
    input/MouseCodes.h
)
target_include_directories(EngineInput PUBLIC ${ROSE_ROOT})
target_link_libraries(EngineInput PUBLIC EngineCore EngineWindow)

# --- Renderer ---
add_library(EngineRenderer
    renderer/Renderer.h
    renderer/Renderer.cpp
    renderer/OpenGLRenderer.h
    renderer/OpenGLRenderer.cpp
    renderer/Shader.h
    renderer/Shader.cpp
    renderer/VertexArray.h
    renderer/VertexArray.cpp
    renderer/Buffer.h
    renderer/Buffer.cpp
    renderer/Texture.h
    renderer/Texture.cpp
    renderer/Camera.h
    renderer/Camera.cpp
)
target_include_directories(EngineRenderer PUBLIC ${ROSE_ROOT})
target_link_libraries(EngineRenderer PUBLIC EngineCore EngineMath glad OpenGL::GL)

# --- Scene ---
add_library(EngineScene INTERFACE)
target_include_directories(EngineScene INTERFACE ${ROSE_ROOT}/engine/scene)
target_link_libraries(EngineScene INTERFACE nlohmann_json::nlohmann_json)

# --- Physics ---
add_library(EnginePhysics INTERFACE)
target_include_directories(EnginePhysics INTERFACE ${ROSE_ROOT}/engine/physics)

# --- Audio ---
add_library(EngineAudio INTERFACE)
target_include_directories(EngineAudio INTERFACE ${ROSE_ROOT}/engine/audio)
target_link_libraries(EngineAudio INTERFACE miniaudio::miniaudio)

# --- Asset ---
add_library(EngineAsset INTERFACE)
target_include_directories(EngineAsset INTERFACE ${ROSE_ROOT}/engine/asset)

# --- Animation ---
add_library(EngineAnimation INTERFACE)
target_include_directories(EngineAnimation INTERFACE ${ROSE_ROOT}/engine/animation)

# --- UI ---
add_library(EngineUI INTERFACE)
target_include_directories(EngineUI INTERFACE ${ROSE_ROOT}/engine/ui)

# --- Networking ---
add_library(EngineNetworking INTERFACE)
target_include_directories(EngineNetworking INTERFACE ${ROSE_ROOT}/engine/networking)

# --- Scripting ---
add_library(EngineScripting INTERFACE)
target_include_directories(EngineScripting INTERFACE ${ROSE_ROOT}/engine/scripting)
target_link_libraries(EngineScripting PUBLIC lua)

# --- Serialization ---
add_library(EngineSerialization INTERFACE)
target_include_directories(EngineSerialization INTERFACE ${ROSE_ROOT}/engine/serialization)
target_link_libraries(EngineSerialization INTERFACE nlohmann_json::nlohmann_json)

# --- Debug ---
add_library(EngineDebug INTERFACE)
target_include_directories(EngineDebug INTERFACE ${ROSE_ROOT}/engine/debug)

# --- Platform ---
add_library(EnginePlatform INTERFACE)
target_include_directories(EnginePlatform INTERFACE ${ROSE_ROOT}/engine/platform)
