#include "SelectorMenu.h"

#include <aml-psdk/game_sa/other/Shopping.h>

bool SelectorMenu::ShouldStyleText(float x, float y, float screenW, float screenH)
{
    if(screenW <= 0.0f || screenH <= 0.0f)
        return false;

    // The clothes selector is only active while the native clothes price
    // section is loaded. This prevents styling ordinary front-end/game text.
    if(CShopping::GetPricesLoaded() != ClothesPrices)
        return false;

    // Match the left-side clothing list shown in the reference screenshot.
    // Exclude the separate help/instruction box above the list.
    return x >= screenW * 0.04f &&
           x <= screenW * 0.25f &&
           y >= screenH * 0.28f &&
           y <= screenH * 0.75f;
}
