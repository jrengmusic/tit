#include "Logo.h"

juce::Image getLogo()
{
    const auto drawable { jam::Svg::getDrawable (BinaryData::getString (files::titcLogo).toRawUTF8()) };
    const auto bounds { drawable->getDrawableBounds().getSmallestIntegerContainer() };
    juce::Image logo { juce::Image::ARGB, bounds.getWidth(), bounds.getHeight(), true, juce::SoftwareImageType() };

    juce::Graphics g { logo };
    drawable->drawWithin (g, logo.getBounds().toFloat(), juce::RectanglePlacement::centred, 1.0f);

    return logo;
}
