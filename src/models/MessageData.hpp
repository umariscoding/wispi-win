#pragma once

#include <string>
#include <vector>

struct MessageData {
    std::string text;
    bool isUser = false;
    std::vector<uint8_t> imageData;  // Optional image for screenshot messages

    MessageData() = default;
    MessageData(const std::string& t, bool user) : text(t), isUser(user) {}
};
