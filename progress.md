# Progress

## Target

AML plugin for GTA San Andreas Android:
- GTA SA 2.00 / ARM32 (armeabi-v7a)
- GTA SA 2.10 / ARM64 (arm64-v8a)

The project only restyles existing UI. It does not create replacement gameplay systems. No external texture assets are planned.

## Requested features

- [x] Health information HUD module: reads live player health/armour and draws PC-like bars using GTA's native renderer.
- [x] Information text module: guarded CFont::PrintString hook for PC-like text treatment.
- [x] Selector menu module: detects the native clothes-shopping selector context and changes its text style.
- [x] Race HUD module: styles the lower-right native race text and adds a native-rendered backing panel.

## Foundation

- [x] AML plugin metadata and GTA SA package restriction.
- [x] AML and AML PSDK pinned as Git submodules.
- [x] NDK configuration for ARM32 and ARM64.
- [x] PSDK BYBIT profiles used for game data/function access.
- [x] Built-in fonts and RenderWare drawing only; no extra textures.
- [ ] Build ARM32 with Android NDK.
- [ ] Build ARM64 with Android NDK.
- [ ] Runtime test on GTA SA 2.00 ARM32.
- [ ] Runtime test on GTA SA 2.10 ARM64.
- [ ] Verify safe-area scaling and text classification on multiple resolutions.

## Validation notes

The modules are an initial implementation, not yet release-certified. The health HUD reads the real player stats. Information text uses a symbol-checked native CFont hook. Clothes selector styling is gated by the game's ClothesPrices shopping context. Race text is currently identified by its lower-right HUD position; device testing is needed to confirm that this position filter catches only the race overlay on the target builds.

## Latest update

Created the AML dual-ABI foundation and the four requested UI modules on feature/aml-pc-ui. Build and game validation remain pending.
