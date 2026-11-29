#pragma once
#include <JuceHeader.h>
#include "generated/Generated.h"

class ConsoleView : public juce::Component,
                    public jam::Model::Component<ConsoleView>
{
public:
    ConsoleView (juce::ValueTree stateToUse, jam::Registry::Getters& getters, jam::Registry::Events& events);
    ~ConsoleView() override = default;

    void resized() override;
    void focusGained (FocusChangeType cause) override;

    void setMode (int mode);

private:
    jam::TextEditor editor;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (ConsoleView)
};
