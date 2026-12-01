/**
 * @file CommitInspectModal.h
 * @brief Stateless floating modal displaying full commit metadata, body, and diffstat (`K`).
 */

#pragma once
#include <JuceHeader.h>
#include "generated/Generated.h"
#include "TITModel.h"

/**
 * @class CommitInspectModal
 * @brief Reactive overlay presenting scrollable commit details from `TITModel::state`.
 */
class CommitInspectModal : public juce::Component,
                           public jam::Model::Component<CommitInspectModal>,
                           private juce::ValueTree::Listener
{
public:
    /**
     * @brief Constructs the commit inspect modal bound to @p stateToUse.
     * @param stateToUse  Root `TITModel::state` tree.
     */
    explicit CommitInspectModal (juce::ValueTree stateToUse);

    /** @brief Destructor detaching the `ValueTree` listener. */
    ~CommitInspectModal() override;

    /**
     * @brief Paints the dimmed backdrop and centered bordered dialog frame.
     * @param g  Target graphics context.
     */
    void paint (juce::Graphics& g) override;

    /** @brief Lays out the scrollable details reader inside the centered modal box. */
    void resized() override;

    /**
     * @brief Forwards keyboard focus to the details reader.
     * @param cause  Reason for the focus change.
     */
    void focusGained (juce::Component::FocusChangeType cause) override;

    /**
     * @brief Handles `Esc`, `q`, `K` (close) and `y`/`Y` (yank SHA) via `state`.
     * @param key  The key press event.
     * @return True when the key press was consumed.
     */
    bool keyPressed (const juce::KeyPress& key) override;
private:
    void valueTreePropertyChanged (juce::ValueTree& tree, const juce::Identifier& property) override;
    void setContent();
    static constexpr int separatorLength { 60 };
    juce::Rectangle<int> getModalBounds() const;

    jam::TextEditor reader;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (CommitInspectModal)
};
