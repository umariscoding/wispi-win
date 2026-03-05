#include "StealthWindow.hpp"
#include <dwmapi.h>
#include <d2d1.h>

#pragma comment(lib, "dwmapi.lib")

// Static helper for window message routing
static std::unordered_map<HWND, StealthWindow::MessageCallback> g_windowCallbacks;

LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wparam, LPARAM lparam) {
    if (msg == WM_CREATE) {
        SetWindowLongPtr(hwnd, GWLP_USERDATA, (LONG_PTR)GetWindowLongPtr(hwnd, GWLP_USERDATA));
    }

    auto it = g_windowCallbacks.find(hwnd);
    if (it != g_windowCallbacks.end()) {
        return it->second(msg, wparam, lparam);
    }

    return DefWindowProc(hwnd, msg, wparam, lparam);
}

StealthWindow::StealthWindow(const std::string& windowTitle, int width, int height)
    : windowTitle_(windowTitle), width_(width), height_(height) {
}

StealthWindow::~StealthWindow() {
    Destroy();
}

bool StealthWindow::Create(MessageCallback callback) {
    // Register window class
    static bool classRegistered = false;
    const char* className = "WispiStealthWindow";

    if (!classRegistered) {
        WNDCLASSA wc = {};
        wc.lpfnWndProc = WindowProc;
        wc.hInstance = GetModuleHandle(nullptr);
        wc.lpszClassName = className;
        wc.style = CS_HREDRAW | CS_VREDRAW;
        wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
        wc.cbWndExtra = 8;

        if (!RegisterClassA(&wc)) {
            return false;
        }
        classRegistered = true;
    }

    // Get primary monitor dimensions for positioning
    int screenWidth = GetSystemMetrics(SM_CXSCREEN);
    int screenHeight = GetSystemMetrics(SM_CYSCREEN);

    // Start at top-right with margin
    int startX = screenWidth - width_ - 12;
    int startY = 12;

    // Create window with stealth properties
    DWORD exStyle = WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_LAYERED | WS_EX_NOACTIVATE;
    DWORD style = WS_POPUP;

    hwnd_ = CreateWindowExA(
        exStyle,
        className,
        windowTitle_.c_str(),
        style,
        startX, startY, width_, height_,
        nullptr, nullptr,
        GetModuleHandle(nullptr),
        nullptr
    );

    if (!hwnd_) {
        return false;
    }

    // Store callback
    g_windowCallbacks[hwnd_] = callback;

    // Apply stealth properties
    ApplyStealth();

    // Create Direct2D render target
    ID2D1Factory* factory = nullptr;
    D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, &factory);
    if (factory) {
        D2D1_HWND_RENDER_TARGET_PROPERTIES props = {};
        props.hwnd = hwnd_;
        props.pixelSize = {(UINT32)width_, (UINT32)height_};
        props.presentOptions = D2D1_PRESENT_OPTIONS_NONE;

        factory->CreateHwndRenderTarget(&D2D1::RenderTargetProperties(), &props, &renderTarget_);
        factory->Release();
    }

    return hwnd_ != nullptr;
}

void StealthWindow::ApplyStealth() {
    if (!hwnd_) return;

    // Exclude from screen capture (Windows 10 2004+)
    SetWindowDisplayAffinity(hwnd_, WDA_EXCLUDEFROMCAPTURE);

    // Layered window for transparency
    SetLayeredWindowAttributes(hwnd_, 0, (BYTE)(opacity_ * 255), LWA_ALPHA);

    // Try to apply acrylic blur (Windows 11) or blur behind (Windows 10)
    ACCENT_POLICY policy = {};
    policy.AccentState = ACCENT_ENABLE_BLURBEHIND;
    policy.AccentFlags = 0;
    policy.GradientColor = 0;
    policy.AnimationId = 0;

    WINDOWCOMPOSITIONATTRIBDATA data = {};
    data.Attribute = WCA_ACCENT_POLICY;
    data.pvData = &policy;
    data.cbData = sizeof(policy);

    typedef BOOL(WINAPI * pfnSetWindowCompositionAttribute)(HWND, WINDOWCOMPOSITIONATTRIBDATA*);
    pfnSetWindowCompositionAttribute SetWindowCompositionAttribute =
        (pfnSetWindowCompositionAttribute)GetProcAddress(GetModuleHandle("user32.dll"), "SetWindowCompositionAttribute");

    if (SetWindowCompositionAttribute) {
        SetWindowCompositionAttribute(hwnd_, &data);
    }

    // Set to click-through (inactive state)
    LONG_PTR exStyle = GetWindowLongPtr(hwnd_, GWL_EXSTYLE);
    SetWindowLongPtr(hwnd_, GWL_EXSTYLE, exStyle | WS_EX_TRANSPARENT);
}

