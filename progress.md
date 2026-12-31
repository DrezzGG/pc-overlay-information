# Progress

## Current release
**0.1.6 — Unified AML plugin**

## Target
One native AML plugin for GTA San Andreas Android:
- GTA SA 2.00 / ARM32 (armeabi-v7a)
- GTA SA 2.10 / ARM64 (arm64-v8a)

All included features are compiled into one shared library per ABI. There are no separate baseline, selector, or race plugins.

## Included feature scope
1. Information text — PC-like presentation for native bottom-centre information/subtitle text.
2. Selector menu — PC-like presentation for the existing clothing selector/list.
3. Race HUD — PC-like lower-right race position and timer panel.

## Explicit exclusions
- Top-right health/health-bar HUD.
- Top-right weapon icon and weapon HUD.
- Radar/minimap and radar markers.

These excluded elements must not be hooked, drawn over, repositioned, or modified.

## Assets
- No external texture pack, custom font, or replacement UI image.
- Use GTA SA built-in font and native rendering.

## Startup safety
- [x] AML registration and logger load.
- [x] Safe bootstrap without UI hooks was confirmed by user to reach the main menu on GTA SA 2.00 ARM32.
- [x] Defer CFont hook installation until first PSDK drawHudEvent.before callback (introduced in 0.1.5).
- [x] Reset Race HUD per-frame backdrop state from the same callback rather than registering a separate startup event callback.
- [ ] Confirm 0.1.6 no longer force-closes on GTA SA 2.00 ARM32.
- [ ] Confirm information text styling is visible in-game.

## Feature implementation
### Information text
- [x] Native CFont print hook.
- [x] Limit styling to bottom-centre information/subtitle coordinates.
- [x] Pass unrelated text through unchanged.
- [x] Save and restore CFont state for styled draws.
- [ ] Runtime visual validation.

### Selector menu
- [x] Restrict styling to the clothing selector context using native ClothesPrices state.
- [x] Restrict styling to left-side clothing list bounds; exclude the instruction box above it.
- [ ] Runtime validation of layout, navigation, highlight, and selected item behavior.

### Race HUD
- [x] Detect position text in the form n/n.
- [x] Detect timer text in the form m:ss.
- [x] Restrict detection to lower-right race-panel bounds.
- [x] Preserve original text values and pass unrelated text through.
- [ ] Runtime validation during an actual race.
- [ ] Validate panel dimensions and placement against the supplied reference.

## Unified build
- [x] Remove the baseline/selector/race build variant split.
- [x] Compile Information Text, Selector Menu, and Race HUD into one module.
- [x] Use the same module name, PCOverlayInformation, for both ABIs.
- [x] CI matrix now builds only two outputs: one ARM32 plugin and one ARM64 plugin.
- [ ] CI verification after unified build change.
- [ ] Verify both ABI artifacts contain all three features.

## Diagnosis note
The user's force-close report did not include a logcat or tombstone. Installing the global CFont::PrintString hook immediately inside ON_MOD_LOAD was the strongest suspect, so 0.1.5 deferred it until the first HUD frame. This is a targeted mitigation, not a confirmed root-cause diagnosis. If force close continues, collect the AML log and Android crash tombstone and isolate the exact failing callback.

## Validation notes
A successful NDK build confirms compilation only, not in-game startup safety or visual correctness. Runtime checks must be performed in the actual game. Test GTA SA 2.00 ARM32 first, then GTA SA 2.10 ARM64. All three included features ship together in the same 0.1.6 plugin; do not reintroduce separate install variants.
