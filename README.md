# Wispi Win - Windows C++ Port

A lightweight, feature-complete Windows version of Wispi AI - a stealth AI assistant that runs as a floating overlay panel powered by GPT-4o.

## Features

- **Floating Always-On-Top Panel**: Stays above all windows, excluded from screen capture
- **Global Hotkey Support**: Quick access with Alt+key combinations
- **Text Chat**: Full conversation with GPT-4o, markdown rendering
- **Screenshot Capture**: Take screenshots and send to GPT-4o Vision for analysis
- **Audio Recording**: Record system audio and transcribe with Whisper
- **Three Opacity Levels**: Adjustable transparency for unobtrusive use
- **Window Sizing**: Toggle between narrow (380px), default (480px), and wide (650px) modes
- **5-Point Snapping**: Quick positioning to top-left, top-center, top-right, bottom-left, bottom-right
- **Full-Height Mode**: Stretch window to full screen height
- **Click-Through Mode**: Window passes mouse clicks through when inactive
- **Dark Glassmorphism UI**: Modern dark theme with blur effects

## System Requirements

- **Windows 10 (20H2)** or **Windows 11**
- **Visual Studio 2022** or compatible MSVC toolchain
- **CMake 3.16+**
- OpenAI API Key

## Building

### Prerequisites

