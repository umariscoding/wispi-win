#pragma once
#include <vector>
#include <cstdint>

class ScreenCapture {
public:
    static std::vector<uint8_t> CaptureScreen();
};
