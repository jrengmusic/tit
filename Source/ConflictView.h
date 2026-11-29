#pragma once
#include <JuceHeader.h>
#include "generated/Generated.h"
#include "TITGitProcessor.h"
#include "ConsoleView.h"

class ConflictView : public juce::Component,
                     public jam::Model::Component<ConflictView>,
                     private juce::ValueTree::Listener
{
public:
    ConflictView (juce::ValueTree stateToUse, std::array<TITRunProcessor, TITGitProcessor::numVersions>& chains);
    ~ConflictView() override = default;

    void resized() override;
    void focusGained (FocusChangeType cause) override;

    juce::ValueTree getFile() const;

    static constexpr int numPanes { 4 };

private:
    void valueTreePropertyChanged (juce::ValueTree& tree, const juce::Identifier& property) override;
    void setLabels();
    void setFocus();

    static constexpr int labelRows { 1 };

    std::array<juce::Label, TITGitProcessor::numVersions> labels;
    std::array<ConsoleView, TITGitProcessor::numVersions> versions;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (ConflictView)
};
