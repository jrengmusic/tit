#pragma once
#include <JuceHeader.h>
#include "generated/Generated.h"

class TextView : public juce::Component
{
public:
    TextView();
    ~TextView() override = default;

    void resized() override;
    void focusGained (FocusChangeType cause) override;

    void setText (const juce::String& text);

private:
    jam::TextEditor editor;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (TextView)
};
