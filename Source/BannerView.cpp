#include "BannerView.h"

BannerView::BannerView()
{
    setOpaque (false);
    setInterceptsMouseClicks (false, false);
}

std::pair<juce::Rectangle<int>, float> BannerView::getImageBounds() const
{
    static constexpr float defaultCellWidth { 1.0f };
    static constexpr float defaultCellHeight { 2.0f };

    const auto area { getLocalBounds() };
    const auto* style { dynamic_cast<const jam::StyleCustom*> (&getLookAndFeel()) };
    const auto padding { style != nullptr ? style->getMetric (Id::bannerPadding) : 0 };
    const auto target { area.reduced (padding, padding / 2) };

    if (not target.isEmpty())
    {
        const auto terminal { TITModel::getInstance()->state.getChildWithName (jam::Format::toType (Id::terminal)) };
        const auto winsize { jam::TerminalWinsize::unpack (static_cast<juce::int64> (terminal.getProperty (Id::winsize))) };
        const auto hasPixels { winsize.cols > 0 and winsize.rows > 0 and winsize.pixelWidth > 0 and winsize.pixelHeight > 0 };
        const auto cellWidth { hasPixels ? static_cast<float> (winsize.pixelWidth) / static_cast<float> (winsize.cols) : defaultCellWidth };
        const auto cellHeight { hasPixels ? static_cast<float> (winsize.pixelHeight) / static_cast<float> (winsize.rows) : defaultCellHeight };
        const auto sidePixels { juce::jmin (static_cast<float> (target.getWidth()) * cellWidth,
                                            static_cast<float> (target.getHeight()) * cellHeight) };
        const auto destCols { juce::jlimit (1, target.getWidth(), juce::roundToInt (sidePixels / cellWidth)) };
        const auto destRows { juce::jlimit (1, target.getHeight(), juce::roundToInt (sidePixels / cellHeight)) };

        return { target.withSizeKeepingCentre (destCols, destRows), sidePixels };
    }

    return { {}, 0.0f };
}

void BannerView::resized()
{
    static constexpr int smallRasterSize { 256 };
    static constexpr int largeRasterSize { 512 };

    const auto [bounds, sidePixels] { getImageBounds() };

    if (not bounds.isEmpty())
    {
        const auto rasterSize { sidePixels > static_cast<float> (smallRasterSize) ? largeRasterSize : smallRasterSize };

        if (not logo.isValid() or logo.getWidth() != rasterSize)
            logo = getLogo (rasterSize, rasterSize);
    }
}

void BannerView::paint (juce::Graphics& g)
{
    const auto [bounds, sidePixels] { getImageBounds() };

    if (logo.isValid() and not bounds.isEmpty())
        g.drawImage (logo, bounds.toFloat());
}