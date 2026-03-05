#pragma once

#include <windows.h>
#include <functional>
#include <unordered_map>

enum class HotkeyID : int {
    Toggle = 1,
    Hide = 2,
    Clear = 3,
    Screenshot = 4,
    FullHeight = 5,
    Width = 6,
    Transparency = 7,
    Record = 8,
    QueueScreenshot = 9,
    Abort = 15,
    Pos1 = 10,
    Pos2 = 11,
    Pos3 = 12,
    Pos4 = 13,
    Pos5 = 14,
    ScrollUp = 20,
    ScrollDown = 21,
};

class HotkeyManager {
public:
    using HotkeyCallback = std::function<void(HotkeyID)>;

    HotkeyManager(HWND hwnd);
    ~HotkeyManager();

    void RegisterHotkey(HotkeyID id, int modifiers, int vk);
    void UnregisterHotkey(HotkeyID id);
    void OnHotkey(int id);
    void SetCallback(HotkeyCallback callback) { callback_ = callback; }

private:
    HWND hwnd_;
    HotkeyCallback callback_;
    std::unordered_map<int, HotkeyID> registeredHotkeys_;
};
