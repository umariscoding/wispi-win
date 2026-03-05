# Quick Setup Guide

## Prerequisites

1. **Visual Studio 2022** - Download from [visualstudio.microsoft.com](https://visualstudio.microsoft.com)
   - During installation, select "Desktop development with C++"
   - Required components: MSVC, Windows SDK, CMake

2. **OpenAI API Key** - Get from [platform.openai.com](https://platform.openai.com/api-keys)

3. **CMake** (usually included with VS2022, or download from [cmake.org](https://cmake.org))

## Build Instructions

### Windows (Easy Method)

1. Open Command Prompt or PowerShell
2. Navigate to the wispi-win directory:
   ```bash
   cd path\to\wispi-win
   ```

3. Run the build script:
   ```bash
   build.bat Release
   ```

   Or with PowerShell:
   ```powershell
   .\build.ps1 Release
   ```

4. Wait for compilation to complete. The executable will be at:
   ```
   build\Release\wispi.exe
   ```

### Windows (Manual CMake)

1. Open Command Prompt in the wispi-win directory
2. Create build directory:
   ```bash
   mkdir build
   cd build
   ```

3. Configure CMake:
   ```bash
   cmake -G "Visual Studio 17 2022" -A x64 ..
   ```

4. Build:
   ```bash
   cmake --build . --config Release
   ```

5. Executable at: `build\Release\wispi.exe`

## Configuration

1. Create a `.env` file in the same directory as `wispi.exe`:
   ```
   OPENAI_API_KEY=sk-your-actual-api-key-here
   ```

2. **Important**: Keep your API key secure and never commit `.env` to version control

3. Alternative: Set environment variable:
   ```bash
   set OPENAI_API_KEY=sk-...
   wispi.exe
   ```

## First Run

1. Double-click `wispi.exe`
2. A small window will appear in the top-right corner
3. Test with Alt+Space to toggle active/inactive state
4. Type a message and press Enter

## Verify Installation

Test these features to ensure everything works:

1. **Text Chat**: Type a message, press Enter
2. **Screenshot**: Press Alt+S to capture screen and send to AI
3. **Audio**: Press Alt+R to start recording, Alt+R again to stop
4. **Hide/Show**: Press Alt+H to toggle window visibility
5. **Clear**: Press Alt+C to clear chat history
6. **Resize**: Press Alt+W to toggle narrow/wide mode
7. **Opacity**: Press Alt+T to cycle transparency levels
8. **Position**: Press Alt+1 to snap to top-left, Alt+3 for top-right

## Troubleshooting

### Error: "OPENAI_API_KEY not found"

Make sure you created the `.env` file correctly:
- File should be named exactly `.env` (no extension besides the dot)
- Should be in the same directory as `wispi.exe`
- Should contain: `OPENAI_API_KEY=sk-your-key-here`

### Error: "Failed to initialize application"

- Try running as Administrator
- Check that Windows 10 version is 20H2 or later (Run: winver)
- Ensure Visual C++ Runtime is installed (run the build again)

### Hotkeys Not Working

- Some applications (especially gaming software) may block hotkeys
- Try different windows or restart the application
- Check that Alt key isn't bound to something else in your system

### Window Appears Frozen or Crashes

- Check the build succeeded without errors
- Run in Debug mode for more information: `build.bat Debug`
- Ensure .env file has a valid API key

## Next Steps

After successful build:

1. Keep `wispi.exe` and `.env` together
2. You can move them to any directory
3. Create a shortcut for easy access
4. Optional: Add to startup (Windows Start > `shell:startup`, create shortcut there)

## Building in Debug Mode

For debugging and development:

```bash
build.bat Debug
```

Output: `build\Debug\wispi.exe`

Run with Visual Studio debugger to get detailed error messages.

## Cross-Compiling from macOS/Linux

Currently, this project requires Windows + Visual Studio to build. To build on Mac/Linux:

1. Use Windows VM or WSL2 with Visual Studio Build Tools
2. Or use cross-compilation toolchain (advanced)

We recommend using a Windows machine for builds.
