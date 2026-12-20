#include "Logo.h"

jam::Image getLogo (int width, int height)
{
    const auto graphics { jam::Svg::getAttributedGraphics (BinaryData::getString (files::titLogo)) };
    EXPECT (not graphics.bounds.isEmpty());
    const auto bounds { graphics.bounds.getSmallestIntegerContainer() };
    const auto targetWidth { width > 0 ? width : bounds.getWidth() };
    const auto targetHeight { height > 0 ? height : bounds.getHeight() };
    jam::Image logo { jam::Image::ARGB, targetWidth, targetHeight, true, jam::SoftwareImageType {} };

    const auto context { jam::CpuGraphicsEngine::createContext (logo) };
    EXPECT (context != nullptr);
    jam::Graphics g { *context };
    const auto transform { jam::RectanglePlacement { jam::RectanglePlacement::centred }.getTransformToFit (graphics.bounds, logo.getBounds().toFloat()) };
    graphics.paint (g, {}, transform);

    return logo;
}