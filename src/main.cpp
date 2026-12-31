#include <mod/amlmod.h>
#include <mod/logger.h>

MYMOD(net.drezz.pc_overlay_information, PC Overlay Information, 0.1.2, DrezzGG)
NEEDGAME(com.rockstargames.gtasa)

ON_MOD_LOAD()
{
    logger->SetTag("PCOverlayInformation");

    // Safe boot: deliberately do not install UI hooks during startup.
    // The previous build could stall before the front-end menu on GTA SA 2.00.
    // Re-enable each feature only after its hook has been isolated and tested.
    logger->Info("PC Overlay Information 0.1.2 loaded in SAFE BOOT mode.");
    logger->Info("No health/weapon HUD, radar, CFont, selector, or race hooks are active.");
}
