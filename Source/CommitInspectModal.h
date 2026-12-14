/**
 * @file CommitInspectModal.h
 * @brief Stateless floating modal displaying full commit metadata, body, and diffstat (`K`).
 */

#pragma once
#include <JuceHeader.h>
#include "generated/Generated.h"

/**
 * @class CommitInspectModal
 * @brief Reactive overlay presenting scrollable commit details from `TITModel::getProperties()`.
 */
class CommitInspectModal : public jam::Component,
                           private jam::Properties::Listener
{
public:
    /**
     * @brief Constructs the commit inspect modal bound to @p propertiesToUse.
     * @param propertiesToUse  Root `TITModel` properties tree.
     */
    explicit CommitInspectModal (jam::Properties propertiesToUse);

    /** @brief Destructor detaching the `jam::Properties` listener. */
    ~CommitInspectModal() override;

    /**
     * @brief Paints the dimmed backdrop and centered bordered dialog frame.
     * @param g  Target graphics context.
     */
    void paint (jam::Graphics& g) override;

    /** @brief Lays out the scrollable details reader inside the centered modal box. */
    void resized() override;

    /**
     * @brief Forwards keyboard focus to the details reader.
     * @param cause  Reason for the focus change.
     */
    void focusGained (jam::Component::FocusChangeType cause) override;

    /**
     * @brief Handles `Esc`, `q`, `K` (close) and `y`/`Y` (yank SHA) via `state`.
     * @param key  The key press event.
     * @return True when the key press was consumed.
     */
    bool keyPressed (const jam::KeyPress& key) override;
private:
    void propertyChanged (jam::Properties& tree, const jam::Identifier& property) override;
    void setContent();
    jam::TextEditor reader;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (CommitInspectModal)
};
