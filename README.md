# PC Overlay Information

Native AML plugin for GTA San Andreas Android. The target is a PC-like restyle of exactly three existing UI groups, without changing gameplay state.

## Exact scope

1. **Information text** — PC-like presentation for native bottom-centre information/subtitle text.
2. **Selector menu** — PC-like presentation for the existing clothing selector/list.
3. **Race HUD** — PC-like lower-right race position and timer panel.

## Explicit exclusions

These original game elements must remain untouched:
- Top-right health/health-bar HUD.
- Top-right weapon icon and weapon HUD.
- Radar/minimap and its markers.

No hooks, overlays, replacements, or layout changes may be added for these excluded elements.

## Assets

No external texture pack, custom font, or replacement UI image is required. The plugin uses the GTA SA built-in font and native rendering.

## Targets

- GTA SA 2.00 / ARM32 (armeabi-v7a)
- GTA SA 2.10 / ARM64 (arm64-v8a)

## Current build: 0.1.3 — Information Text Phase 1

The 0.1.2 safe bootstrap was confirmed by the user to reach the game menu. Version 0.1.3 now enables **only** the information-text feature. Its ARM32 and ARM64 builds passed in [GitHub Actions run 52966086696](https://github.com/DrezzGG/pc-overlay-information/actions/runs/52966086696); downloadable artifacts are attached to that run.

The text hook:
- Changes styling only for text drawn in the bottom-centre information/subtitle region.
- Passes all other text to the game's original CFont function unchanged.
- Saves and restores the native font state.
- Checks the game library, symbol, hook result, and original function pointer before considering the hook installed.

Selector and Race HUD remain disabled while Phase 1 is tested. Do not install an artifact from an earlier workflow run.

## Build

Install Android NDK r26 or newer, then set ANDROID_NDK_HOME.

Linux/macOS:

    export ANDROID_NDK_HOME=/path/to/android-ndk
    sh build.sh

Windows PowerShell:

    $env:ANDROID_NDK_HOME = "C:\path\to\android-ndk"
    .\build.ps1

See progress.md for the current test matrix.