void StealthWindow::Show() {
    if (hwnd_) {
        ShowWindow(hwnd_, SW_SHOW);
        isVisible_ = true;
    }
}

void StealthWindow::Hide() {
    if (hwnd_) {
        ShowWindow(hwnd_, SW_HIDE);
        isVisible_ = false;
    }
}

void StealthWindow::Destroy() {
    if (hwnd_) {
        g_windowCallbacks.erase(hwnd_);
        DestroyWindow(hwnd_);
        hwnd_ = nullptr;
    }
}

void StealthWindow::SetSize(int width, int height) {
    width_ = width;
    height_ = height;
    UpdateWindowPos();
}

void StealthWindow::SetPosition(int x, int y) {
    if (hwnd_) {
        SetWindowPos(hwnd_, HWND_TOPMOST, x, y, width_, height_,
                     SWP_NOZORDER | SWP_NOACTIVATE);
    }
}

void StealthWindow::SnapToPosition(int position) {
    RECT rect = GetSnappedRect(position);
    SetWindowPos(hwnd_, HWND_TOPMOST,
                 rect.left, rect.top,
                 rect.right - rect.left, rect.bottom - rect.top,
                 SWP_NOZORDER | SWP_NOACTIVATE);
}

RECT StealthWindow::GetSnappedRect(int snapPosition) {
    int screenWidth = GetSystemMetrics(SM_CXSCREEN);
    int screenHeight = GetSystemMetrics(SM_CYSCREEN);
    int margin = 12;

    RECT rect = {0, 0, width_, height_};

    switch (snapPosition) {
        case 1:  // Top-left
            rect.left = margin;
            rect.top = margin;
            break;
        case 2:  // Top-center
            rect.left = (screenWidth - width_) / 2;
            rect.top = margin;
            break;
        case 3:  // Top-right
            rect.left = screenWidth - width_ - margin;
            rect.top = margin;
            break;
        case 4:  // Bottom-left
            rect.left = margin;
            rect.top = screenHeight - height_ - margin;
            break;
        case 5:  // Bottom-right
            rect.left = screenWidth - width_ - margin;
            rect.top = screenHeight - height_ - margin;
            break;
        default:
            break;
    }

    rect.right = rect.left + width_;
    rect.bottom = rect.top + height_;

    return rect;
}

void StealthWindow::SetOpacity(float alpha) {
    opacity_ = alpha;
    if (hwnd_) {
        SetLayeredWindowAttributes(hwnd_, 0, (BYTE)(opacity_ * 255), LWA_ALPHA);
    }
}

void StealthWindow::CycleOpacityLevel() {
    opacityLevel_ = (opacityLevel_ + 1) % 3;
    // Opacity will be handled by ChatController based on active state
}

void StealthWindow::SetClickThrough(bool enabled) {
    if (!hwnd_) return;

    LONG_PTR exStyle = GetWindowLongPtr(hwnd_, GWL_EXSTYLE);
    if (enabled) {
        SetWindowLongPtr(hwnd_, GWL_EXSTYLE, exStyle | WS_EX_TRANSPARENT);
    } else {
        SetWindowLongPtr(hwnd_, GWL_EXSTYLE, exStyle & ~WS_EX_TRANSPARENT);
    }
}

void StealthWindow::SetFullHeight(bool enabled) {
    fullHeight_ = enabled;
    UpdateWindowPos();
}

void StealthWindow::UpdateWindowPos() {
    if (!hwnd_) return;

    int screenHeight = GetSystemMetrics(SM_CYSCREEN);
    int h = fullHeight_ ? screenHeight : height_;

    SetWindowPos(hwnd_, HWND_TOPMOST, 0, 0, width_, h,
                 SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
}

void StealthWindow::ToggleVisibility() {
    if (isVisible_) {
        Hide();
    } else {
        Show();
    }
}

void StealthWindow::BeginDraw() {
    if (renderTarget_) {
        renderTarget_->BeginDraw();
    }
}

void StealthWindow::EndDraw() {
    if (renderTarget_) {
        HRESULT hr = renderTarget_->EndDraw();
        if (hr == D2DERR_RECREATE_TARGET) {
            renderTarget_.Reset();
        }
    }
}
