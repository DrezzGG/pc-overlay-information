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

    // The font state belongs to the game globally. Keep every plugin style
    // override scoped to one recognized mod UI string, then restore the
    // exact game state before returning to any other game/menu draw call.
    struct ScopedModFontState
    {
        CFontDetails saved;

        ScopedModFontState() : saved(CFont::Details) {}
        ~ScopedModFontState()
        {
            CFont::Details = saved;
        }

        ScopedModFontState(const ScopedModFontState&) = delete;
        ScopedModFontState& operator=(const ScopedModFontState&) = delete;
    };

    void ApplyModShadow()
    {
        // Avoid SetDropColor(): its CRGBA argument binding caused an ARM32
        // crash on the tested GTA SA 2.00 build.
        CFont::Details.DropColor = CRGBA(0, 0, 0, 255);
        CFont::SetDropShadowPosition(1);
        CFont::SetEdge(1);
    }

    DECL_HOOKv(PCOverlay_PrintString, float x, float y, GxtChar* text)
    {
        if(!g_renderWareAvailable)
        {
            PCOverlay_PrintString(x, y, text);
            return;
        }

        const float screenW = static_cast<float>(RsGlobal.maximumWidth);
        const float screenH = static_cast<float>(RsGlobal.maximumHeight);

#if defined(PC_OVERLAY_ENABLE_RACE) && PC_OVERLAY_ENABLE_RACE
        const bool isRaceText =
            RaceHud::ShouldStyleText(text, x, y, screenW, screenH);
#else
        const bool isRaceText = false;
#endif

#if defined(PC_OVERLAY_ENABLE_SELECTOR) && PC_OVERLAY_ENABLE_SELECTOR
        const bool isSelectorText =
            !isRaceText &&
            SelectorMenu::ShouldStyleText(x, y, screenW, screenH);
#else
        const bool isSelectorText = false;
#endif

        // Never infer ownership from generic bottom-screen coordinates.
        // Mission subtitles, phone/menu text, help text and other native
        // game strings must retain the game's own font and metrics.
        if(!isSelectorText && !isRaceText)
        {
            PCOverlay_PrintString(x, y, text);
            return;
        }

        ScopedModFontState scopedFont;

#if defined(PC_OVERLAY_ENABLE_RACE) && PC_OVERLAY_ENABLE_RACE
        if(isRaceText)
        {
            RaceHud::DrawBackdrop(x, y, screenW, screenH);
            // Use the regular UI face; FONT_GOTHIC is the blackletter face shown in the bug screenshot.
            CFont::PCSetFontStyle(FONT_MENU);
            CFont::SetProportional(true);
            CFont::SetScale(0.40f * screenW / 640.0f, 0.74f * screenH / 448.0f);
            ApplyModShadow();
        }
        else
#endif
        {
            CFont::PCSetFontStyle(FONT_MENU);
            CFont::SetProportional(true);
            CFont::SetScale(0.31f * screenW / 640.0f, 0.59f * screenH / 448.0f);
            ApplyModShadow();
        }

        PCOverlay_PrintString(x, y, text);
        // scopedFont restores CFont::Details here. All unrelated game and
        // menu text continues through the original function unchanged.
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

    logger->Info("InfoText: scoped PC-style font hook installed; native game text is preserved.");
}
