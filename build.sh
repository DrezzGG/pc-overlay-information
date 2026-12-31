#!/usr/bin/env sh
set -e

NDK_DIR="$ANDROID_NDK_HOME"
if [ -z "$NDK_DIR" ]; then
    NDK_DIR="$NDK_HOME"
fi
if [ -z "$NDK_DIR" ]; then
    echo "Set ANDROID_NDK_HOME or NDK_HOME to your Android NDK directory." >&2
    exit 1
fi

"$NDK_DIR/ndk-build" \
    NDK_PROJECT_PATH=. \
    APP_BUILD_SCRIPT=./Android.mk \
    NDK_APPLICATION_MK=./Application.mk \
    NDK_DEBUG=0
