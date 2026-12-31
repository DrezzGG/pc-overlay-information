# Progress

## Target

AML plugin for GTA San Andreas Android:
- GTA SA 2.00 / ARM32 (armeabi-v7a)
- GTA SA 2.10 / ARM64 (arm64-v8a)

The plugin restyles existing UI only. It must preserve original gameplay data and behavior. No external texture assets are planned.

## Exact feature scope

1. Information text — PC-like presentation for native information/subtitle text.
2. Selector menu — PC-like presentation for the existing selector list.
3. Race HUD — PC-like lower-right race position and timer.

## Explicitly excluded

- Top-right health/health-bar HUD.
- Top-right weapon icon and weapon HUD.
- Radar/minimap, markers, and radar layout.

No code should hook, draw over, reposition, or otherwise modify these elements.

## Phase 0 — Safe Bootstrap 0.1.2

- [x] AML registration and logger load.
- [x] User confirmed GTA SA 2.00 ARM32 reaches the main menu.
- [x] Safe bootstrap has no UI hooks or drawing.

## Phase 1 — Information Text 0.1.3

- [x] Enable only the native CFont print hook.
- [x] Limit styling to bottom-centre information/subtitle coordinates.
- [x] Pass unrelated text through unchanged.
- [x] Save and restore the CFont state after the styled draw.
- [x] Check symbol resolution, hook result, and original function pointer.
- [x] Build ARM32 with Android NDK (CI run #latest passed; artifact uploaded).
- [x] Build ARM64 with Android NDK (CI run #latest passed; artifact uploaded).
- [ ] User test on GTA SA 2.00 ARM32: reaches menu without black screen.
- [ ] User test: information/subtitle text visibly uses PC-like style.
- [ ] Confirm no visual changes to health/weapon HUD or radar.

## Phase 2 — Selector Menu

- [ ] Enable only after Phase 1 passes in-game.
- [ ] Identify selector draw context without broad global menu hooks.
- [ ] Preserve native menu navigation and selection behavior.

## Phase 3 — Race HUD

- [ ] Enable only after Phase 2 passes.
- [ ] Identify native race position/time drawing context.
- [ ] Preserve original race values and only restyle the lower-right panel.

## Validation notes

A successful NDK build confirms compilation only. Runtime safety and visual correctness must be confirmed in the actual game. Each phase is enabled separately to isolate any regression.

## Latest update

The user confirmed the 0.1.2 safe bootstrap opens GTA SA 2.00. Started Phase 1 by enabling only bottom-centre Information Text styling. ARM32 and ARM64 NDK CI jobs passed in [run 52966086696](https://github.com/DrezzGG/pc-overlay-information/actions/runs/52966086696), and both artifacts were uploaded. Selector and Race HUD remain inactive; health/weapon HUD and radar remain untouched. Runtime test of v0.1.3 is pending.
