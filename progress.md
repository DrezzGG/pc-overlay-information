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

## Phase 2 — Selector Menu preview

- [x] Add clothes-only context guard using native CShopping price section.
- [x] Restrict styling to left-side selector text bounds.
- [x] Compile selector separately from the baseline.
- [x] Build ARM32 and ARM64 selector variants (CI run 52966748277 passed).
- [ ] User test selector variant after Phase 1 baseline is confirmed stable.
- [ ] Confirm navigation/highlight/selected item remain native.

## Phase 3 — Race HUD preview

- [x] Replace broad coordinate-only filter with strict text-pattern detection.
- [x] Detect racer position strings in the form n/n.
- [x] Detect timer strings in the form m:ss.
- [x] Restrict detection to lower-right race panel bounds.
- [x] Preserve original position and timer text values.
- [x] Build ARM32 race variant (CI run 52967464529 passed).
- [x] Build ARM64 race variant (CI run 52967464529 passed).
- [ ] Confirm detection against the in-game race screenshot.
- [ ] Confirm unrelated lower-right information is not restyled.

## Validation notes

A successful NDK build confirms compilation only. Runtime safety and visual correctness must be confirmed in the actual game. Each phase is enabled separately to isolate regressions.

## Latest update

Prepared an isolated Race HUD preview. It styles only n/n position strings or m:ss timers inside the lower-right race-panel region. All six CI jobs passed in [run 52967464529](https://github.com/DrezzGG/pc-overlay-information/actions/runs/52967464529): baseline, selector, and race variants for ARM32 and ARM64. Health/weapon HUD and radar remain untouched. Runtime visual matching is still pending.
