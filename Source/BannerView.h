/**
 * @file BannerView.h
 * @brief Splash banner component that renders the TIT logo scaled to terminal cell aspect.
 */

#pragma once
#include <JuceHeader.h>
#include "generated/Generated.h"
#include "TITModel.h"
#include "Logo.h"

/**
 * @class BannerView
 * @brief Displays the TIT cherry logo centred inside the banner pane.
 *
 * Computes square visual bounds from host terminal cell pixel dimensions so
 * the logo stays aspect-correct across both inline-image and braille renderers,
 * and caches the rasterized SVG at quantized pixel buckets to avoid per-frame
 * re-rasterization.
 */
class BannerView : public juce::Component
{
public:
    /** @brief Constructs a non-opaque, mouse-transparent banner view. */
    BannerView();

    /** @brief Destroys the banner view. */
    ~BannerView() override = default;

    /** @brief Updates the cached logo raster bucket when layout size changes. */
    void resized() override;

    /**
     * @brief Draws the cached logo image into its aspect-corrected cell rectangle.
     *
     * @param g  Graphics context supplied by the component paint pass.
     */
    void paint (juce::Graphics& g) override;

private:
    static jam::Size<float> getCellSize();
    juce::Rectangle<int> getImageBounds (jam::Size<float> cellSize) const;

    juce::Image logo;
    //==============================================================================
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (BannerView)
};