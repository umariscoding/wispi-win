cmake_minimum_required(VERSION 3.16)
project(wispi-win VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreadedDLL")

# Windows-specific settings
if(NOT MSVC)
    message(FATAL_ERROR "This project requires MSVC (Visual Studio)")
endif()

# Dependencies: Direct2D, DirectWrite, WASAPI, DXGI (all built-in Windows SDK)
# External: nlohmann/json (header-only), custom base64 (header-only)

# Source files
set(SOURCES
    src/main.cpp
    src/config/AppConfig.cpp
    src/core/Application.cpp
    src/core/StealthWindow.cpp
    src/core/HotkeyManager.cpp
    src/controllers/ChatController.cpp
    src/models/MessageData.cpp
    src/models/ConversationHistory.cpp
    src/services/OpenAIClient.cpp
    src/services/ScreenCapture.cpp
    src/services/AudioRecorder.cpp
    src/rendering/Renderer.cpp
    src/rendering/MarkdownParser.cpp
    src/rendering/Animation.cpp
    src/ui/ChatView.cpp
    src/ui/MessageView.cpp
    src/ui/TextBubbleView.cpp
    src/ui/CodeBlockView.cpp
    src/ui/InputBar.cpp
    src/ui/HeaderBar.cpp
    src/ui/LoadingView.cpp
    src/ui/RecordingBanner.cpp
    src/ui/ScreenshotBubble.cpp
)

set(HEADERS
    src/config/AppConfig.hpp
    src/config/Theme.hpp
    src/core/Application.hpp
    src/core/StealthWindow.hpp
    src/core/HotkeyManager.hpp
    src/controllers/ChatController.hpp
    src/models/MessageData.hpp
    src/models/ConversationHistory.hpp
    src/services/OpenAIClient.hpp
    src/services/ScreenCapture.hpp
    src/services/AudioRecorder.hpp
    src/rendering/Renderer.hpp
    src/rendering/MarkdownParser.hpp
    src/rendering/Animation.hpp
    src/ui/ChatView.hpp
    src/ui/MessageView.hpp
    src/ui/TextBubbleView.hpp
    src/ui/CodeBlockView.hpp
    src/ui/InputBar.hpp
    src/ui/HeaderBar.hpp
    src/ui/LoadingView.hpp
    src/ui/RecordingBanner.hpp
    src/ui/ScreenshotBubble.hpp
)

# Main executable
add_executable(wispi ${SOURCES} ${HEADERS} resources/app.manifest)

# Include directories
target_include_directories(wispi PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${CMAKE_CURRENT_SOURCE_DIR}/third_party
)

# Windows SDK libraries
target_link_libraries(wispi PRIVATE
    user32.lib
    gdi32.lib
    d2d1.lib
    dwrite.lib
    dxgi.lib
    d3d11.lib
    gdiplus.lib
    winhttp.lib
    ole32.lib
    oleaut32.lib
    uuid.lib
    audiosessiontypes.lib
    dwmapi.lib
)

# Compiler flags
if(MSVC)
    target_compile_options(wispi PRIVATE /W4 /permissive- /utf-8)
    set_target_properties(wispi PROPERTIES SUBSYSTEM WINDOWS)
endif()

# Post-build: copy .env.example
add_custom_command(TARGET wispi POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy ${CMAKE_CURRENT_SOURCE_DIR}/.env.example
    ${CMAKE_CURRENT_BINARY_DIR}/.env.example
)

# Install
install(TARGETS wispi DESTINATION bin)
install(FILES .env.example DESTINATION .)
