# AETHER-GMod

Native Windows x64 C++20 project scaffold for Garry's Mod Chromium x86-64.

## Status
This is an initial buildable foundation, not a finished in-game module. It contains CMake/MSVC configuration, local INI settings, a local Lua file browser, a minimal DLL entry point, and Windows CI. It does not implement injection, engine hooks, anti-cheat bypasses, remote exploit catalogs, or execution of downloaded scripts. The Lua catalog only lists local files.

## Build
Requirements: Windows 10/11 x64, Visual Studio 2022 with Desktop development with C++, CMake 3.24+.
From Developer PowerShell:
```powershell
cmake -S . -B build -A x64
cmake --build build --config Release
```
Output: build/Release/AETHER.dll.
Settings: %LOCALAPPDATA%\AetherGMod\config.ini
Local Lua files: %LOCALAPPDATA%\AetherGMod\lua
