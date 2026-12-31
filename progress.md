# Progress

## Target

AML plugin for GTA San Andreas Android:
- GTA SA 2.00 / ARM32 (armeabi-v7a)
- GTA SA 2.10 / ARM64 (arm64-v8a)

The plugin restyles existing UI only. It must preserve original gameplay data and behavior. No external texture assets are planned.

## Exact feature scope

1. Information text — PC-like presentation for native information/subtitle text.
2. Selector menu — PC-like presentation for the existing clothing selector/list.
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

## Phase 1 — Information Text

- [x] Enable only the native CFont print hook.
- [x] Limit styling to bottom-centre information/subtitle coordinates.
- [x] Pass unrelated text through unchanged.
- [x] Save and restore the CFont state after the styled draw.
- [x] Check symbol resolution, hook result, and original function pointer.
- [x] ARM32 and ARM64 builds passed (CI run 52966086696).
- [ ] User runtime test on GTA SA 2.00 ARM32: reaches menu without black screen.
- [ ] User runtime test: information/subtitle text visibly uses PC-like style.
- [ ] Confirm no visual changes to health/weapon HUD or radar.

## Phase 2 — Selector Menu preview

- [x] Add clothes-only context guard using native CShopping price section ClothesPrices.
- [x] Restrict styling to the left-side clothing list; exclude the separate instruction box above it.
- [x] Compile selector separately from baseline.
- [x] ARM32 and ARM64 selector builds passed (CI run 52966981272).
- [ ] User runtime test selector variant after baseline is confirmed stable.
- [ ] Confirm clothing selector navigation, highlight, and selected item remain native.
- [ ] Confirm panel/text geometry matches the supplied selector reference.

## Phase 3 — Race HUD preview

- [x] Replace broad coordinate-only filter with strict text-pattern detection.
- [x] Detect racer position strings in the form n/n.
- [x] Detect timer strings in the form m:ss.
- [x] Restrict detection to lower-right race-panel bounds.
- [x] Preserve original position and timer text values.
- [x] ARM32 and ARM64 race builds passed (CI run 52967464529).
- [ ] User runtime test against an actual race.
- [ ] Confirm detection against the supplied race screenshot.
- [ ] Confirm unrelated lower-right information is not restyled.
- [ ] Confirm panel dimensions and placement match the supplied reference.

## Combined CI verification

- [x] Six build jobs passed in CI run 52967664964:
  - ARM32 baseline
  - ARM32 selector
  - ARM32 race
  - ARM64 baseline
  - ARM64 selector
  - ARM64 race
- [x] CI uploads six separate ABI/variant artifacts.
- [x] Selector and race are separate variants, not enabled together.
- [x] Baseline remains the lowest-risk variant for initial runtime validation.

## Validation notes

A successful NDK build confirms compilation only. Runtime safety and visual correctness must be confirmed in the actual game. Each phase is enabled separately to isolate regressions. Do not treat CI success as proof of in-game compatibility.

## Latest update

Rechecked the source and latest CI matrix. All six baseline/selector/race builds passed for ARM32 and ARM64 in run 52967664964. Refined the selector text bounds to target the clothing list and avoid the separate instruction box. This selector-bound refinement is awaiting its new CI build. No new runtime result has been reported for the v0.1.3 Information Text baseline yet, so the selector and race previews remain isolated and are not being combined or promoted to the default build. Health/weapon HUD and radar remain excluded.
