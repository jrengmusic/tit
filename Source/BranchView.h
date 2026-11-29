#pragma once
#include <JuceHeader.h>
#include "generated/Generated.h"
#include "TextView.h"

class BranchView : public juce::Component,
                   public jam::Model::Component<BranchView>,
                   private juce::ValueTree::Listener
{
public:
    explicit BranchView (juce::ValueTree stateToUse);
    ~BranchView() override = default;

    void resized() override;
    void focusGained (FocusChangeType cause) override;

    juce::ValueTree getBranch() const;

    static constexpr int numPanes { 2 };

private:
    void valueTreePropertyChanged (juce::ValueTree& tree, const juce::Identifier& property) override;
    void setFocus();

    TextView details;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (BranchView)
};
