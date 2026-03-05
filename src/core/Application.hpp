#pragma once

#include "StealthWindow.hpp"
#include "HotkeyManager.hpp"
#include <memory>

class ChatController;

class Application {
public:
    Application();
    ~Application();

    bool Initialize();
    void Run();
    void Shutdown();

    StealthWindow* GetWindow() { return window_.get(); }
    ChatController* GetController() { return controller_.get(); }

private:
    std::unique_ptr<StealthWindow> window_;
    std::unique_ptr<HotkeyManager> hotkeyManager_;
    std::unique_ptr<ChatController> controller_;

    LRESULT HandleMessage(UINT msg, WPARAM wparam, LPARAM lparam);
};
