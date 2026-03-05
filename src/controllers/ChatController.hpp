#pragma once

#include "../models/ConversationHistory.hpp"
#include <memory>
#include <vector>

class ChatController {
public:
    ChatController();
    ~ChatController();

    void OnPaint();
    void SendMessage(const std::string& text);
    void CaptureScreenshot();
    void QueueScreenshot();
    void SendQueuedScreenshots();
    void StartAudioRecording();
    void StopAudioRecording();
    void ClearHistory();
    void AbortCurrentRequest();
    void ScrollUp();
    void ScrollDown();
    void SetActive(bool active);
    void SetClickThrough(bool clickThrough);

private:
    ConversationHistory history_;
    bool isLoading_ = false;
    bool isRecording_ = false;
    bool isActive_ = false;
    std::vector<std::vector<uint8_t>> queuedScreenshots_;
};
