#include "SelectorMenu.h"

#include <aml-psdk/game_sa/other/Shopping.h>

namespace
{
    bool IsShoppingContextActive()
    {
        // Use only the supported shopping state accessor. Do not inspect
        // CMenuSystem::MenuInUse directly: its ABI-specific global storage
        // is not safe to probe from the global CFont hook on every text draw.
        const int section = CShopping::GetPricesLoaded();
        return section > NoPrices && section < NumberOfPrices;
    }
}

bool SelectorMenu::ShouldStyleText(float x, float y, float screenW, float screenH)
{
    if(screenW <= 0.0f || screenH <= 0.0f)
        return false;

    // Keep the selector styling limited to confirmed shopping contexts.
    // Gym/world-menu detection is intentionally disabled until a safe,
    // ABI-verified state source is available.
    if(!IsShoppingContextActive())
        return false;

    return x >= screenW * 0.02f &&
           x <= screenW * 0.94f &&
           y >= screenH * 0.12f &&
           y <= screenH * 0.94f;
}
