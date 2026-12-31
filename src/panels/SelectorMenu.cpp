#include "SelectorMenu.h"

#include <aml-psdk/game_sa/other/Shopping.h>

void SelectorMenu::Install()
{
    // Existing clothes selector drawing is left intact.
    // The shared native CFont hook applies PC-like typography in this context.
}

bool SelectorMenu::ShouldStyleText(float x, float y, float screenW, float screenH)
{
    if(screenW <= 0.0f || screenH <= 0.0f) return false;
    if(CShopping::ms_priceSectionLoaded != ClothesPrices) return false;

    return x < screenW * 0.58f
        && y > screenH * 0.08f
        && y < screenH * 0.86f;
}
