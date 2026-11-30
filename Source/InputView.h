/**
 * @file InputView.h
 * @brief Bordered terminal text input view backed by `jam::TextEditor`.
 */

#pragma once
#include <JuceHeader.h>
#include "generated/Generated.h"

/**
 * @class InputView
 * @brief Modal text input view for commit messages, branch names, and remote URLs.
 */
class InputView : public juce::Component
{
public:
    /** @brief Constructs the input view and mounts its `jam::TextEditor`. */
    InputView();

    /** @brief Default destructor. */
    ~InputView() override = default;
    /**
     * @brief Paints the terminal pane background and 1-cell box outline via `jam::StyleCustom`.
     * @param g  Target graphics context.
     */
    void paint (juce::Graphics& g) override;

    /** @brief Lays out the `jam::TextEditor` inside the 1-cell border inset. */
    void resized() override;

    /**
     * @brief Forwards keyboard focus to the inner `jam::TextEditor`.
     * @param cause  Reason for the focus change.
     */
    void focusGained (FocusChangeType cause) override;

    /**
     * @brief Repaints the border outline when keyboard focus enters or leaves the child editor.
     * @param cause  Reason for the focus change.
     */
    void focusOfChildComponentChanged (FocusChangeType cause) override;

    /**
     * @brief Replaces the editor document with @p initialText and enters insert mode.
     * @param initialText  Optional initial text to prefill.
     */
    void setDocument (const juce::String& initialText = {});

    /**
     * @brief Returns the trimmed contents of the input editor.
     * @return Trimmed input text.
     */
    juce::String getText() const;

private:
    jam::TextEditor editor;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (InputView)
};
