#include "ConversationHistory.hpp"

void ConversationHistory::AddMessage(const std::string& text, bool isUser) {
    messages_.push_back(MessageData(text, isUser));
    if (messages_.size() > MAX_HISTORY) {
        messages_.pop_front();
    }
}

void ConversationHistory::AddMessageWithImage(const std::string& text,
                                              const std::vector<uint8_t>& imageData,
                                              bool isUser) {
    MessageData msg(text, isUser);
    msg.imageData = imageData;
    messages_.push_back(msg);
    if (messages_.size() > MAX_HISTORY) {
        messages_.pop_front();
    }
}

void ConversationHistory::Clear() {
    messages_.clear();
}

std::deque<MessageData> ConversationHistory::GetLastN(size_t n) const {
    std::deque<MessageData> result;
    size_t start = messages_.size() > n ? messages_.size() - n : 0;
    for (size_t i = start; i < messages_.size(); ++i) {
        result.push_back(messages_[i]);
    }
    return result;
}
