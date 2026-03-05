#include "ChatController.hpp"

ChatController::ChatController() {}
ChatController::~ChatController() {}

void ChatController::OnPaint() {}
void ChatController::SendMessage(const std::string& text) {}
void ChatController::CaptureScreenshot() {}
void ChatController::QueueScreenshot() {}
void ChatController::SendQueuedScreenshots() {}
void ChatController::StartAudioRecording() {}
void ChatController::StopAudioRecording() {}
void ChatController::ClearHistory() { history_.Clear(); }
void ChatController::AbortCurrentRequest() {}
void ChatController::ScrollUp() {}
void ChatController::ScrollDown() {}
void ChatController::SetActive(bool active) { isActive_ = active; }
void ChatController::SetClickThrough(bool clickThrough) {}
