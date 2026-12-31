#pragma once

#include <aml-psdk/gta_base/GxtChar.h>

namespace RaceHud
{
    void BeginHudFrame();
    bool ShouldStyleText(const GxtChar* text, float x, float y, float screenW, float screenH);
    void DrawBackdrop(float x, float y, float screenW, float screenH);
}
