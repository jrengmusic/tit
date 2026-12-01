/**
 * @file ConsoleView.h
 * @brief Borderless live terminal view for streaming git command output.
 */

#pragma once
#include <JuceHeader.h>
#include "generated/Generated.h"

/**
 * @class ConsoleView
 * @brief Stateless `jam::TextEditor` wrapper bound to `TITRunProcessor` terminal getters and events.
 */
class ConsoleView : public juce::Component,
                    public jam::Model::Component<ConsoleView>
{
public:
    /**
     * @brief Constructs the console view and binds its `jam::TextEditor` to @p getters and @p events.
     * @param stateToUse  Console `ValueTree` subtree.
     * @param getters     Terminal swap and FIFO getters from `TITRunProcessor`.
     * @param events      Terminal event map from `TITRunProcessor`.
     */
    ConsoleView (juce::ValueTree stateToUse, jam::Registry::Getters& getters, jam::Registry::Events& events);

    /** @brief Default destructor. */
    ~ConsoleView() override = default;

    /** @brief Lays out the `jam::TextEditor` across the full component bounds. */
    void resized() override;

    /**
     * @brief Forwards keyboard focus to the inner `jam::TextEditor`.
     * @param cause  Reason for the focus change.
     */
    void focusGained (juce::Component::FocusChangeType cause) override;

    /**
     * @brief Sets the active `map::EditorMode` of the inner `jam::TextEditor`.
     * @param mode  Target `map::EditorMode` value.
     */
    void setMode (int mode);

private:
    jam::TextEditor editor;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (ConsoleView)
};
