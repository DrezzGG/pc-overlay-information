#include "HealthHud.h"

#include <algorithm>
#include <cstdio>

#include <aml-psdk/game_sa/Events.h>
#include <aml-psdk/game_sa/engine/Font.h>
#include <aml-psdk/game_sa/engine/Hud.h>
#include <aml-psdk/game_sa/engine/RsGlobal.h>
#include <aml-psdk/game_sa/engine/Sprite2d.h>
#include <aml-psdk/game_sa/entity/PlayerPed.h>
#include <aml-psdk/gta_base/Rect.h>

namespace
{
    void DrawRect(float left, float top, float right, float bottom, const CRGBA& color)
    {
        CSprite2d::DrawRect(CRect(left, top, right, bottom), color);
    }

    void DrawHealthNumber(float x, float y, const char* value, float sx, float sy)
    {
        CFont::SetOrientation(ALIGN_RIGHT);
        CFont::PCSetFontStyle(FONT_GOTHIC);
        CFont::SetProportional(true);
        CFont::SetColor(CRGBA(255, 255, 255, 255));
        CFont::SetDropColor(CRGBA(0, 0, 0, 255));
        CFont::SetDropShadowPosition(1);
        CFont::SetEdge(1);
        CFont::SetScale(0.34f * sx, 0.62f * sy);
        CFont::PrintString(x, y, value);
        CFont::RenderFontBuffer();
    }
}

void HealthHud::Install()
{
    Events::drawHudEvent.after += []()
    {
        if(!CHud::m_Wants_To_Draw_Hud) return;

        CPlayerPed* player = FindPlayerPed(-1);
        if(!player) return;

        const float screenW = static_cast<float>(RsGlobal.maximumWidth);
        const float screenH = static_cast<float>(RsGlobal.maximumHeight);
        if(screenW <= 0.0f || screenH <= 0.0f) return;

        const float sx = screenW / 640.0f;
        const float sy = screenH / 448.0f;
        const float barW = 126.0f * sx;
        const float barH = 7.0f * sy;
        const float right = screenW - 16.0f * sx;
        const float left = right - barW;
        const float top = 72.0f * sy;

        const float health = std::max(0.0f, player->GetHealth());
        const float maxHealth = std::max(1.0f, player->GetMaxHealth());
        const float healthRatio = std::max(0.0f, std::min(1.0f, health / maxHealth));
        const float armour = std::max(0.0f, std::min(100.0f, player->m_fArmour));
        const float armourRatio = armour / 100.0f;

        // Dark backing hides the mobile-style strip beneath this PC-like pair of bars.
        DrawRect(left - 3.0f * sx, top - 13.0f * sy,
                 right + 3.0f * sx, top + barH * 2.0f + 7.0f * sy,
                 CRGBA(0, 0, 0, 220));

        DrawRect(left, top, right, top + barH, CRGBA(24, 24, 24, 255));
        DrawRect(left + sx, top + sy,
                 left + sx + (barW - 2.0f * sx) * healthRatio,
                 top + barH - sy, CRGBA(190, 24, 29, 255));

        const float armourTop = top + barH + 3.0f * sy;
        DrawRect(left, armourTop, right, armourTop + barH, CRGBA(24, 24, 24, 255));
        DrawRect(left + sx, armourTop + sy,
                 left + sx + (barW - 2.0f * sx) * armourRatio,
                 armourTop + barH - sy, CRGBA(180, 190, 200, 255));

        char healthText[12];
        std::snprintf(healthText, sizeof(healthText), "%03.0f", health);
        DrawHealthNumber(right, top - 11.0f * sy, healthText, sx, sy);
    };
}
