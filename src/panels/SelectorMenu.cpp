#include "SelectorMenu.h"

#include <aml-psdk/game_sa/other/Shopping.h>

bool SelectorMenu::ShouldStyleText(float x, float y, float screenW, float screenH)
{
    if(screenW <= 0.0f || screenH <= 0.0f)
        return false;

    if(CShopping::ms_priceSectionLoaded() != ClothesPrices)
        return false;

    return x >= screenW * 0.04f &&
           x <= screenW * 0.58f &&
           y >= screenH * 0.08f &&
           y <= screenH * 0.86f;
}
