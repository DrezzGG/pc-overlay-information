#include <mod/amlmod.h>
#include <mod/logger.h>

#include "panels/InfoText.h"

MYMOD(net.drezz.pc_overlay_information, PC Overlay Information, 0.1.3, DrezzGG)
NEEDGAME(com.rockstargames.gtasa)

ON_MOD_LOAD()
{
    logger->SetTag("PCOverlayInformation");
    logger->Info("PC Overlay Information 0.1.3 loading.");

    // Phase 1 only: bottom-centre information/subtitle text.
    // Selector and race HUD remain disabled until this phase is confirmed stable.
    // Health/weapon HUD and radar are never hooked or modified.
    InfoText::Install();

    logger->Info("PC Overlay Information phase 1 initialized.");
}
