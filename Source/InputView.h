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
class InputView : public juce::Component,
                  public jam::Model::Component<InputView>,
                  private juce::ValueTree::Listener
{
public:
    /**
     * @brief Constructs the input view and binds its `jam::TextEditor` to @p stateToUse.
     * @param stateToUse  Shared application `ValueTree` receiving live `Id::text` updates.
     */
    explicit InputView (juce::ValueTree stateToUse);

    /** @brief Detaches the `ValueTree` listener from the inner editor state. */
    ~InputView() override;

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
     * @brief Replaces the editor document with @p initialText and enters @p editorMode.
     * @param initialText  Optional initial text to prefill.
     * @param editorMode   Target `map::EditorMode` (`insert` for multi-line, `prompt` for single-line).
     */
    void setDocument (const juce::String& initialText = {}, int editorMode = map::EditorMode::insert);

    /**
     * @brief Returns the trimmed contents of the input editor.
     * @return Trimmed input text.
     */
    juce::String getText() const;

    /**
     * @brief Registers `map::EditorMode::prompt` (insert-style key input, bar caret, hidden status bar) on @p targetEditor.
     * @param targetEditor  Editor receiving the single-line prompt mode registration.
     */
    static void registerPromptMode (jam::TextEditor& targetEditor);

private:
    /**
     * @brief Mirrors live `editor.state[Id::text]` changes onto the shared application `state`.
     * @param tree      Modified `ValueTree`.
     * @param property  Identifier of the changed property.
     */
    void valueTreePropertyChanged (juce::ValueTree& tree, const juce::Identifier& property) override;

    jam::TextEditor editor;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (InputView)
};
