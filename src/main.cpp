#include <mod/amlmod.h>
#include <mod/logger.h>

#include <aml-psdk/game_sa/Events.h>

#include "panels/HealthHud.h"
#include "panels/InfoText.h"
#include "panels/SelectorMenu.h"
#include "panels/RaceHud.h"

MYMOD(net.drezz.pc_overlay_information, PC Overlay Information, 0.1.0, DrezzGG)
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

#if defined(AML32)
    logger->Info("Target ABI: ARM32 (GTA SA 2.00 profile expected).");
#else
    logger->Info("Target ABI: ARM64 (GTA SA 2.10 profile expected).");
#endif

    const char* appVersion = aml->GetAppVersionName();
    logger->Info("Game app version: %s", appVersion ? appVersion : "unknown");

    HealthHud::Install();
    SelectorMenu::Install();
    RaceHud::Install();
    InfoText::Install();

    logger->Info("PC Overlay Information modules initialized.");
}
