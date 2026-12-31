#include "RaceHud.h"

#include <aml-psdk/game_sa/Events.h>
#include <aml-psdk/game_sa/engine/Sprite2d.h>
#include <aml-psdk/gta_base/Rect.h>

namespace
{
    bool g_backdropDrawn = false;

    void DrawRect(float left, float top, float right, float bottom, const CRGBA& color)
    {
        CSprite2d::DrawRect(CRect(left, top, right, bottom), color);
    }
}

void RaceHud::Install()
{
    Events::drawHudEvent.before += []()
    {
        g_backdropDrawn = false;
    };
}

bool RaceHud::ShouldStyleText(float x, float y, float screenW, float screenH)
{
    if(screenW <= 0.0f || screenH <= 0.0f) return false;
    return x >= screenW * 0.70f && y >= screenH * 0.70f;
}

void RaceHud::DrawBackdrop(float x, float y, float screenW, float screenH)
{
    if(g_backdropDrawn) return;
    g_backdropDrawn = true;

    const float sx = screenW / 640.0f;
    const float sy = screenH / 448.0f;

    DrawRect(x - 58.0f * sx, y - 7.0f * sy,
             x + 13.0f * sx, y + 31.0f * sy,
             CRGBA(145, 165, 190, 255));
    DrawRect(x - 55.0f * sx, y - 4.0f * sy,
             x + 10.0f * sx, y + 28.0f * sy,
             CRGBA(7, 10, 17, 235));
}
