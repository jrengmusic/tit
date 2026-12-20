/**
 * @file HelpModal.h
 * @brief Stateless floating keybinding reference modal (`?`) for the Git History Explorer.
 */

#pragma once
#include <jam.h>
#include "generated/Generated.h"

/**
 * @class HelpModal
 * @brief Dimmed overlay displaying the scrollable History Explorer keyboard reference.
 */
class HelpModal : public jam::Component
{
public:
    /**
     * @brief Constructs the help modal bound to @p propertiesToUse.
     * @param propertiesToUse  Root `TITModel` properties tree.
     */
    explicit HelpModal (jam::Properties propertiesToUse);
    /** @brief Default destructor. */
    ~HelpModal() override = default;

    /**
     * @brief Paints the dimmed backdrop and centered bordered dialog frame.
     * @param g  Target graphics context.
     */
    void paint (jam::Graphics& g) override;

    /** @brief Lays out the scrollable help reader inside the centered modal box. */
    void resized() override;

    /**
     * @brief Forwards keyboard focus to the help reader.
     * @param cause  Reason for the focus change.
     */
    void focusGained (jam::Component::FocusChangeType cause) override;

    /**
     * @brief Closes the modal via `state` on `Esc`, `q`, or `?`.
     * @param key  The key press event.
     * @return True when the key press was consumed.
     */
    bool keyPressed (const jam::KeyPress& key) override;
private:
    jam::TextEditor reader;

    JAM_DECLARE_NON_COPYABLE (HelpModal)
};
