#include "InfoText.h"

#include <mod/amlmod.h>
#include <mod/logger.h>

#include <aml-psdk/game_sa/engine/Font.h>
#include <aml-psdk/game_sa/engine/RsGlobal.h>

#if defined(PC_OVERLAY_ENABLE_SELECTOR) && PC_OVERLAY_ENABLE_SELECTOR
#include "SelectorMenu.h"
#endif

#if defined(PC_OVERLAY_ENABLE_RACE) && PC_OVERLAY_ENABLE_RACE
#include "RaceHud.h"
#endif

namespace
{
    bool g_renderWareAvailable = true;

    DECL_HOOKv(PCOverlay_PrintString, float x, float y, GxtChar* text)
    {
        // When Android/game rendering is suspended, preserve the original
        // game call and avoid touching CFont state or drawing custom panels.
        if(!g_renderWareAvailable)
        {
            PCOverlay_PrintString(x, y, text);
            return;
        }

        const float screenW = static_cast<float>(RsGlobal.maximumWidth);
        const float screenH = static_cast<float>(RsGlobal.maximumHeight);

#if defined(PC_OVERLAY_ENABLE_SELECTOR) && PC_OVERLAY_ENABLE_SELECTOR
        const bool isSelectorText =
            SelectorMenu::ShouldStyleText(x, y, screenW, screenH);
#else
        const bool isSelectorText = false;
#endif

#if defined(PC_OVERLAY_ENABLE_RACE) && PC_OVERLAY_ENABLE_RACE
        const bool isRaceText =
            RaceHud::ShouldStyleText(text, x, y, screenW, screenH);
#else
        const bool isRaceText = false;
#endif

        const bool isInfoText =
            !isSelectorText &&
            !isRaceText &&
            text != nullptr &&
            screenW > 0.0f && screenH > 0.0f &&
            y >= screenH * 0.62f && y <= screenH * 0.96f &&
            x >= screenW * 0.12f && x <= screenW * 0.88f;

        if(!isInfoText && !isSelectorText && !isRaceText)
        {
            PCOverlay_PrintString(x, y, text);
            return;
        }

        const CFontDetails previous = CFont::Details;

#if defined(PC_OVERLAY_ENABLE_RACE) && PC_OVERLAY_ENABLE_RACE
        if(isRaceText)
        {
            RaceHud::DrawBackdrop(x, y, screenW, screenH);
            CFont::PCSetFontStyle(FONT_GOTHIC);
            CFont::SetOrientation(ALIGN_CENTER);
            CFont::SetProportional(true);
            CFont::SetScale(0.40f * screenW / 640.0f, 0.74f * screenH / 448.0f);
            // Write the saved CFont detail directly. The PSDK SetDropColor binding
            // passes CRGBA through an ABI path that crashes on this ARM32 target.
            CFont::Details.DropColor = CRGBA(0, 0, 0, 255);
            CFont::SetDropShadowPosition(1);
            CFont::SetEdge(2);
        }
        else
#endif
        if(isSelectorText)
        {
            CFont::PCSetFontStyle(FONT_MENU);
            CFont::SetOrientation(ALIGN_LEFT);
            CFont::SetProportional(true);
            CFont::SetScale(0.31f * screenW / 640.0f, 0.59f * screenH / 448.0f);
            // Write the saved CFont detail directly. The PSDK SetDropColor binding
            // passes CRGBA through an ABI path that crashes on this ARM32 target.
            CFont::Details.DropColor = CRGBA(0, 0, 0, 255);
            CFont::SetDropShadowPosition(1);
            CFont::SetEdge(1);
        }
        else
        {
            CFont::PCSetFontStyle(FONT_SUBTITLES);
            CFont::SetOrientation(ALIGN_CENTER);
            CFont::SetProportional(true);
            CFont::SetScale(0.40f * screenW / 640.0f, 0.72f * screenH / 448.0f);
            // Write the saved CFont detail directly. The PSDK SetDropColor binding
            // passes CRGBA through an ABI path that crashes on this ARM32 target.
            CFont::Details.DropColor = CRGBA(0, 0, 0, 255);
            CFont::SetDropShadowPosition(1);
            CFont::SetEdge(2);
        }

        PCOverlay_PrintString(x, y, text);
        CFont::Details = previous;
    }
}

void InfoText::SetRenderWareAvailable(bool available)
{
    g_renderWareAvailable = available;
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

    logger->Info("InfoText: unified PC-style CFont hook installed.");
}
