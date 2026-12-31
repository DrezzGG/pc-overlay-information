# Progress

## Current release
**0.1.7 — Unified AML plugin**

## Target
One native AML plugin for GTA San Andreas Android:
- GTA SA 2.00 / ARM32 (armeabi-v7a)
- GTA SA 2.10 / ARM64 (arm64-v8a)

All included features are compiled into one shared library per ABI. There are no separate baseline, selector, or race plugins.

## Included feature scope
1. Information text — PC-like presentation for native bottom-centre information/subtitle text.
2. Selector menus — PC-like presentation for in-world shopping and activity selectors.
3. Race HUD — PC-like lower-right race position and timer panel.

## Explicit exclusions
- Top-right health/health-bar HUD.
- Top-right weapon icon and weapon HUD.
- Radar/minimap and radar markers.

These excluded elements must not be hooked, drawn over, repositioned, or modified.

## Assets
- No external texture pack, custom font, or replacement UI image.
- Use GTA SA built-in font and native rendering.

## Bug fix 0.1.7
### Android swipe-down / app pause crash mitigation
- [x] Add RenderWare shutdown and reinitialization listeners.
- [x] Suspend custom CFont styling while RenderWare is shut down.
- [x] Suspend custom styling during native game pause; resume it on user resume.
- [x] Keep original CFont::PrintString calls flowing while styling is suspended.
- [x] Add AML ON_GAME_CRASH logging for crashing library, signal, and code.
- [ ] Runtime test: pull Android notification shade down and return to GTA SA without force close.
- [ ] If force close remains, inspect AML crash log and Android logcat/tombstone; root cause is not confirmed without device evidence.

### Shop / gym / world selector coverage
- [x] Expand shopping context from ClothesPrices-only to all valid native shopping price sections.
- [x] Add active CMenuSystem context for world menus such as gym selectors.
- [x] Widen selector text bounds to cover in-world menu panel layouts.
- [ ] Runtime test in clothing shop, barber, tattoo, car mod, food shop, and gym.
- [ ] Confirm non-menu gameplay text and excluded HUD/radar remain unchanged.

## Other features
### Information text
- [x] Native CFont print hook.
- [x] Limit styling to bottom-centre information/subtitle coordinates.
- [x] Pass unrelated text through unchanged.
- [x] Save and restore CFont state for styled draws.
- [ ] Runtime visual validation.

### Race HUD
- [x] Detect position text in the form n/n.
- [x] Detect timer text in the form m:ss.
- [x] Restrict detection to lower-right race-panel bounds.
- [x] Preserve original text values and pass unrelated text through.
- [ ] Runtime validation during an actual race.
- [ ] Validate panel dimensions and placement against the supplied reference.

## Unified build
- [x] Compile all included features into one module.
- [x] Use the same module name, PCOverlayInformation, for both ABIs.
- [x] CI matrix builds only two outputs: one ARM32 plugin and one ARM64 plugin.
- [ ] CI verification after 0.1.7 changes.
- [ ] Verify both ABI artifacts contain all included features.

## Validation notes
A successful NDK build confirms compilation only, not in-game startup safety or visual correctness. Runtime checks must be performed in the actual game. All included features ship together in the same plugin.
