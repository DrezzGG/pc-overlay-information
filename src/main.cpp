#include <mod/amlmod.h>
#include <mod/logger.h>

#include "panels/InfoText.h"

#if defined(PC_OVERLAY_ENABLE_RACE) && PC_OVERLAY_ENABLE_RACE
#include "panels/RaceHud.h"
#endif

MYMOD(net.drezz.pc_overlay_information, PC Overlay Information, 0.1.4, DrezzGG)
NEEDGAME(com.rockstargames.gtasa)

ON_MOD_LOAD()
{
    logger->SetTag("PCOverlayInformation");
    logger->Info("PC Overlay Information 0.1.4 loading.");

#if defined(PC_OVERLAY_ENABLE_RACE) && PC_OVERLAY_ENABLE_RACE
    RaceHud::Install();
    logger->Info("Race HUD preview: strict numeric position/time text classifier enabled.");
#endif

    // Base information-text feature is always enabled.
    // Selector and Race HUD are compiled only in their isolated preview variant.
    // Health/weapon HUD and radar are never hooked or modified.
    InfoText::Install();

    logger->Info("PC Overlay Information 0.1.4 initialized.");
}
