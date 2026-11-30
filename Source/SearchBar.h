/**
 * @file SearchBar.h
 * @brief Dedicated fuzzy search input bar backed by `juce::TextEditor` and `juce::Value`.
 */

#pragma once
#include <JuceHeader.h>
#include "generated/Generated.h"

/**
 * @class SearchBar
 * @brief Stateless inline filter input bound directly to `Id::filterText` via `juce::Value`.
 */
class SearchBar : public juce::Component,
                  public jam::Model::Component<SearchBar>,
                  private juce::TextEditor::Listener,
                  private juce::Value::Listener
{
public:
    /**
     * @brief Constructs the search bar bound to `Id::filterText` on @p stateToUse.
     * @param stateToUse  Root `TITModel::state` tree.
     */
    explicit SearchBar (juce::ValueTree stateToUse);

    /** @brief Destructor detaching `juce::Value` and `juce::TextEditor` listeners. */
    ~SearchBar() override;

    /** @brief Lays out the `juce::TextEditor` inside the search bar bounds. */
    void resized() override;

    /**
     * @brief Forwards keyboard focus to the `juce::TextEditor`.
     * @param cause  Reason for the focus change.
     */
    void focusGained (FocusChangeType cause) override;
private:
    void textEditorTextChanged (juce::TextEditor& textEditor) override;
    void textEditorReturnKeyPressed (juce::TextEditor& textEditor) override;
    void textEditorEscapeKeyPressed (juce::TextEditor& textEditor) override;
    void valueChanged (juce::Value& value) override;

    juce::TextEditor editor;
    juce::Value filterValue;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (SearchBar)
};
