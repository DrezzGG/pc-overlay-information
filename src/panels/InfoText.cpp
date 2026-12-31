#include "InfoText.h"

#include <mod/amlmod.h>
#include <mod/logger.h>

#include <aml-psdk/game_sa/engine/Font.h>
#include <aml-psdk/game_sa/engine/RsGlobal.h>

#include "SelectorMenu.h"
#include "RaceHud.h"

namespace
{
    DECL_HOOKv(PCOverlay_PrintString, float x, float y, GxtChar* text)
    {
        const float screenW = static_cast<float>(RsGlobal.maximumWidth);
        const float screenH = static_cast<float>(RsGlobal.maximumHeight);

        const bool selectorText = SelectorMenu::ShouldStyleText(x, y, screenW, screenH);
        const bool raceText = !selectorText && RaceHud::ShouldStyleText(x, y, screenW, screenH);
        const bool infoText = !selectorText && !raceText
            && screenW > 0.0f && screenH > 0.0f
            && y > screenH * 0.66f
            && x > screenW * 0.22f && x < screenW * 0.78f;

        if(!selectorText && !raceText && !infoText)
        {
            PCOverlay_PrintString(x, y, text);
            return;
        }

        // "Details" is an object-like accessor macro in the PSDK.
        const CFontDetails previous = CFont::Details;

        if(selectorText)
        {
            CFont::PCSetFontStyle(FONT_MENU);
            CFont::SetScale(0.31f * screenW / 640.0f, 0.59f * screenH / 448.0f);
            CFont::SetEdge(1);
            CFont::SetDropShadowPosition(1);
            CFont::SetProportional(true);
        }
        else if(raceText)
        {
            RaceHud::DrawBackdrop(x, y, screenW, screenH);
            CFont::PCSetFontStyle(FONT_GOTHIC);
            CFont::SetScale(0.40f * screenW / 640.0f, 0.74f * screenH / 448.0f);
            CFont::SetEdge(2);
            CFont::SetDropShadowPosition(1);
            CFont::SetProportional(true);
        }
        else
        {
            CFont::PCSetFontStyle(FONT_SUBTITLES);
            CFont::SetScale(0.40f * screenW / 640.0f, 0.72f * screenH / 448.0f);
            CFont::SetEdge(2);
            CFont::SetDropShadowPosition(1);
            CFont::SetProportional(true);
        }

        PCOverlay_PrintString(x, y, text);
        CFont::Details = previous;
    }
}

void InfoText::Install()
{
    const uintptr_t gameBase = aml->GetLib("libGTASA.so");
    if(!gameBase)
    {
        logger->Error("InfoText: libGTASA.so is unavailable.");
        return;
    }

    const uintptr_t printString = aml->GetSym(gameBase, "_ZN5CFont11PrintStringEffPt");
    if(!printString)
    {
        logger->Error("InfoText: CFont::PrintString symbol not found; text styling skipped.");
        return;
    }

    HOOK(PCOverlay_PrintString, printString);
    logger->Info("InfoText: native CFont hook installed.");
}
