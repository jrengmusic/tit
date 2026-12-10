#include "Logo.h"

juce::Image getLogo (int width, int height)
{
    const auto drawable { jam::Svg::getDrawable (BinaryData::getString (files::titLogo).c_str()) };
    assert (drawable != nullptr and "getLogo: the logo SVG parses into a drawable");
    const auto bounds { drawable->getDrawableBounds().getSmallestIntegerContainer() };
    const auto targetWidth { width > 0 ? width : bounds.getWidth() };
    const auto targetHeight { height > 0 ? height : bounds.getHeight() };
    juce::Image logo { juce::Image::ARGB, targetWidth, targetHeight, true, juce::SoftwareImageType() };

    juce::Graphics g { logo };
    drawable->drawWithin (g, logo.getBounds().toFloat(), juce::RectanglePlacement::centred, 1.0f);

    return logo;
}