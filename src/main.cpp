#include <mod/amlmod.h>
#include <mod/logger.h>

#include "panels/InfoText.h"
#include "panels/SelectorMenu.h"
#include "panels/RaceHud.h"

MYMOD(net.drezz.pc_overlay_information, PC Overlay Information, 0.1.1, DrezzGG)
NEEDGAME(com.rockstargames.gtasa)

ON_MOD_LOAD()
{
    logger->SetTag("PCOverlayInformation");

    const uintptr_t gameBase = aml->GetLib("libGTASA.so");
    if(!gameBase)
    {
        logger->Error("libGTASA.so was not found. UI hooks will not be installed.");
        return;
    }

    if(sizeof(void*) == 4)
        logger->Info("Target ABI: ARM32 (GTA SA 2.00 profile expected).");
    else
        logger->Info("Target ABI: ARM64 (GTA SA 2.10 profile expected).");

    const char* appVersion = aml->GetAppVersionName();
    logger->Info("Game app version: %s", appVersion ? appVersion : "unknown");

    // Intentionally limited to the three requested UI groups.
    // Health/weapon HUD and radar are left completely untouched.
    SelectorMenu::Install();
    RaceHud::Install();
    InfoText::Install();

    logger->Info("PC Overlay Information initialized (information text, selector, race HUD only).");
}
