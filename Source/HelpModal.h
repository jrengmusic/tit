/**
 * @file HelpModal.h
 * @brief Stateless floating keybinding reference modal (`?`) for the Git History Explorer.
 */

#pragma once
#include <JuceHeader.h>
#include "generated/Generated.h"

/**
 * @class HelpModal
 * @brief Dimmed overlay displaying the scrollable History Explorer keyboard reference.
 */
class HelpModal : public juce::Component,
                  public jam::Model::Component<HelpModal>
{
public:
    /**
     * @brief Constructs the help modal bound to @p stateToUse.
     * @param stateToUse  Root `TITModel::state` tree.
     */
    explicit HelpModal (juce::ValueTree stateToUse);

    /** @brief Default destructor. */
    ~HelpModal() override = default;

    /**
     * @brief Paints the dimmed backdrop and centered bordered dialog frame.
     * @param g  Target graphics context.
     */
    void paint (juce::Graphics& g) override;

    /** @brief Lays out the scrollable help reader inside the centered modal box. */
    void resized() override;

    /**
     * @brief Forwards keyboard focus to the help reader.
     * @param cause  Reason for the focus change.
     */
    void focusGained (juce::Component::FocusChangeType cause) override;

    /**
     * @brief Closes the modal via `state` on `Esc`, `q`, or `?`.
     * @param key  The key press event.
     * @return True when the key press was consumed.
     */
    bool keyPressed (const juce::KeyPress& key) override;
private:
    juce::Rectangle<int> getModalBounds() const;

    jam::TextEditor reader;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (HelpModal)
};
