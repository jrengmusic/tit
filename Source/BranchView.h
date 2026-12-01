/**
 * @file BranchView.h
 * @brief Two-pane branch picker and branch detail view.
 */

#pragma once
#include <JuceHeader.h>
#include "generated/Generated.h"
#include "TextView.h"

/**
 * @class BranchView
 * @brief Displays branch details alongside the branch picker list in `branchPicker` mode.
 */
class BranchView : public juce::Component,
                   public jam::Model::Component<BranchView>,
                   private juce::ValueTree::Listener
{
public:
    /**
     * @brief Constructs the branch view bound to @p stateToUse.
     * @param stateToUse  Shared application `ValueTree` owning the `Id::branches` subtree.
     */
    explicit BranchView (juce::ValueTree stateToUse);

    /** @brief Default destructor. */
    ~BranchView() override = default;

    /** @brief Lays out the branch detail pane within the component bounds. */
    void resized() override;

    /**
     * @brief Forwards keyboard focus to the active branch pane.
     * @param cause  Reason for the focus change.
     */
    void focusGained (juce::Component::FocusChangeType cause) override;

    /**
     * @brief Returns the currently selected branch `ValueTree` child.
     * @return Selected branch node, or an invalid tree when empty.
     */
    juce::ValueTree getBranch() const;

    /** @brief Total number of panes in the branch view layout. */
    static constexpr int numPanes { 2 };

private:
    void valueTreePropertyChanged (juce::ValueTree& tree, const juce::Identifier& property) override;
    void setFocus();

    TextView details;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (BranchView)
};
