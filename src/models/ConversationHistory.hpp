#pragma once

#include "MessageData.hpp"
#include <deque>

class ConversationHistory {
public:
    void AddMessage(const std::string& text, bool isUser);
    void AddMessageWithImage(const std::string& text, const std::vector<uint8_t>& imageData, bool isUser);
    void Clear();

    const std::deque<MessageData>& GetMessages() const { return messages_; }
    std::deque<MessageData> GetLastN(size_t n) const;

    size_t Size() const { return messages_.size(); }

private:
    std::deque<MessageData> messages_;
    static constexpr size_t MAX_HISTORY = 8;
};
