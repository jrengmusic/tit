/**
 * @file ConflictView.h
 * @brief Four-pane merge conflict resolution view.
 */

#pragma once
#include <JuceHeader.h>
#include "generated/Generated.h"
#include "TITGitProcessor.h"

/**
 * @class ConflictView
 * @brief Displays base, ours, and theirs version panes for the selected conflicted file.
 */
class ConflictView : public juce::Component,
                     public jam::Model::Component<ConflictView>,
                     private juce::ValueTree::Listener
{
public:
    /**
     * @brief Constructs the conflict view bound to @p stateToUse and version stream @p chains.
     * @param chains      Array of `jam::RunProcessor` streams for base, ours, and theirs versions.
     */
    ConflictView (juce::ValueTree stateToUse, std::array<jam::RunProcessor, TITGitProcessor::numVersions>& chains);

    /** @brief Detaches the `ValueTree` listener from `state`. */
    ~ConflictView() override;

    /** @brief Lays out the version labels and `jam::ConsoleView` panes. */
    void resized() override;
    /**
     * @brief Forwards keyboard focus to the active conflict pane.
     * @param cause  Reason for the focus change.
     */
    void focusGained (juce::Component::FocusChangeType cause) override;

    /**
     * @brief Returns the currently selected conflicted file `ValueTree` child.
     * @return Selected conflict file node, or an invalid tree when empty.
     */
    juce::ValueTree getFile() const;

    /** @brief Total number of panes in the conflict resolver layout. */
    static constexpr int numPanes { 4 };

private:
    void valueTreePropertyChanged (juce::ValueTree& tree, const juce::Identifier& property) override;
    void setLabels();
    void setFocus();

    static constexpr int labelRows { 1 };

    std::array<juce::Label, TITGitProcessor::numVersions> labels;
    std::array<jam::ConsoleView, TITGitProcessor::numVersions> versions;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (ConflictView)
};
