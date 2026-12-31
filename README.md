# PC Overlay Information

Native AML plugin for GTA San Andreas Android. It restyles four existing game UI elements into a PC-like presentation while preserving the game's original gameplay state and information.

## Exact feature scope

1. Health information HUD — PC-like health and armour bars, driven by the live player values.
2. Information text — PC-like typography, outline and shadow for native on-screen information text.
3. Selector menu — PC-like typography for the existing clothes selector/list.
4. Race HUD — PC-like lower-right position/time presentation, keeping the game's native race values.

No external texture pack or replacement UI images are required. The implementation uses the game's built-in font and RenderWare rectangle/sprite drawing functions.

## Targets

- GTA SA 2.00 / ARM32 (armeabi-v7a)
- GTA SA 2.10 / ARM64 (arm64-v8a)

The official AML Plugin SDK provides BYBIT profiles for these versions. The PSDK is included as a pinned Git submodule, alongside the official AML repository.

## Clone

    git clone --recurse-submodules https://github.com/DrezzGG/pc-overlay-information.git
    cd pc-overlay-information

## Build

Install Android NDK r26 or newer, then set ANDROID_NDK_HOME.

Linux/macOS:

    export ANDROID_NDK_HOME=/path/to/android-ndk
    sh build.sh

Windows PowerShell:

    $env:ANDROID_NDK_HOME = "C:\path\to\android-ndk"
    .\build.ps1

## Status

This is the initial native implementation scaffold. The four feature modules and dual-ABI build setup are committed, but an NDK build and runtime tests on both game versions are still required before calling it release-ready. See progress.md.
