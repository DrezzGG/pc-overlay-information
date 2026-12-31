# PC Overlay Information

Native AML plugin for GTA San Andreas Android. The project target is to restyle only three existing UI groups into a PC-like presentation while preserving the game's gameplay state and data.

## Exact feature scope

1. **Information text** — PC-like typography, outline, shadow, and presentation for native on-screen information text.
2. **Selector menu** — PC-like presentation for the existing selector/list shown in the clothing selection screen.
3. **Race HUD** — PC-like lower-right race position and timer panel, using the game's native values.

## Explicitly out of scope

These original game elements must remain untouched:
- Top-right health/health-bar HUD.
- Top-right weapon icon and weapon HUD.
- Radar/minimap and its markers.

No hooks, overlays, replacements, or layout changes should be added for those elements.

## Assets and rendering

No external texture pack, custom font, or replacement UI images are required. The intended implementation uses GTA SA's built-in font and native RenderWare drawing functions only.

## Targets

- GTA SA 2.00 / ARM32 (armeabi-v7a)
- GTA SA 2.10 / ARM64 (arm64-v8a)

## Current safety build: 0.1.2

Version 0.1.2 is a **safe bootstrap build**. It registers with AML but intentionally installs no gameplay/UI hooks. This is to isolate the startup black-screen issue reported on GTA SA 2.00 ARM32. The three requested UI features are temporarily inactive in this diagnostic build.

Once the game reaches its front-end menu with this build, the UI features will be re-enabled one at a time, starting with information text. Do not use previous artifacts from earlier workflow runs for this test.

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

See progress.md for build and runtime validation status.
