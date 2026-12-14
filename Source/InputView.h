/**
 * @file InputView.h
 * @brief Bordered `jam::PaneComponent` hosting the modal and prompt `jam::TextEditor` for TIT.
 */

#pragma once
#include <JuceHeader.h>
#include "generated/Generated.h"

/**
 * @class InputView
 * @brief Bordered pane leaf that hosts a `jam::TextEditor` for multi-line commit/reword input and single-line prompts.
 *
 * Delegates border outline, background fill, and inner padding to `jam::PaneComponent` via `getContentBounds()`,
 * and mirrors `editor.getProperties()` (`Id::text`) onto `getProperties()` (`Id::text`) so URL validation and empty-commit guards stay live.
 */
class InputView : public jam::PaneComponent,
                  private jam::Properties::Listener
{
public:
    /**
     * @brief Constructs the input pane and binds its `jam::TextEditor` to @p properties.
     * @param properties      Shared application properties owning `Id::terminalInput`.
     * @param textPropertyId  Property identifier on root properties mirrored from the editor text.
     */
    explicit InputView (jam::Properties properties, jam::Identifier textPropertyId = Id::text);

    /** @brief Detaches the `jam::Properties` listener from `editor.getProperties()`. */
    ~InputView() override;

    /** @brief Lays out the pane chrome and places the `jam::TextEditor` inside `getContentBounds()`. */
    void resized() override;

    /**
     * @brief Repaints the focused border and forwards keyboard focus to the inner `jam::TextEditor`.
     * @param cause  Reason for the focus change.
     */
    void focusGained (jam::Component::FocusChangeType cause) override;

    /**
     * @brief Replaces the editor document text, activates @p editorMode, and places the cursor at the end when @p initialText is non-empty.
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
     * @brief Mirrors `editor.getProperties()` (`Id::text`) edits onto `getProperties()` (`Id::text`).
     * @param tree      Changed `jam::Properties`.
     * @param property  Changed property identifier.
     */
    void propertyChanged (jam::Properties& tree, const jam::Identifier& property) override;
    jam::Identifier propertyId;

    jam::TextEditor editor;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (InputView)
};
