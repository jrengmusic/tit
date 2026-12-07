/**
 * @file InputView.h
 * @brief Bordered `jam::PaneComponent` hosting the modal and prompt `jam::TextEditor` for TIT.
 */

#pragma once
#include <JuceHeader.h>
#include "generated/Generated.h"
#include "TITModel.h"

/**
 * @class InputView
 * @brief Bordered pane leaf that hosts a `jam::TextEditor` for multi-line commit/reword input and single-line prompts.
 *
 * Delegates border outline, background fill, and inner padding to `jam::PaneComponent` via `getContentBounds()`,
 * and mirrors `editor.state[Id::text.toJuceIdentifier()]` onto `model.state[Id::text.toJuceIdentifier()]` so URL validation and empty-commit guards stay live.
 */
class InputView : public jam::PaneComponent,
                  private juce::ValueTree::Listener
{
public:
    /**
     * @brief Constructs the input pane and binds its `jam::TextEditor` to @p modelToUse.
     * @param modelToUse      Shared application model owning `Id::terminalInput`.
     * @param textPropertyId  Property identifier on `model.state` mirrored from the editor text.
     */
    explicit InputView (TITModel& modelToUse, jam::Identifier textPropertyId = Id::text);

    /** @brief Detaches the `ValueTree` listener from `editor.state`. */
    ~InputView() override;

    /** @brief Lays out the pane chrome and places the `jam::TextEditor` inside `getContentBounds()`. */
    void resized() override;

    /**
     * @brief Repaints the focused border and forwards keyboard focus to the inner `jam::TextEditor`.
     * @param cause  Reason for the focus change.
     */
    void focusGained (juce::Component::FocusChangeType cause) override;

    /**
     * @brief Replaces the editor document text and activates @p editorMode.
     * @param initialText  Initial text to load into the editor.
     * @param editorMode   Initial `map::EditorMode` (`insert` for multi-line, `prompt` for single-line).
     */
    void setDocument (std::string_view initialText = {}, int editorMode = map::EditorMode::insert);

    /**
     * @brief Returns the trimmed document text currently in the editor.
     * @return Trimmed input text.
     */
    jam::String getText() const;

    /**
     * @brief Registers single-line `map::EditorMode::prompt` on @p targetEditor with a hidden status bar and bar caret.
     * @param targetEditor  Editor instance receiving the `prompt` mode registration.
     */
    static void registerPromptMode (jam::TextEditor& targetEditor);

private:
    /**
     * @brief Mirrors `editor.state[Id::text.toJuceIdentifier()]` edits onto `model.state[Id::text.toJuceIdentifier()]`.
     * @param tree      Changed `ValueTree`.
     * @param property  Changed property identifier.
     */
    void valueTreePropertyChanged (juce::ValueTree& tree, const juce::Identifier& property) override;
    jam::Identifier propertyId;

    jam::TextEditor editor;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (InputView)
};
