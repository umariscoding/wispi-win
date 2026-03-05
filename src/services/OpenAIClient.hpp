#pragma once
#include <string>
#include <vector>
#include <functional>

class OpenAIClient {
public:
    OpenAIClient(const std::string& apiKey);
    void SendMessage(const std::string& text, std::function<void(const std::string&)> callback);
    void SendWithScreenshot(const std::string& text, const std::vector<uint8_t>& imageData,
                           std::function<void(const std::string&)> callback);
    void SendWithMultipleScreenshots(const std::string& text,
                                     const std::vector<std::vector<uint8_t>>& imageDataList,
                                     std::function<void(const std::string&)> callback);
    void TranscribeAudio(const std::string& filePath, std::function<void(const std::string&)> callback);
    void Cancel();

private:
    std::string apiKey_;
};
