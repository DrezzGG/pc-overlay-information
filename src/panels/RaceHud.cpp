#include "RaceHud.h"

#include <aml-psdk/game_sa/Events.h>
#include <aml-psdk/game_sa/engine/Sprite2d.h>
#include <aml-psdk/gta_base/Rect.h>

namespace
{
    bool g_backdropDrawn = false;

    bool IsDigit(unsigned short c)
    {
        return c >= '0' && c <= '9';
    }

    bool IsRacePosition(const GxtChar* text)
    {
        if(!text) return false;

        int leftDigits = 0;
        int rightDigits = 0;
        bool slashSeen = false;

        for(int i = 0; i < 12; ++i)
        {
            const unsigned short c = text[i].s;
            if(c == 0) break;

            if(IsDigit(c))
            {
                if(slashSeen) ++rightDigits;
                else ++leftDigits;
            }
            else if(c == '/' && !slashSeen && leftDigits > 0)
            {
                slashSeen = true;
            }
            else if(c == ' ' || c == '\t')
            {
                continue;
            }
            else
            {
                return false;
            }
        }

        return slashSeen &&
               leftDigits >= 1 && leftDigits <= 2 &&
               rightDigits >= 1 && rightDigits <= 2;
    }

    bool IsRaceTimer(const GxtChar* text)
    {
        if(!text) return false;

        int minuteDigits = 0;
        int secondDigits = 0;
        bool colonSeen = false;

        for(int i = 0; i < 12; ++i)
        {
            const unsigned short c = text[i].s;
            if(c == 0) break;

            if(IsDigit(c))
            {
                if(colonSeen) ++secondDigits;
                else ++minuteDigits;
            }
            else if(c == ':' && !colonSeen && minuteDigits > 0)
            {
                colonSeen = true;
            }
            else if(c == ' ' || c == '\t')
            {
                continue;
            }
            else
            {
                return false;
            }
        }

        return colonSeen &&
               minuteDigits >= 1 && minuteDigits <= 2 &&
               secondDigits == 2;
    }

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

bool RaceHud::ShouldStyleText(
    const GxtChar* text,
    float x,
    float y,
    float screenW,
    float screenH)
{
    if(!text || screenW <= 0.0f || screenH <= 0.0f)
        return false;

    // Strict bounds: never touch top-right health/weapon HUD or the left-side radar.
    if(x < screenW * 0.68f || x > screenW * 0.985f ||
       y < screenH * 0.67f || y > screenH * 0.96f)
        return false;

    return IsRacePosition(text) || IsRaceTimer(text);
}

void RaceHud::DrawBackdrop(float x, float y, float screenW, float screenH)
{
    if(g_backdropDrawn || screenW <= 0.0f || screenH <= 0.0f)
        return;

    g_backdropDrawn = true;

    const float sx = screenW / 640.0f;
    const float sy = screenH / 448.0f;

    DrawRect(
        x - 63.0f * sx, y - 9.0f * sy,
        x + 15.0f * sx, y + 31.0f * sy,
        CRGBA(145, 165, 190, 255));

    DrawRect(
        x - 60.0f * sx, y - 6.0f * sy,
        x + 12.0f * sx, y + 28.0f * sy,
        CRGBA(7, 10, 17, 235));
}
