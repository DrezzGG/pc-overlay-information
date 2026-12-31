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
    // The first HUD frame is a safer point: RenderWare and the HUD are active.
    bool g_infoTextInstallAttempted = false;
}

MYMOD(net.drezz.pc_overlay_information, PC Overlay Information, 0.1.5, DrezzGG)
NEEDGAME(com.rockstargames.gtasa)

ON_MOD_LOAD()
{
    logger->SetTag("PCOverlayInformation");
    logger->Info("PC Overlay Information 0.1.5 loading.");

    // Register one stable PSDK callback. The global CFont hook is installed
    // only after the game reaches its first actual HUD frame.
    Events::drawHudEvent.before += []()
    {
#if defined(PC_OVERLAY_ENABLE_RACE) && PC_OVERLAY_ENABLE_RACE
        RaceHud::BeginHudFrame();
#endif

        if(g_infoTextInstallAttempted)
            return;

        g_infoTextInstallAttempted = true;
        logger->Info("First HUD frame reached; installing PC-style information text.");
        InfoText::Install();
    };

    // Health/weapon HUD and radar are never hooked or modified.
    logger->Info("Startup callback registered; UI hook installation is deferred.");
}
