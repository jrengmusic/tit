#pragma once
#include <JuceHeader.h>
#include "generated/Generated.h"
#include "ConsoleView.h"
#include "InputView.h"

class HistoryView : public juce::Component,
                    public jam::Model::Component<HistoryView>,
                    private juce::ValueTree::Listener
{
public:
    HistoryView (juce::ValueTree stateToUse, jam::Registry::Getters& getters, jam::Registry::Events& events);
    ~HistoryView() override = default;

    void resized() override;
    void focusGained (FocusChangeType cause) override;

    void setSearchDocument();

    juce::ValueTree getSource() const;
    juce::ValueTree getCommit() const;
    juce::ValueTree getFile() const;
    juce::String getSearchText() const;

    static bool isHistoryMode (int mode);

    static constexpr int numPanes { 2 };

private:
    void valueTreePropertyChanged (juce::ValueTree& tree, const juce::Identifier& property) override;
    void registerEvents();
    void setFocus();

    static constexpr int searchRows { 2 };

    jam::Function::Map<juce::Identifier, jam::Function::pointerCapacity, void (juce::ValueTree&)> events;
    ConsoleView textPane;
    InputView searchInput;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (HistoryView)
};
