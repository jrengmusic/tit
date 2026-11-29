#pragma once
#include <JuceHeader.h>
#include "generated/Generated.h"

class InputView : public juce::Component
{
public:
    InputView();
    ~InputView() override = default;

    void resized() override;
    void focusGained (FocusChangeType cause) override;

    void setDocument (const juce::String& initialText = {});
    juce::String getText() const;

private:
    jam::TextEditor editor;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (InputView)
};
