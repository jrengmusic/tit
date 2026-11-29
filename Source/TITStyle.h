#pragma once
#include <JuceHeader.h>
#include "generated/Generated.h"

class TITStyle : public jam::StyleTerminal
{
public:
    explicit TITStyle (juce::ValueTree stateToUse);
    ~TITStyle() override = default;

    void drawLabel (juce::Graphics& g, juce::Label& label) override;

private:
    juce::ValueTree state;

    //==============================================================================
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (TITStyle)
};