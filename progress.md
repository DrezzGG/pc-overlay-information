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
- [x] Build ARM32 and ARM64 with NDK (CI run 52966086696 passed).
- [ ] User test on GTA SA 2.00 ARM32: reaches menu without black screen.
- [ ] User test: information/subtitle text visibly uses PC-like style.
- [ ] Confirm no visual changes to health/weapon HUD or radar.

## Phase 2 — Selector Menu (optional preview)

- [x] Add clothes-only context guard using native CShopping price section.
- [x] Restrict styling to left-side selector text bounds.
- [x] Make selector opt-in at compile time; default build keeps it off.
- [x] Build ARM32 selector preview (CI run 52966748277 passed).
- [x] Build ARM64 selector preview (CI run 52966748277 passed).
- [ ] User test selector preview after Phase 1 baseline is confirmed stable.
- [ ] Confirm navigation/highlight/selected item remain native.

## Phase 3 — Race HUD

- [ ] Find a race-specific native drawing/state context.
- [ ] Replace the old coordinate-only lower-right classifier.
- [ ] Preserve original position and timer values.
- [ ] Enable only after Phase 2 selector behavior is confirmed.

## Validation notes

A successful NDK build confirms compilation only. Runtime safety and visual correctness must be confirmed in the actual game. Each phase is enabled separately to isolate regressions.

## Latest update

Prepared an opt-in clothing selector preview. All four CI variants passed in [run 52966748277](https://github.com/DrezzGG/pc-overlay-information/actions/runs/52966748277): ARM32/ARM64 with selector disabled and enabled. The default artifact still contains Information Text only; selector preview artifacts use PC_OVERLAY_ENABLE_SELECTOR=1. Race HUD remains disabled because a coordinate-only classifier can accidentally restyle unrelated UI. Health/weapon HUD and radar remain untouched.