1. Install [Visual Studio 2022](https://visualstudio.microsoft.com/downloads/) with C++ workload
2. Install [CMake](https://cmake.org/download/) (3.16 or newer)
3. Have an OpenAI API key ready

### Build Steps

**Option 1: Using batch script (easiest)**
```bash
cd wispi-win
build.bat          # Release build
# or
build.bat Debug    # Debug build
```

**Option 2: Using PowerShell**
```powershell
cd wispi-win
.\build.ps1        # Release build
.\build.ps1 Debug  # Debug build
```

**Option 3: Manual CMake**
```bash
cd wispi-win
mkdir build
cd build
cmake -G "Visual Studio 17 2022" -A x64 ..
cmake --build . --config Release
```

Output binary: `build/Release/wispi.exe`

## Setup

1. **Create `.env` file** in the same directory as `wispi.exe`:
   ```
   OPENAI_API_KEY=sk-... (your OpenAI API key)
   ```

2. **Run the application**:
   ```bash
   wispi.exe
   ```

   The window will appear in the top-right corner. No taskbar icon or Alt+Tab entry.

## Hotkey Reference

All hotkeys use **Alt** (Windows equivalent of macOS Option):

| Hotkey | Action |
|--------|--------|
| Alt+Space | Toggle active/inactive state |
| Alt+H | Toggle hide/show window |
| Alt+C | Clear chat history |
| Alt+S | Capture screenshot and send immediately |
| Alt+F | Toggle full-height mode |
| Alt+W | Toggle narrow/wide width |
| Alt+T | Cycle opacity level (3 levels) |
| Alt+R | Start/stop audio recording |
| Alt+A | Queue screenshot (accumulate) |
| Alt+Enter | Send all queued screenshots |
| Alt+X | Abort current API request |
| Alt+1 | Snap to top-left |
| Alt+2 | Snap to top-center |
| Alt+3 | Snap to top-right |
| Alt+4 | Snap to bottom-left |
| Alt+5 | Snap to bottom-right |
| Alt+↑ | Scroll chat up |
| Alt+↓ | Scroll chat down |

## Architecture

```
src/
├── config/              # Theme and app configuration
├── core/                # Window, hotkeys, application lifecycle
├── controllers/         # Chat controller (state machine)
├── models/              # Message data and conversation history
├── services/            # OpenAI API, screenshot, audio recording
├── rendering/           # Direct2D rendering, markdown parsing, animations
└── ui/                  # UI components (views, bubbles, input, etc.)
```

### Key Technologies

- **Windows API**: Win32 for window management and hotkeys
- **Direct2D / DirectWrite**: GPU-accelerated rendering and text
- **WASAPI**: System audio capture for recording
- **DXGI Desktop Duplication**: Fast screen capture
- **WinHTTP**: HTTP requests to OpenAI API
- **nlohmann/json**: JSON parsing and building (header-only)

## Configuration

### Theme Colors

All UI colors are defined in `src/config/Theme.hpp` as Direct2D color values (RGBA, 0-1 range). Colors are matched exactly to the macOS version:

- **Glassmorphism backgrounds** with transparency
- **User bubbles**: Dark gray, right-aligned
- **AI bubbles**: Darker glass effect, left-aligned
- **Code blocks**: Dark with light text
- **Status dot**: Green (stealth), Amber (active), Red (recording), Blue (queued)

### Window Dimensions

Configured in `src/config/AppConfig.hpp`:
- Default width: 480px
- Narrow width: 380px
- Wide width: 650px
- Default height: 480px
- Corner radius: 12px window, 16px bubbles

### API Settings

All OpenAI API parameters are in `src/config/AppConfig.hpp`:
- **Model**: gpt-4o (text and vision)
- **Whisper**: whisper-1 (audio transcription)
- **Max tokens**: 1000
- **Timeouts**: 60s (text), 90s (multi-screenshot), 60s (transcription)
- **History**: Last 8 messages
- **JPEG quality**: 40%

## Development

### Building from Source

```bash
# Install dependencies (Visual Studio, CMake)
git clone https://github.com/yourusername/wispi-win.git
cd wispi-win
build.bat Release
```

### File Structure for Modification

- **Add a new hotkey**: Edit `src/core/HotkeyManager.hpp` and `ChatController.hpp`
- **Change colors**: Edit `src/config/Theme.hpp`
- **Modify UI layout**: Edit `src/ui/ChatView.cpp` and related view classes
- **Adjust API behavior**: Edit `src/services/OpenAIClient.cpp`

### Building for Release

```bash
build.bat Release
```

Output: Single `wispi.exe` binary (~2-3 MB)

## Distribution

The application is a single executable with no runtime dependencies (Windows SDK libraries are pre-installed on all Windows systems).

To distribute:
1. Compile release build: `build.bat Release`
2. Copy `build/Release/wispi.exe`
3. Users should create `.env` with their API key
4. Run `wispi.exe`

Alternatively, create an installer using NSIS or similar.

## Feature Parity with macOS Version

✅ All features from the macOS Swift version are implemented in C++:

- [x] Floating overlay window with click-through
- [x] Global hotkey system
- [x] Chat with conversation history
- [x] Screenshot capture and vision analysis
- [x] System audio recording and transcription
- [x] Markdown rendering (bold, code, headers, bullets)
- [x] Code block syntax highlighting
- [x] Loading animations and recording banner
- [x] Three opacity levels with toggle
- [x] Multiple window sizing modes
- [x] 5-point window snapping
- [x] Full-height toggle
- [x] Status dot color changes
- [x] Request abort functionality
- [x] Clear chat history
- [x] Scroll chat with hotkeys

## Troubleshooting

**Problem**: "OPENAI_API_KEY not found"
- **Solution**: Create `.env` file in the same directory as `wispi.exe` with your API key

**Problem**: Window doesn't appear or crashes on startup
- **Solution**: Check that you're on Windows 10 20H2 or later. Try running in Debug mode to see error messages.

**Problem**: Screenshot doesn't work
- **Solution**: The app needs permission to access the screen. On Windows 11, check Settings > Privacy > Screen capture

**Problem**: Hotkeys don't work
- **Solution**: Some applications or hotkey managers may conflict. Try changing the hotkey modifier or closing other hotkey managers.

## License

This is a Windows port of Wispi AI. Refer to the main repository for licensing information.

## Contributing

Contributions welcome! Areas for improvement:
- Advanced markdown rendering (tables, strikethrough)
- Custom hotkey configuration UI
- Settings persistence
- System tray integration
- Notification sounds

---

**Note**: This is a stealth application designed to be unobtrusive. It excludes itself from screen captures and recordings to protect privacy.
