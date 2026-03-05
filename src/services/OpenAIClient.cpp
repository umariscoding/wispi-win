#include "OpenAIClient.hpp"
OpenAIClient::OpenAIClient(const std::string& apiKey) : apiKey_(apiKey) {}
void OpenAIClient::SendMessage(const std::string& text, std::function<void(const std::string&)> callback) {}
void OpenAIClient::SendWithScreenshot(const std::string& text, const std::vector<uint8_t>& imageData,
                                      std::function<void(const std::string&)> callback) {}
void OpenAIClient::SendWithMultipleScreenshots(const std::string& text,
                                               const std::vector<std::vector<uint8_t>>& imageDataList,
                                               std::function<void(const std::string&)> callback) {}
void OpenAIClient::TranscribeAudio(const std::string& filePath, std::function<void(const std::string&)> callback) {}
void OpenAIClient::Cancel() {}
