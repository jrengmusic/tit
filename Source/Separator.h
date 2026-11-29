#pragma once
#include <JuceHeader.h>
#include "generated/Generated.h"

class Separator : public juce::Component
{
public:
    Separator();
    ~Separator() override = default;

    void paint (juce::Graphics& g) override;

private:
    //==============================================================================
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (Separator)
};