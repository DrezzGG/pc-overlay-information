$ErrorActionPreference = "Stop"

$Ndk = $env:ANDROID_NDK_HOME
if (-not $Ndk) { $Ndk = $env:NDK_HOME }
if (-not $Ndk) { throw "Set ANDROID_NDK_HOME or NDK_HOME to your Android NDK directory." }

$NdkBuild = Join-Path $Ndk "ndk-build.cmd"
if (-not (Test-Path $NdkBuild)) { $NdkBuild = Join-Path $Ndk "ndk-build" }

& $NdkBuild NDK_PROJECT_PATH=. APP_BUILD_SCRIPT=./Android.mk NDK_APPLICATION_MK=./Application.mk NDK_DEBUG=0
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
