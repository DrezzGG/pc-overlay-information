# Progress

## Target

AML plugin for GTA San Andreas Android:
- GTA SA 2.00 / ARM32 (armeabi-v7a)
- GTA SA 2.10 / ARM64 (arm64-v8a)

The project only restyles existing UI. It must preserve original gameplay data and behavior. No external texture assets are planned.

## Exact feature scope

1. Information text — PC-like presentation for native on-screen information text.
2. Selector menu — PC-like presentation for the existing selector list.
3. Race HUD — PC-like lower-right race position and timer.

## Explicitly excluded

- Top-right health/health-bar HUD.
- Top-right weapon icon and weapon HUD.
- Radar/minimap, markers, and radar layout.

No code should hook, draw over, reposition, or otherwise modify these elements.

## Current diagnostic build: 0.1.2 SAFE BOOT

- [x] Removed the mistakenly-added HealthHud source module.
- [x] Removed all feature hook installation calls from startup.
- [x] Excluded experimental UI-hook translation units from the NDK build.
- [x] Kept AML registration and logger only.
- [ ] Confirm GTA SA 2.00 ARM32 reaches the front-end menu using the new safe-build artifact.
- [ ] Confirm GTA SA 2.10 ARM64 reaches the front-end menu using the new safe-build artifact.

The 0.1.2 diagnostic build intentionally has no visible UI changes. It is only to confirm that the AML plugin registration/bootstrap itself is safe.

## Build validation

- [x] Earlier CI build passed ARM32 (armeabi-v7a).
- [x] Earlier CI build passed ARM64 (arm64-v8a).
- [ ] Rebuild safe mode for ARM32.
- [ ] Rebuild safe mode for ARM64.

Earlier build success only confirmed compilation. It did not prove in-game startup or rendering stability.

## Next isolated activation sequence

After safe boot is confirmed in-game:
1. Information text hook only.
2. Selector menu styling, reusing the verified text path.
3. Race HUD styling with a specific race-state guard.

Each step must boot to the game menu before the next is enabled.

## Latest update

Reported issue: GTA SA 2.00 ARM32 stays on a black screen when the plugin is installed. Added a 0.1.2 safe-bootstrap build with all game/UI hooks disabled to isolate the startup failure. Runtime confirmation is still pending.
