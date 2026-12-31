# Progress

## Target

AML plugin for GTA San Andreas Android:
- GTA SA 2.00 / ARM32 (armeabi-v7a)
- GTA SA 2.10 / ARM64 (arm64-v8a)

This project is a UI presentation/restyling plugin only. It must preserve native gameplay data and behavior. No external texture assets are planned.

## In-scope features

- [x] Information text module: guarded native CFont hook with PC-like font style, outline, and shadow.
- [x] Selector menu module: styles the existing clothing selector/list in the native clothes-selection context.
- [x] Race HUD module: restyles lower-right position/time text and draws a native-rendered backing panel.

## Explicitly excluded — do not implement

- [x] Keep the top-right health/health-bar HUD untouched.
- [x] Keep the top-right weapon icon and weapon HUD untouched.
- [x] Keep radar/minimap, markers, and radar layout untouched.

The initially-added HealthHud module has been removed from source and build configuration.

## Foundation

- [x] AML plugin metadata and GTA SA package restriction.
- [x] AML and AML PSDK pinned as Git submodules.
- [x] NDK configuration for ARM32 and ARM64.
- [x] PSDK BYBIT profiles used for version-dependent game data/functions.
- [x] Built-in fonts and RenderWare drawing only; no extra textures.
- [x] Build configuration no longer compiles or registers a health HUD module.
- [x] Build ARM32 with Android NDK (GitHub Actions run #2 passed; .so artifact uploaded).
- [x] Build ARM64 with Android NDK (GitHub Actions run #2 passed; .so artifact uploaded).
- [ ] Runtime test on GTA SA 2.00 ARM32.
- [ ] Runtime test on GTA SA 2.10 ARM64.
- [ ] Verify selector classification and text styling on multiple aspect ratios.
- [ ] Verify race HUD detection does not affect unrelated lower-right text.

## Validation notes

The current source is an initial implementation, not a release-certified plugin. Information text uses a symbol-checked CFont hook. Selector styling is gated by the game's ClothesPrices shopping context. Race text is currently classified by its lower-right screen position; runtime testing must confirm that this is sufficiently specific for the target races.

No implementation should read, draw over, reposition, or otherwise modify the excluded health/weapon HUD or radar.

## Latest update

Removed the mistakenly-added HealthHud source module and its build/startup references. Corrected README and progress scope to three requested UI groups only. Added a dual-ABI Android NDK CI workflow; both ABI build jobs passed in [GitHub Actions run #2](https://github.com/DrezzGG/pc-overlay-information/actions/runs/52963982058). Runtime checks in GTA SA remain pending.
