#pragma once
#include <JuceHeader.h>
#include "generated/Generated.h"
#include "Logo.h"

class BannerView : public juce::Component
{
public:
    BannerView();
    ~BannerView() override = default;

    void resized() override;

private:
    jam::BrailleComponent braille;

    //==============================================================================
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (BannerView)
};