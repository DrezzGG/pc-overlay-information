#include "SelectorMenu.h"

#include <aml-psdk/game_sa/other/Shopping.h>
#include <aml-psdk/game_sa/engine/MenuSystem.h>

namespace
{
    bool IsShoppingContextActive()
    {
        const int section = CShopping::GetPricesLoaded();
        return section > NoPrices && section < NumberOfPrices;
    }

    bool IsNativeWorldMenuActive()
    {
        // Android SA has two native CMenuSystem slots. Validate the signed
        // current index before reading the active-menu array.
        const int currentMenu = static_cast<int>(CMenuSystem::CurrentMenuInUse());
        if(currentMenu < 0 || currentMenu >= 2)
            return false;

        return CMenuSystem::MenuInUse[currentMenu] != 0;
    }
}

bool SelectorMenu::ShouldStyleText(float x, float y, float screenW, float screenH)
{
    if(screenW <= 0.0f || screenH <= 0.0f)
        return false;

    // Cover every native shopping price section (clothes, barber, tattoos,
    // car mods, food, weapons, gifts, property, etc.) plus active world menus
    // such as the gym selector, not only ClothesPrices.
    if(!IsShoppingContextActive() && !IsNativeWorldMenuActive())
        return false;

    // In-world shop/activity selectors can use different panel positions.
    // Keep the check inside the interactive panel area and away from HUD edges.
    return x >= screenW * 0.02f &&
           x <= screenW * 0.94f &&
           y >= screenH * 0.12f &&
           y <= screenH * 0.94f;
}
