#!/usr/bin/env sh
set -eu

if [ -z "$ANDROID_NDK_HOME" ]; then
    if [ -n "$NDK_HOME" ]; then
        ANDROID_NDK_HOME="$NDK_HOME"
    else
        echo "Set ANDROID_NDK_HOME or NDK_HOME to your Android NDK directory." >&2
        exit 1
    fi
fi

"$ANDROID_NDK_HOME/ndk-build" \
    NDK_PROJECT_PATH=. \
    APP_BUILD_SCRIPT=./Android.mk \
    NDK_APPLICATION_MK=./Application.mk \
    NDK_DEBUG=0
