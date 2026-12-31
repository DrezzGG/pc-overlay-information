# PC Overlay Information

Native AML plugin for GTA San Andreas Android. It restyles only the requested information text, selector menu, and race HUD into a PC-like presentation while preserving the game's original gameplay state and data.

## Exact feature scope

1. **Information text** — PC-like typography, outline, shadow, and presentation for native on-screen information text.
2. **Selector menu** — PC-like presentation for the existing selector/list shown in the clothing selection screen.
3. **Race HUD** — PC-like lower-right race position and timer panel, using the game's native values.

## Explicitly out of scope

The following must remain exactly as provided by the original game:
- Top-right health/health-bar HUD.
- Top-right weapon icon and weapon HUD.
- Radar/minimap and its markers.

No hooks, overlays, replacements, or layout changes should be added for those elements.

## Assets

No external texture pack, custom font, or replacement UI images are required. The implementation uses GTA SA's built-in font and native RenderWare drawing functions only.

## Targets

- GTA SA 2.00 / ARM32 (armeabi-v7a)
- GTA SA 2.10 / ARM64 (arm64-v8a)

The official AML Plugin SDK provides BYBIT profiles for these versions. The PSDK is included as a pinned Git submodule, alongside the official AML repository.

## Clone

    git clone --recurse-submodules https://github.com/DrezzGG/pc-overlay-information.git
    cd pc-overlay-information

## Build

Install Android NDK r26 or newer, then set ANDROID_NDK_HOME.

Linux/macOS:

    export ANDROID_NDK_HOME=/path/to/android-ndk
    sh build.sh

Windows PowerShell:

    $env:ANDROID_NDK_HOME = "C:\path\to\android-ndk"
    .\build.ps1

## Status

The initial three-feature AML implementation is on branch feature/aml-pc-ui. Both ABI builds and runtime tests on GTA SA 2.00 and 2.10 remain pending. See progress.md.
