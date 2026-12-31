#include "InfoText.h"

#include <mod/amlmod.h>
#include <mod/logger.h>

#include <aml-psdk/game_sa/engine/Font.h>
#include <aml-psdk/game_sa/engine/RsGlobal.h>

namespace
{
    DECL_HOOKv(PCOverlay_PrintString, float x, float y, GxtChar* text)
    {
        // Only the bottom-centre information/subtitle text is restyled.
        // All other text is passed to the game's original function unchanged.
        const float screenW = static_cast<float>(RsGlobal.maximumWidth);
        const float screenH = static_cast<float>(RsGlobal.maximumHeight);

        const bool isInfoText =
            text != nullptr &&
            screenW > 0.0f && screenH > 0.0f &&
            y >= screenH * 0.62f && y <= screenH * 0.96f &&
            x >= screenW * 0.12f && x <= screenW * 0.88f;

        if(!isInfoText)
        {
            PCOverlay_PrintString(x, y, text);
            return;
        }

        // Save the complete native font state and restore it after drawing.
        const CFontDetails previous = CFont::Details;

        CFont::PCSetFontStyle(FONT_SUBTITLES);
        CFont::SetOrientation(ALIGN_CENTER);
        CFont::SetProportional(true);
        CFont::SetScale(0.40f * screenW / 640.0f, 0.72f * screenH / 448.0f);
        CFont::SetDropColor(CRGBA(0, 0, 0, 255));
        CFont::SetDropShadowPosition(1);
        CFont::SetEdge(2);

        PCOverlay_PrintString(x, y, text);

        CFont::Details = previous;
    }
}

void InfoText::Install()
{
    const uintptr_t gameBase = aml->GetLib("libGTASA.so");
    if(!gameBase)
    {
        logger->Error("InfoText: libGTASA.so is unavailable; hook skipped.");
        return;
    }

    const uintptr_t printString = aml->GetSym(gameBase, "_ZN5CFont11PrintStringEffPt");
    if(!printString)
    {
        logger->Error("InfoText: CFont::PrintString symbol unavailable; hook skipped.");
        return;
    }

    if(!HOOK(PCOverlay_PrintString, printString) || !PCOverlay_PrintString)
    {
        logger->Error("InfoText: CFont hook installation failed; feature left disabled.");
        return;
    }

    logger->Info("InfoText: bottom-centre text styling hook installed.");
}
