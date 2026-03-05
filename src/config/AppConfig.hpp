#pragma once

#include <string>
#include <optional>

namespace AppConfig {

// App constants
constexpr const char* APP_NAME = "safari";
constexpr const char* DISPLAY_NAME = "safari";
constexpr const char* BUNDLE_ID = "local.safari.app";

// Window dimensions
constexpr int WINDOW_WIDTH_DEFAULT = 480;
constexpr int WINDOW_WIDTH_NARROW = 380;
constexpr int WINDOW_WIDTH_WIDE = 650;
constexpr int WINDOW_HEIGHT_DEFAULT = 480;

// UI dimensions
constexpr int HEADER_HEIGHT = 28;
constexpr int INPUT_AREA_HEIGHT = 48;
constexpr int RECORDING_BANNER_HEIGHT = 28;
constexpr int SEND_BUTTON_SIZE = 28;

// Corner radii (pixels)
constexpr float CORNER_RADIUS_WINDOW = 12.0f;
constexpr float CORNER_RADIUS_BUBBLE = 16.0f;
constexpr float CORNER_RADIUS_CODE = 12.0f;
constexpr float CORNER_RADIUS_PILL = 16.0f;

// Margins and padding
constexpr int MARGIN_SCREEN_EDGE = 12;
constexpr int MESSAGE_SPACING = 10;
constexpr int MESSAGE_SUB_SPACING = 6;
constexpr int CHAT_PADDING_TOP = 8;
constexpr int INPUT_PILL_MARGIN = 8;

// Opacity levels (active, inactive)
constexpr float OPACITY_LEVEL_0_ACTIVE = 0.94f;
constexpr float OPACITY_LEVEL_0_INACTIVE = 0.82f;
constexpr float OPACITY_LEVEL_1_ACTIVE = 0.70f;
constexpr float OPACITY_LEVEL_1_INACTIVE = 0.55f;
constexpr float OPACITY_LEVEL_2_ACTIVE = 0.45f;
constexpr float OPACITY_LEVEL_2_INACTIVE = 0.30f;

// Animation timings
constexpr int ANIMATION_FRAME_MS = 16;  // ~60fps
constexpr int LOADING_DOT_DELAY_MS = 150;
constexpr int RECORDING_PULSE_MS = 800;
constexpr int SCREENSHOT_PULSE_MS = 600;
constexpr int LOADING_AMPLITUDE = 150;

// API settings
constexpr const char* OPENAI_API_BASE = "https://api.openai.com/v1";
constexpr const char* CHAT_MODEL = "gpt-4o";
constexpr const char* VISION_MODEL = "gpt-4o";
constexpr const char* WHISPER_MODEL = "whisper-1";
constexpr int MAX_TOKENS = 1000;
constexpr int MAX_HISTORY_MESSAGES = 8;
constexpr int API_TIMEOUT_SECONDS = 60;
constexpr int API_TIMEOUT_MULTI_SCREENSHOT_SECONDS = 90;
constexpr int API_TIMEOUT_TRANSCRIPTION_SECONDS = 60;
constexpr float JPEG_COMPRESSION_QUALITY = 0.4f;  // 40%
constexpr int MIN_RECORDING_FILE_SIZE = 1000;
constexpr int POST_RECORDING_DELAY_MS = 500;

// Audio capture
constexpr int AUDIO_SAMPLE_RATE = 44100;
constexpr int AUDIO_CHANNELS = 1;

// Load API key from environment
std::optional<std::string> GetOpenAIApiKey();

}  // namespace AppConfig
