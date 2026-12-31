#include <mod/amlmod.h>
#include <mod/logger.h>

#include <aml-psdk/game_sa/Events.h>

#include "panels/InfoText.h"

#if defined(PC_OVERLAY_ENABLE_RACE) && PC_OVERLAY_ENABLE_RACE
#include "panels/RaceHud.h"
#endif

namespace
{
    // Do not patch CFont while the game is still in its startup/loading path.
    bool g_infoTextInstallAttempted = false;
}

MYMOD(net.drezz.pc_overlay_information, PC Overlay Information, 0.1.9, DrezzGG)
NEEDGAME(com.rockstargames.gtasa)

ON_MOD_LOAD()
{
    logger->SetTag("PCOverlayInformation");
    logger->Info("PC Overlay Information 0.1.9 loading.");

    // Suspend styling while the RenderWare device is being shut down or
    // the game timer enters pause. The original CFont function still runs.
    Events::shutdownRwEvent.before += []()
    {
        InfoText::SetRenderWareAvailable(false);
        logger->Info("RenderWare shutdown: custom text styling suspended.");
    };

    Events::initRwEvent += []()
    {
        InfoText::SetRenderWareAvailable(true);
        logger->Info("RenderWare initialized: custom text styling resumed.");
    };

    Events::userPauseEvent += []()
    {
        InfoText::SetRenderWareAvailable(false);
    };

    Events::userResumeEvent += []()
    {
        InfoText::SetRenderWareAvailable(true);
    };

    // The first real HUD frame marks rendering as available and installs
    // the global CFont hook only once.
    Events::drawHudEvent.before += []()
    {
        InfoText::SetRenderWareAvailable(true);

#if defined(PC_OVERLAY_ENABLE_RACE) && PC_OVERLAY_ENABLE_RACE
        RaceHud::BeginHudFrame();
#endif

        if(g_infoTextInstallAttempted)
            return;

        g_infoTextInstallAttempted = true;
        logger->Info("First HUD frame reached; installing PC-style information text.");
        InfoText::Install();
    };

    // Upper-right health/weapon HUD and radar are deliberately untouched.
    logger->Info("Unified UI plugin initialized; all features remain in one module.");
}

ON_GAME_CRASH()
{
    logger->Error(
        "Game crash reported: library=%s signal=%d code=%d base=0x%llx context=%p",
        library ? library : "unknown",
        sig,
        code,
        static_cast<unsigned long long>(libaddr),
        static_cast<void*>(mcontext));
}
