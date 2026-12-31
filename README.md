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

## Selector preview builds

The standard build uses \`PC_OVERLAY_ENABLE_SELECTOR=0\` and activates Information Text only.

An additional compile-time preview uses \`PC_OVERLAY_ENABLE_SELECTOR=1\`. It styles the left-side text only while the native shopping system reports \`ClothesPrices\`; other shop screens and ordinary menus are passed through unchanged.

CI publishes four artifacts:
- \`selector-0\`: Information Text only; use this as the safe Phase 1 baseline.
- \`selector-1\`: Information Text + clothing selector preview; only use after confirming the baseline is stable.

## Race HUD

Race HUD remains disabled. The current coordinate-only classifier is too broad to enable safely; it must be replaced with a race-context-specific detector before it is compiled into an installable test build.

## Build

Install Android NDK r26 or newer, then set ANDROID_NDK_HOME.

Linux/macOS:

    export ANDROID_NDK_HOME=/path/to/android-ndk
    sh build.sh

Windows PowerShell:

    $env:ANDROID_NDK_HOME = "C:\\path\\to\\android-ndk"
    .\\build.ps1

See progress.md for the current test matrix.
