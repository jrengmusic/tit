#include "BannerView.h"

BannerView::BannerView()
{
    setOpaque (false);
    setInterceptsMouseClicks (false, false);
    braille.setImage (getLogo());
    addAndMakeVisible (braille);
}

void BannerView::resized()
{
    const auto area { getLocalBounds() };
    const auto* style { dynamic_cast<const jam::StyleCustom*> (&getLookAndFeel()) };
    const auto padding { style != nullptr ? style->getMetric (Id::bannerPadding) : 0 };
    braille.setBounds (area.reduced (padding, padding / 2));
}