#include <windows.h>
#include <d2d1.h>
#include <dwrite.h>
#include "core/Application.hpp"
#include "config/AppConfig.hpp"

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    // Initialize COM
    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);

    // Check API key
    auto apiKey = AppConfig::GetOpenAIApiKey();
    if (!apiKey) {
        MessageBoxA(nullptr,
                   "OPENAI_API_KEY environment variable or .env file not found.\n\n"
                   "Please create a .env file with:\n"
                   "OPENAI_API_KEY=your-api-key-here",
                   "Wispi Configuration Error",
                   MB_OK | MB_ICONERROR);
        return 1;
    }

    // Create and run application
    Application app;
    if (!app.Initialize()) {
        MessageBoxA(nullptr, "Failed to initialize application", "Wispi Error", MB_OK | MB_ICONERROR);
        CoUninitialize();
        return 1;
    }

    app.Run();
    app.Shutdown();

    CoUninitialize();
    return 0;
}
