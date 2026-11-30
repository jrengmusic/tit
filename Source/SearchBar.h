/**
 * @file SearchBar.h
 * @brief Single-line prompt search bar for filtering git commit history.
 */

#pragma once
#include <JuceHeader.h>
#include "generated/Generated.h"

/**
 * @class SearchBar
 * @brief Single-line `jam::TextEditor` in `map::EditorMode::prompt` synced to `Id::filterText`.
 */
class SearchBar : public juce::Component,
                  public jam::Model::Component<SearchBar>,
                  private juce::ValueTree::Listener,
                  private juce::Value::Listener
{
public:
    /**
     * @brief Constructs the search bar and binds its `jam::TextEditor` to @p stateToUse.
     * @param stateToUse  Shared application `ValueTree` owning `Id::filterText`.
     */
    explicit SearchBar (juce::ValueTree stateToUse);

    /** @brief Detaches `ValueTree` and `juce::Value` listeners. */
    ~SearchBar() override;

    /** @brief Lays out the `jam::TextEditor` across the full component bounds. */
    void resized() override;

    /**
     * @brief Forwards keyboard focus to the inner `jam::TextEditor`.
     * @param cause  Reason for the focus change.
     */
    void focusGained (FocusChangeType cause) override;

private:
    /**
     * @brief Replaces the editor document with @p initialText in `map::EditorMode::prompt`.
     * @param initialText  Initial filter text to prefill.
     */
    void setDocument (const juce::String& initialText);

    /**
     * @brief Syncs `editor.state[Id::text]` changes back to `Id::filterText`.
     * @param tree      Modified `ValueTree`.
     * @param property  Identifier of the changed property.
     */
    void valueTreePropertyChanged (juce::ValueTree& tree, const juce::Identifier& property) override;

    /**
     * @brief Syncs external `Id::filterText` updates into the `jam::TextEditor` document.
     * @param value  Changed `juce::Value`.
     */
    void valueChanged (juce::Value& value) override;

    jam::TextEditor editor;
    juce::Value filterValue;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (SearchBar)
};
