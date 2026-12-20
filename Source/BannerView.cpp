#include "BannerView.h"

BannerView::BannerView()
{
    setOpaque (false);
    setInterceptsMouseClicks (false, false);
}

jam::Point<float> BannerView::getCellSize()
{
    static constexpr float defaultCellWidth { 1.0f };
    static constexpr float defaultCellHeight { 2.0f };

    const auto terminal { TITModel::getInstance()->getProperties().getChildWithName (jam::Identifier::toType (Id::terminal)) };
    const auto winsize { jam::TerminalWinsize::unpack (jam::PropertyConvert::toInt64 (terminal.getProperty (Id::winsize))) };
    const auto hasPixels { winsize.cols > 0 and winsize.rows > 0 and winsize.pixelWidth > 0 and winsize.pixelHeight > 0 };

    return { hasPixels ? static_cast<float> (winsize.pixelWidth) / static_cast<float> (winsize.cols) : defaultCellWidth,
             hasPixels ? static_cast<float> (winsize.pixelHeight) / static_cast<float> (winsize.rows) : defaultCellHeight };
}

jam::Rectangle<int> BannerView::getImageBounds (jam::Point<float> cellSize) const
{
    const auto& style { getStyle() };
    const auto padding { style.getMetric<int> (Id::bannerPadding) };
    const auto target { getLocalBounds().reduced (padding, padding / 2) };

    if (not target.isEmpty())
    {
        const auto [cellWidth, cellHeight] { cellSize };
        const auto sidePixels { std::min (static_cast<float> (target.getWidth()) * cellWidth,
                                            static_cast<float> (target.getHeight()) * cellHeight) };
        const auto destCols { jam::clip (jam::toInt (sidePixels / cellWidth), 1, target.getWidth()) };
        const auto destRows { jam::clip (jam::toInt (sidePixels / cellHeight), 1, target.getHeight()) };

        return target.withSizeKeepingCentre (destCols, destRows);
    }

    return {};
}

void BannerView::resized()
{
    const auto cellSize { getCellSize() };
    const auto bounds { getImageBounds (cellSize) };

    if (not bounds.isEmpty())
    {
        const auto& style { getStyle() };
        const auto smallRasterSize { style.getMetric<int> (Id::bannerSmallRasterSize) };
        const auto largeRasterSize { style.getMetric<int> (Id::bannerLargeRasterSize) };
        const auto [cellWidth, cellHeight] { cellSize };
        const auto sidePixels { static_cast<float> (bounds.getWidth()) * cellWidth };
        const auto rasterSize { sidePixels > static_cast<float> (smallRasterSize) ? largeRasterSize : smallRasterSize };

        if (not logo.isValid() or logo.getWidth() != rasterSize)
            logo = getLogo (rasterSize, rasterSize);
    }
}

void BannerView::paint (jam::Graphics& g)
{
    const auto bounds { getImageBounds (getCellSize()) };

    if (logo.isValid() and not bounds.isEmpty())
        g.drawImage (logo, bounds.toFloat());
}
