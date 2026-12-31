# Progress

## Current release
**0.1.9 — Unified AML plugin**

## Targets
One native AML plugin for GTA San Andreas Android:
- GTA SA 2.00 / ARM32 (armeabi-v7a)
- GTA SA 2.10 / ARM64 (arm64-v8a)

All features are compiled into one shared library per ABI. The ABI outputs share the same module name; there are no separate baseline, selector, or race plugins.

## Included feature scope
1. Information text — native game information text is preserved; only explicit mod-managed selector/race text receives scoped PC-style font state.
2. Selector menus — PC-like font styling while a supported shopping-price context is active.
3. Race HUD — PC-like styling for the top-centre race position/time panel.

## Explicit exclusions
- Top-right health/health-bar HUD.
- Top-right weapon icon and weapon HUD.
- Radar/minimap and radar markers.

These elements must not be hooked, drawn over, repositioned, or modified.

## Assets
- No external texture pack, custom font, or replacement UI image.
- Reuse GTA SA built-in font and native rendering.

## Changes — 0.1.9
### Separate mod font state from native game font
- [x] Remove generic bottom-screen coordinate classification. This was styling unrelated mission/help/menu text because it happened to be drawn in the lower screen area.
- [x] Keep native game text pass-through as the default path.
- [x] Restrict custom font changes to recognized selector context and exact race HUD strings.
- [x] Snapshot and restore the complete `CFontDetails` state around each custom draw using a scoped guard.
- [ ] Device test: confirm mission/help/subtitle/menu fonts remain unchanged in and out of menus.

### Race HUD placement
- [x] Move race detection from lower-right to top-centre based on the supplied 1536x720 screenshot.
- [x] Recognize both race labels (`POSITION`, `TIME`) and value formats (`n/n`, `m:ss`).
- [x] Draw a fixed two-row panel at the matching top-centre location.
- [x] Keep detection bounds away from the top-right health/weapon HUD and top-left radar.
- [ ] Device test: verify detection coordinates match runtime CFont positions and panel aligns at device aspect ratio.

### Selector menus
- [x] Remove unsafe direct reads of `CMenuSystem::MenuInUse`.
- [x] Restrict detection to `CShopping::GetPricesLoaded()` shopping contexts.
- [x] Apply font state only while a supported shopping context is active.
- [ ] Device test clothing/barber/tattoo/car-mod/food and other shop screens.
- [ ] Gym/world selector styling remains disabled until a safe ABI-verified activity-state accessor is identified.
- [ ] Full native selector panel backgrounds/highlights are not yet re-skinned; current implementation styles selector text only.

## Crash diagnosis and fix — 0.1.8
### Evidence from the user-provided 0.1.7 crash log
- [x] Crash is SIGSEGV / SEGV_ACCERR at `libGTASA.so + 0x5AB21A`, symbolized as `CFont::SetDropColor(CRGBA)`.
- [x] The captured call stack returns into `libPCOverlayInformation.so`, so the overlay's font hook is in the crashing call path.
- [x] Removed calls to the PSDK `CFont::SetDropColor` binding from all styled-text paths.
- [x] Set `CFont::Details.DropColor` directly.
- [ ] Device validation: enter a shop and pull down Android notification shade without force close.

## Other features
### Information text
- [x] Native CFont print hook.
- [x] Preserve game-owned bottom-screen information text.
- [x] Pass unrelated game text through unchanged.
- [x] Save and restore CFont state around mod-styled text.
- [ ] Runtime visual validation.

### Race HUD
- [x] Detect position text in the form n/n.
- [x] Detect timer text in the form m:ss.
- [x] Detect exact race labels.
- [x] Restrict detection to top-centre race-panel bounds.
- [x] Draw a two-row dark PC-like backdrop.
- [ ] Runtime validation during an actual race.

## Unified build
- [x] Compile all included features into one module.
- [x] Same module name, `PCOverlayInformation`, for both ABIs.
- [x] CI workflow builds only two outputs: ARM32 and ARM64.
- [ ] CI verification after 0.1.9 changes.
- [ ] Verify both ABI artifacts contain the updated build.

## Validation notes
A successful NDK build confirms compilation only, not in-game startup safety or visual correctness. Runtime checks must be performed in the actual game. All included features ship together in the same plugin.
