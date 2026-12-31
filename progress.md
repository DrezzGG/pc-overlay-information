# Progress

## Current release
**0.2.0 — Unified AML plugin**

## Targets
One native AML plugin for GTA San Andreas Android:
- GTA SA 2.00 / ARM32 (armeabi-v7a)
- GTA SA 2.10 / ARM64 (arm64-v8a)

All features are compiled into one shared library per ABI. The ABI outputs share the same module name; there are no separate baseline, selector, or race plugins.

## Included feature scope
1. Information text — native game information text is preserved; only recognized mod selector/race text receives scoped PC-style font state.
2. Selector menus — PC-like font styling while a supported shopping-price context is active.
3. Race HUD — top-centre race position/time panel with consistent UI font.

## Explicit exclusions
- Top-right health/health-bar HUD.
- Top-right weapon icon and weapon HUD.
- Radar/minimap and radar markers.

These elements must not be hooked, drawn over, repositioned, or modified.

## Changes — 0.2.0
### Race HUD font and row consistency
- [x] Replace `FONT_GOTHIC` (blackletter) with `FONT_MENU` for a regular UI typeface.
- [x] Track recognized race labels/values across draw calls so separately submitted right-aligned position and timer values receive the same styling.
- [x] Keep the race match constrained to the top-centre panel area.
- [x] Expand the panel right edge to match the supplied screenshot proportions.
- [ ] Device test: confirm both labels and both values use the same regular font and fit inside the dark two-row panel.

### Game/mod font separation
- [x] Native game text is the default pass-through path.
- [x] Remove broad lower-screen coordinate styling.
- [x] Save and restore the complete `CFontDetails` state around each mod-styled draw.
- [ ] Device test: confirm mission/help/subtitle/menu fonts remain unchanged.

### Selector menus
- [x] Avoid direct reads of `CMenuSystem::MenuInUse`.
- [x] Restrict detection to `CShopping::GetPricesLoaded()`.
- [x] Apply temporary `FONT_MENU` styling only inside supported shopping contexts.
- [ ] Device test clothing/barber/tattoo/car-mod/food and other shop screens.
- [ ] Gym/world selector styling remains disabled until a safe ABI-verified activity-state accessor is identified.
- [ ] Full native selector panel backgrounds/highlights are not yet re-skinned; current implementation styles selector text only.

## Crash diagnosis and fix — 0.1.8
- [x] User crash log identified SIGSEGV at `CFont::SetDropColor(CRGBA)`.
- [x] Removed calls to the PSDK `SetDropColor` wrapper and write `CFont::Details.DropColor` directly.
- [x] Keep complete CFont state restoration around custom draws.
- [ ] Device validation: enter a shop and pull down Android notification shade without force close.

## Unified build
- [x] One plugin module per ABI.
- [x] Same module name, `PCOverlayInformation`, for ARM32 and ARM64.
- [x] CI workflow builds both ABIs.
- [ ] CI verification after 0.2.0 changes.
- [ ] Verify both ABI artifacts contain the updated build.

## Validation notes
A successful NDK build confirms compilation only, not in-game startup safety or visual correctness. Runtime checks must be performed in the actual game. All included features ship together in the same plugin.
