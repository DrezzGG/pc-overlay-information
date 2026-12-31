# PC Overlay Information

One native AML plugin for GTA San Andreas Android. All supported UI restyling features are compiled into the same shared library; only the CPU architecture changes between the two downloadable binaries.

## Included UI features

1. Information text — PC-like presentation for native bottom-centre information/subtitle text.
2. Selector menus — PC-like presentation for native in-world selectors across shopping price sections and active world menus (for example clothes, barber, tattoo, car-mod, food and gym selectors).
3. Race HUD — PC-like lower-right race position and timer panel.

The features are not split into separate plugins or optional install packages.

## Explicit exclusions

These original game elements must remain untouched:
- Top-right health/health-bar HUD.
- Top-right weapon icon and weapon HUD.
- Radar/minimap and its markers.

No hooks, overlays, replacements, or layout changes may be added for these excluded elements.

## Assets

No external texture pack, custom font, or replacement UI image is required. The plugin uses GTA SA built-in font and native rendering.

## Startup and resume safety

- CFont styling is installed only after the first HUD frame.
- Styling is suspended while RenderWare shutdown or the native game pause/resume events are active; original game text calls still pass through.
- AML crash callback logs the crashing library and signal for diagnosis.

## Targets and output

- GTA SA 2.00 / ARM32 (armeabi-v7a): `libPCOverlayInformation.so`
- GTA SA 2.10 / ARM64 (arm64-v8a): `libPCOverlayInformation.so`

These are two ABI builds of one plugin, not different feature variants. Install only the binary matching the game's ABI.

## Build

Install Android NDK r26 or newer, then set `ANDROID_NDK_HOME`.

Linux/macOS:

    export ANDROID_NDK_HOME=/path/to/android-ndk
    sh build.sh

Windows PowerShell:

    $env:ANDROID_NDK_HOME = "C:\\path\\to\\android-ndk"
    .\\build.ps1

The build produces one complete plugin for each ABI. See progress.md for build and runtime validation status.
