# Progress

## Target
AML plugin for GTA San Andreas Android:
- GTA SA 2.00 / ARM32 (armeabi-v7a)
- GTA SA 2.10 / ARM64 (arm64-v8a)

The plugin restyles existing UI only. It must preserve original gameplay data and behavior. No external texture assets are planned.

## Exact feature scope
1. Health information HUD in the requested PC-like style.
2. Information text in the requested PC-like style.
3. Selector menu in the requested PC-like style.
4. Race HUD in the requested PC-like style.

## Explicit exclusions
- Top-right health/health-bar HUD and weapon HUD elements.
- Radar/minimap and radar markers.

No code should hook, draw over, reposition, or otherwise modify these excluded elements.

## Phase 0 — Safe Bootstrap 0.1.2
- [x] AML registration and logger load.
- [x] User confirmed GTA SA 2.00 ARM32 reaches the main menu with the no-hook safe bootstrap.
- [x] Safe bootstrap has no UI hooks or drawing.

## Phase 1 — Information Text
- [x] Implement native CFont print hook.
- [x] Limit styling to bottom-centre information/subtitle coordinates.
- [x] Pass unrelated text through unchanged.
- [x] Save and restore the CFont state after the styled draw.
- [x] Check symbol resolution, hook result, and original function pointer.
- [x] ARM32 and ARM64 compilation previously passed.
- [ ] Runtime validation in game remains required.

## Phase 2 — Selector Menu preview
- [x] Add clothes-only context guard using native CShopping price section ClothesPrices.
- [x] Restrict styling to the left-side clothing list; exclude the separate instruction box above it.
- [x] Compile selector separately from baseline.
- [x] ARM32 and ARM64 compilation previously passed.
- [ ] User runtime test selector variant.
- [ ] Confirm clothing selector navigation, highlight, and selected item remain native.
- [ ] Confirm panel/text geometry matches the supplied selector reference.

## Phase 3 — Race HUD preview
- [x] Detect racer position strings in the form n/n.
- [x] Detect timer strings in the form m:ss.
- [x] Restrict detection to lower-right race-panel bounds.
- [x] Preserve original position and timer text values.
- [x] Keep health/weapon HUD and radar outside the detection bounds.
- [x] ARM32 and ARM64 compilation previously passed.
- [ ] User runtime test against an actual race.
- [ ] Confirm panel dimensions and placement match the supplied reference.

## Phase 4 — Startup force-close isolation (v0.1.5)
- [x] Move the CFont hook installation out of ON_MOD_LOAD.
- [x] Defer the CFont hook until the first PSDK drawHudEvent.before callback, when the HUD/rendering path is active.
- [x] Consolidate Race HUD per-frame backdrop reset into the same callback.
- [x] Avoid registering a second Race HUD drawHudEvent callback during startup.
- [ ] CI build verification for ARM32 and ARM64 after this patch.
- [ ] User runtime test: tap GTA SA and confirm it no longer force-closes.
- [ ] User runtime test: reach gameplay and confirm information text styling is applied.
- [ ] Test selector and race variants separately after baseline is stable.

### Diagnosis note
The most suspicious early-startup operation was installing the global CFont::PrintString hook immediately inside ON_MOD_LOAD. The patch defers that operation until the first HUD frame. This is a targeted mitigation, not a confirmed root-cause diagnosis: no device logcat/tombstone was available. If the app still force-closes, the next step is to collect the AML log and Android crash tombstone and isolate the exact failing callback.

## Validation notes
A successful NDK build confirms compilation only. It does not confirm startup safety or visual correctness. Runtime safety and visual correctness must be confirmed in the actual game. Test baseline first, then selector and race separately. Do not combine variants before they pass individually.

## Latest update
v0.1.5 defers CFont hook installation until the first HUD frame. The Race HUD frame state is reset from that same callback, avoiding a separate early event registration. ARM32/ARM64 CI and runtime validation are pending. No code for the excluded upper-right HUD or radar is included.
