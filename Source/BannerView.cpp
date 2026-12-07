#include "BannerView.h"

BannerView::BannerView()
{
    setOpaque (false);
    setInterceptsMouseClicks (false, false);
}

jam::Size<float> BannerView::getCellSize()
{
    static constexpr float defaultCellWidth { 1.0f };
    static constexpr float defaultCellHeight { 2.0f };

    const auto terminal { TITModel::getInstance()->state.getChildWithName (jam::Identifier::toType (Id::terminal).toJuceIdentifier()) };
    const auto winsize { jam::TerminalWinsize::unpack (static_cast<juce::int64> (terminal.getProperty (Id::winsize.toJuceIdentifier()))) };
    const auto hasPixels { winsize.cols > 0 and winsize.rows > 0 and winsize.pixelWidth > 0 and winsize.pixelHeight > 0 };

    return { hasPixels ? static_cast<float> (winsize.pixelWidth) / static_cast<float> (winsize.cols) : defaultCellWidth,
             hasPixels ? static_cast<float> (winsize.pixelHeight) / static_cast<float> (winsize.rows) : defaultCellHeight };
}

juce::Rectangle<int> BannerView::getImageBounds (jam::Size<float> cellSize) const
{
    const auto& style { static_cast<const jam::StyleCustom&> (getLookAndFeel()) };
    const auto padding { style.getMetric<int> (Id::bannerPadding) };
    const auto target { getLocalBounds().reduced (padding, padding / 2) };

    if (not target.isEmpty())
    {
        const auto [cellWidth, cellHeight] { cellSize };
        const auto sidePixels { juce::jmin (static_cast<float> (target.getWidth()) * cellWidth,
                                            static_cast<float> (target.getHeight()) * cellHeight) };
        const auto destCols { juce::jlimit (1, target.getWidth(), juce::roundToInt (sidePixels / cellWidth)) };
        const auto destRows { juce::jlimit (1, target.getHeight(), juce::roundToInt (sidePixels / cellHeight)) };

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
        const auto& style { static_cast<const jam::StyleCustom&> (getLookAndFeel()) };
        const auto smallRasterSize { style.getMetric<int> (Id::bannerSmallRasterSize) };
        const auto largeRasterSize { style.getMetric<int> (Id::bannerLargeRasterSize) };
        const auto [cellWidth, cellHeight] { cellSize };
        const auto sidePixels { static_cast<float> (bounds.getWidth()) * cellWidth };
        const auto rasterSize { sidePixels > static_cast<float> (smallRasterSize) ? largeRasterSize : smallRasterSize };

        juce::ignoreUnused (cellHeight);

        if (not logo.isValid() or logo.getWidth() != rasterSize)
            logo = getLogo (rasterSize, rasterSize);
    }
}

void BannerView::paint (juce::Graphics& g)
{
    const auto bounds { getImageBounds (getCellSize()) };

    if (logo.isValid() and not bounds.isEmpty())
        g.drawImage (logo, bounds.toFloat());
}
