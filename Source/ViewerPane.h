/**
 * @file ViewerPane.h
 * @brief Right diff, full-file, and metadata viewer `jam::PaneComponent` for the TIT history explorer.
 */

#pragma once
#include <jam.h>
#include "generated/Generated.h"

/**
 * @class ViewerPane
 * @brief `jam::PaneComponent` leaf that hosts `jam::ConsoleView` (inline diff / full file), `splitEditor` (side-by-side diff), and binary/LFS metadata stubs.
 */
class ViewerPane : public jam::PaneComponent,
                   private jam::Properties::Listener
{
public:
    /**
     * @brief Constructs the viewer pane under @p parentState with identity @p uuid.
     * @param parentState   `MatrixComponent` state tree owning this pane row.
     * @param uuid          Unique pane identifier within `HistoryView`.
     * @param patchGetters  Lock-free PTY getters for the `patch` `jam::ConsoleView`.
     * @param patchEvents   PTY event map for the `patch` `jam::ConsoleView`.
     */
    ViewerPane (jam::Properties parentState, jam::UUID uuid,
                jam::TerminalProcessor::Getters& patchGetters, jam::Registry::Events& patchEvents);

    /** @brief Detaches the `jam::Properties` listener from `getProperties().getRoot()`. */
    ~ViewerPane() override;

    /**
     * @brief Paints the `jam::PaneComponent` border, rename banner, and centered metadata stub card.
     * @param g  Target graphics context.
     */
    void paint (jam::Graphics& g) override;

    /** @brief Lays out `consoleView` and `splitEditor` inside `getContentBounds()` and publishes `Id::viewerWidth`. */
    void resized() override;

    /**
     * @brief Repaints the focused border and forwards keyboard focus to the active editor child.
     * @param cause  Reason for the focus change.
     */
    void focusGained (jam::Component::FocusChangeType cause) override;

    /**
     * @brief Copies the active short commit hash when left-clicking the top border bar.
     * @param event  Mouse event details.
     */
    void mouseDown (const jam::MouseEvent& event) override;

private:
    /**
     * @brief Dispatches `getProperties().getRoot()` property changes through `events`.
     * @param tree      Changed `jam::Properties`.
     * @param property  Changed property identifier.
     */
    void propertyChanged (jam::Properties& tree, const jam::Identifier& property) override;

    /** @brief Populates the `navigation` and `events` dispatch maps. */
    void registerEvents();

    /** @brief Toggles `consoleView` and `splitEditor` visibility from `Id::metadataStub` (`Id::isActive`) and `Id::splitPreviewText`. */
    void setEditors();

    /**
     * @brief Scrolls `splitEditor` to the next or previous line containing @p needle.
     * @param needle     Case-insensitive search substring (`@@` for hunks or `Id::filterText`).
     * @param direction  Positive for forward, negative for backward.
     */
    void jumpToPattern (std::string_view needle, int direction);
    void paintMetadataStub (jam::Graphics& g, const jam::Properties& root, jam::Rectangle<int> inner) const;

    jam::ConsoleView consoleView;
    jam::TextEditor splitEditor;
    jam::Function::Map<jam::Identifier, jam::Function::pointerCapacity, void (jam::Properties&)> events;
    jam::Function::Map<int, jam::Function::pointerCapacity, void ()> navigation;

    JAM_DECLARE_NON_COPYABLE (ViewerPane)
};
