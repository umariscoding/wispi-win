#pragma once
#include <string>
#include <vector>

struct MarkdownSpan {
    std::string text;
    bool isBold = false;
    bool isCode = false;
    int headerLevel = 0;
    bool isBullet = false;
};

class MarkdownParser {
public:
    static std::vector<MarkdownSpan> Parse(const std::string& text);
    static std::string ExtractCodeBlock(const std::string& text, std::string& language);
};
