#pragma once

#include <d2d1.h>

namespace Theme {

// Window backgrounds (glassmorphism dark theme)
constexpr D2D1_COLOR_F WindowBg        = {13/255.f,  13/255.f,  18/255.f,  0.60f};
constexpr D2D1_COLOR_F HeaderBg        = {20/255.f,  20/255.f,  26/255.f,  0.40f};
constexpr D2D1_COLOR_F ChatBg          = {8/255.f,   8/255.f,   13/255.f,  0.30f};
constexpr D2D1_COLOR_F InputBg         = {26/255.f,  26/255.f,  31/255.f,  0.50f};
constexpr D2D1_COLOR_F InputFieldBg    = {38/255.f,  38/255.f,  46/255.f,  0.35f};

// Chat bubbles
constexpr D2D1_COLOR_F UserBubbleBg    = {71/255.f,  71/255.f,  77/255.f,  0.85f};
constexpr D2D1_COLOR_F AIBubbleBg      = {31/255.f,  31/255.f,  38/255.f,  0.50f};

// Code blocks
constexpr D2D1_COLOR_F CodeBg          = {10/255.f,  10/255.f,  13/255.f,  0.80f};
constexpr D2D1_COLOR_F CodeHeaderBg    = {31/255.f,  31/255.f,  36/255.f,  0.60f};
constexpr D2D1_COLOR_F CodeText        = {217/255.f, 217/255.f, 217/255.f, 1.00f};
constexpr D2D1_COLOR_F CodeLangLabel   = {128/255.f, 128/255.f, 128/255.f, 0.80f};

// Inline code background
constexpr D2D1_COLOR_F InlineCodeBg    = {38/255.f,  38/255.f,  38/255.f,  1.00f};

// Text colors
constexpr D2D1_COLOR_F TextPrimary     = {242/255.f, 242/255.f, 242/255.f, 1.00f};
constexpr D2D1_COLOR_F TextSecondary   = {140/255.f, 140/255.f, 140/255.f, 1.00f};
constexpr D2D1_COLOR_F TextMuted       = {115/255.f, 115/255.f, 115/255.f, 0.80f};

// Borders
constexpr D2D1_COLOR_F InputPillBorder = {89/255.f,  89/255.f,  89/255.f,  0.25f};
constexpr D2D1_COLOR_F CodeBlockBorder = {51/255.f,  51/255.f,  51/255.f,  0.30f};
constexpr D2D1_COLOR_F LoadingBubbleBorder = {64/255.f,  64/255.f,  64/255.f,  0.30f};
constexpr D2D1_COLOR_F UserBubbleBorder = {255/255.f, 255/255.f, 255/255.f, 0.15f};
constexpr D2D1_COLOR_F AIBubbleBorder  = {64/255.f,  64/255.f,  64/255.f,  0.30f};
constexpr D2D1_COLOR_F RecordingBannerBorder = {128/255.f, 51/255.f,   51/255.f,  0.30f};
constexpr D2D1_COLOR_F RecordingBannerBg = {51/255.f,   20/255.f,  20/255.f,  0.40f};

// Status dot colors
constexpr D2D1_COLOR_F StatusStealth   = {89/255.f,  179/255.f, 115/255.f, 1.00f};  // Green
constexpr D2D1_COLOR_F StatusActive    = {242/255.f, 166/255.f, 64/255.f,  1.00f};  // Amber
constexpr D2D1_COLOR_F StatusRecording = {250/255.f, 77/255.f,  77/255.f,  1.00f};  // Red
constexpr D2D1_COLOR_F StatusQueued    = {102/255.f, 153/255.f, 242/255.f, 1.00f};  // Blue

// Border width
constexpr float BorderWidth = 1.0f;

}  // namespace Theme
