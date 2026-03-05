#include "HotkeyManager.hpp"

HotkeyManager::HotkeyManager(HWND hwnd) : hwnd_(hwnd) {}

HotkeyManager::~HotkeyManager() {
    for (auto& pair : registeredHotkeys_) {
        UnregisterHotkey(pair.second);
    }
}

void HotkeyManager::RegisterHotkey(HotkeyID id, int modifiers, int vk) {
    int idInt = static_cast<int>(id);
    if (::RegisterHotKey(hwnd_, idInt, modifiers | MOD_NOREPEAT, vk)) {
        registeredHotkeys_[idInt] = id;
    }
}

void HotkeyManager::UnregisterHotkey(HotkeyID id) {
    int idInt = static_cast<int>(id);
    ::UnregisterHotKey(hwnd_, idInt);
    registeredHotkeys_.erase(idInt);
}

void HotkeyManager::OnHotkey(int id) {
    auto it = registeredHotkeys_.find(id);
    if (it != registeredHotkeys_.end() && callback_) {
        callback_(it->second);
    }
}
