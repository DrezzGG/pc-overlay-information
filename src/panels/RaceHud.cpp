#include "RaceHud.h"

#include <aml-psdk/game_sa/engine/Sprite2d.h>
#include <aml-psdk/gta_base/Rect.h>

namespace
{
    bool g_backdropDrawn = false;
    bool g_raceHudSeenThisFrame = false;
    bool g_raceHudSeenPreviousFrame = false;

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
            else if(c == ' ' || c == '\\t')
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
            else if(c == ' ' || c == '\\t')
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

    bool IsWord(const GxtChar* text, const char* word)
    {
        if(!text || !word) return false;

        int i = 0;
        for(; word[i] != '\\0'; ++i)
        {
            unsigned short c = text[i].s;
            if(c == 0) return false;

            if(c >= 'a' && c <= 'z')
                c = static_cast<unsigned short>(c - 'a' + 'A');

            if(c != static_cast<unsigned char>(word[i]))
                return false;
        }

        return text[i].s == 0;
    }

    bool IsRaceLabel(const GxtChar* text)
    {
        return IsWord(text, "POSITION") || IsWord(text, "TIME");
    }

    bool IsInsideRacePanel(float x, float y, float screenW, float screenH)
    {
        // Include both the left label anchor and right-aligned value anchor.
        return x >= screenW * 0.40f && x <= screenW * 0.66f &&
               y >= screenH * 0.035f && y <= screenH * 0.19f;
    }

    void DrawRect(float left, float top, float right, float bottom, const CRGBA& color)
    {
        CSprite2d::DrawRect(CRect(left, top, right, bottom), color);
    }
}

void RaceHud::BeginHudFrame()
{
    g_backdropDrawn = false;

    // Some HUD strings are submitted as separate CFont calls, and the
    // numeric value can be submitted before its label. Retain the race-panel
    // context for one frame so every row uses the same typeface.
    g_raceHudSeenPreviousFrame = g_raceHudSeenThisFrame;
    g_raceHudSeenThisFrame = false;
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

    if(!IsInsideRacePanel(x, y, screenW, screenH))
        return false;

    const bool recognizedRaceText =
        IsRacePosition(text) ||
        IsRaceTimer(text) ||
        IsRaceLabel(text);

    if(recognizedRaceText)
        g_raceHudSeenThisFrame = true;

    // Once a race label/value identifies the top-centre race panel, style
    // all text calls inside its narrow bounds. This catches separately
    // emitted right-aligned values without changing unrelated game text.
    return recognizedRaceText ||
           g_raceHudSeenThisFrame ||
           g_raceHudSeenPreviousFrame;
}

void RaceHud::DrawBackdrop(float, float, float screenW, float screenH)
{
    if(g_backdropDrawn || screenW <= 0.0f || screenH <= 0.0f)
        return;

    g_backdropDrawn = true;

    // Match the two-row race panel from the supplied 1536x728 screenshot.
    const float left = screenW * 0.428f;
    const float right = screenW * 0.624f;
    const float top = screenH * 0.050f;
    const float middle = screenH * 0.105f;
    const float bottom = screenH * 0.158f;
    const float border = screenW * (2.0f / 1536.0f);

    DrawRect(
        left, top, right, bottom,
        CRGBA(135, 148, 165, 255));

    DrawRect(
        left + border, top + border,
        right - border, bottom - border,
        CRGBA(5, 8, 14, 232));

    DrawRect(
        left + border, middle - border,
        right - border, middle + border,
        CRGBA(58, 66, 78, 220));
}
