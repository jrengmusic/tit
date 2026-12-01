/**
 * @file TextView.h
 * @brief Read-only terminal text viewer backed by `jam::TextEditor`.
 */

#pragma once
#include <JuceHeader.h>
#include "generated/Generated.h"

/**
 * @class TextView
 * @brief Stateless `jam::TextEditor` wrapper configured for read-only text inspection.
 */
class TextView : public juce::Component
{
public:
    /** @brief Constructs the read-only text view and mounts its `jam::TextEditor`. */
    TextView();

    /** @brief Default destructor. */
    ~TextView() override = default;

    /** @brief Lays out the `jam::TextEditor` across the full component bounds. */
    void resized() override;

    /**
     * @brief Forwards keyboard focus to the inner `jam::TextEditor`.
     * @param cause  Reason for the focus change.
     */
    void focusGained (juce::Component::FocusChangeType cause) override;

    /**
     * @brief Replaces the displayed text with @p text in reader mode.
     * @param text  Plain UTF-8 text to display.
     */
    void setText (const juce::String& text);

private:
    jam::TextEditor editor;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (TextView)
};
