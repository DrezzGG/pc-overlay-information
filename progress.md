# Progress

## Current release
**0.1.8 — Unified AML plugin**

## Targets
One native AML plugin for GTA San Andreas Android:
- GTA SA 2.00 / ARM32 (armeabi-v7a)
- GTA SA 2.10 / ARM64 (arm64-v8a)

All features are compiled into one shared library per ABI. The ABI outputs share the same module name; there are no separate baseline, selector, or race plugins.

## Included feature scope
1. Information text — PC-like presentation for native bottom-centre information/subtitle text.
2. Selector menus — PC-like text styling while a supported shopping-price context is active.
3. Race HUD — PC-like lower-right race position and timer panel.

## Explicit exclusions
- Top-right health/health-bar HUD.
- Top-right weapon icon and weapon HUD.
- Radar/minimap and radar markers.

These elements must not be hooked, drawn over, repositioned, or modified.

## Assets
- No external texture pack, custom font, or replacement UI image.
- Reuse GTA SA built-in font and native rendering.

## Crash diagnosis and fix — 0.1.8
### Evidence from the user-provided 0.1.7 crash log
- [x] Crash is SIGSEGV / SEGV_ACCERR at `libGTASA.so + 0x5AB21A`, symbolized as `CFont::SetDropColor(CRGBA)`.
- [x] The captured call stack returns into `libPCOverlayInformation.so`, so the overlay's font hook is in the crashing call path.
- [x] ARM32 register R0 contains `0xFF000000`, matching the packed black-with-full-alpha CRGBA argument used by the overlay.
- [x] Removed calls to the PSDK `CFont::SetDropColor` binding from all three styled-text paths.
- [x] Set `CFont::Details.DropColor` directly instead; the hook already snapshots and restores the complete CFontDetails object around each styled draw.
- [ ] Device validation: enter a shop and confirm the crash is gone.
- [ ] Device validation: pull down the Android notification shade and return to the game.
- [ ] Device validation: confirm information text and race text still render with the expected shadow.

The log proves that SetDropColor was the crashing native call reached from the overlay. It does not independently prove the exact user action that triggered that draw.

## Selector safety
- [x] Removed direct reads of `CMenuSystem::MenuInUse` from the global CFont hook path.
- [x] Keep detection limited to the supported `CShopping::GetPricesLoaded()` state accessor.
- [ ] Device validation in clothing, barber, tattoo, car-mod, food, and other shopping contexts.
- [ ] Gym/world-menu styling remains disabled until a safe ABI-verified activity-state accessor is identified.
- [ ] Full native selector panel backgrounds/highlights are not yet re-skinned; current selector work only changes text style.

## Other features
### Information text
- [x] Native CFont print hook.
- [x] Limit styling to bottom-centre information/subtitle coordinates.
- [x] Pass unrelated text through unchanged.
- [x] Save and restore CFont state for styled draws.
- [ ] Runtime visual validation.

### Race HUD
- [x] Detect race position text in the form n/n.
- [x] Detect timer text in the form m:ss.
- [x] Restrict detection to lower-right race-panel bounds.
- [x] Preserve original text values and pass unrelated text through.
- [ ] Runtime validation during an actual race.

## Unified build
- [x] Compile all included features into one module.
- [x] Same module name, `PCOverlayInformation`, for both ABIs.
- [x] CI workflow builds only two outputs: ARM32 and ARM64.
- [ ] CI verification after 0.1.8 changes.
- [ ] Verify both ABI artifacts contain the updated build.

## Validation notes
A successful NDK build confirms compilation only, not in-game startup safety or visual correctness. Runtime checks must be performed in the actual game. All included features ship together in the same plugin.
