# PC Overlay Information

Native AML plugin for GTA San Andreas Android. The target is a PC-like restyle of exactly three existing UI groups, without changing gameplay state.

## Exact scope

1. Information text — PC-like presentation for native bottom-centre information/subtitle text.
2. Selector menu — PC-like presentation for the existing clothing selector/list.
3. Race HUD — PC-like lower-right race position and timer panel.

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

## Test variants

The CI matrix publishes separate ABI artifacts for three isolated variants:

- baseline: Information Text only. Use this as the lowest-risk test build.
- selector: Information Text + clothes selector styling. Detection requires the native shopping state ClothesPrices and left-side list coordinates.
- race: Information Text + Race HUD preview. Detection requires a numeric position string n/n or timer string m:ss in the lower-right race-panel region.

Selector and race previews are separate; they are not combined. Each variant uses native GTA font/rendering and adds no external textures.

The race detector passes all unrelated text through unchanged. It is not yet runtime-verified against the supplied race screenshot.

## Build

Install Android NDK r26 or newer, then set ANDROID_NDK_HOME.

Linux/macOS:

    export ANDROID_NDK_HOME=/path/to/android-ndk
    sh build.sh

Windows PowerShell:

    $env:ANDROID_NDK_HOME = "C:\\path\\to\\android-ndk"
    .\\build.ps1

See progress.md for the current test matrix.
