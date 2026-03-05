#pragma once

#include <windows.h>
#include <d2d1.h>
#include <dwrite.h>
#include <string>
#include <functional>

class StealthWindow {
public:
    using MessageCallback = std::function<LRESULT(UINT, WPARAM, LPARAM)>;

    StealthWindow(const std::string& windowTitle, int width, int height);
    ~StealthWindow();

    // Window management
    bool Create(MessageCallback callback);
    void Show();
    void Hide();
    void Destroy();

    // Window properties
    HWND GetHandle() const { return hwnd_; }
    void SetSize(int width, int height);
    void SetPosition(int x, int y);
    void SnapToPosition(int position);  // 1-5 for top-left, top-center, top-right, bottom-left, bottom-right
    void SetOpacity(float alpha);
    void SetClickThrough(bool enabled);
    void SetFullHeight(bool enabled);
    void ToggleVisibility();

    // Rendering
    ID2D1HwndRenderTarget* GetRenderTarget() const { return renderTarget_.Get(); }
    void BeginDraw();
    void EndDraw();

    // Getters
    int GetWidth() const { return width_; }
    int GetHeight() const { return height_; }
    float GetOpacity() const { return opacity_; }
    bool IsActive() const { return isActive_; }
    bool IsVisible() const { return isVisible_; }

    // Opacity cycling
    void CycleOpacityLevel();

private:
    HWND hwnd_ = nullptr;
    std::string windowTitle_;
    int width_;
    int height_;
    float opacity_ = 0.82f;
    bool isActive_ = false;
    bool isVisible_ = true;
    bool fullHeight_ = false;
    int opacityLevel_ = 0;  // 0, 1, or 2

    // Direct2D
    Microsoft::WRL::ComPtr<ID2D1HwndRenderTarget> renderTarget_;

    // Window positioning
    void UpdateWindowPos();
    void ApplyStealth();

    // Helper to convert window rect to screen-relative
    RECT GetSnappedRect(int snapPosition);
};
