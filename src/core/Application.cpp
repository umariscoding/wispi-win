#include "Application.hpp"
#include "../controllers/ChatController.hpp"
#include "../config/AppConfig.hpp"

Application::Application() {}

Application::~Application() {
    Shutdown();
}

bool Application::Initialize() {
    // Create window
    window_ = std::make_unique<StealthWindow>(AppConfig::APP_NAME, 480, 480);

    // Create hotkey manager
    // Will be set up after window is created

    // Create controller
    controller_ = std::make_unique<ChatController>();

    return window_ != nullptr;
}

void Application::Run() {
    MSG msg = {};
    while (GetMessage(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
}

void Application::Shutdown() {
    controller_.reset();
    hotkeyManager_.reset();
    window_.reset();
}

LRESULT Application::HandleMessage(UINT msg, WPARAM wparam, LPARAM lparam) {
    switch (msg) {
        case WM_HOTKEY:
            if (hotkeyManager_) {
                hotkeyManager_->OnHotkey((int)wparam);
            }
            return 0;

        case WM_PAINT:
            if (controller_) {
                controller_->OnPaint();
            }
            return 0;

        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;

        default:
            return DefWindowProc(window_->GetHandle(), msg, wparam, lparam);
    }
}
