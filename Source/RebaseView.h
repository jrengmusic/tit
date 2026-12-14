/**
 * @file RebaseView.h
 * @brief Interactive rebase commit-list pane bound to `Id::rebase`.
 */

#pragma once
#include <JuceHeader.h>
#include "generated/Generated.h"

/**
 * @class RebaseView
 * @brief Displays unpushed commits with editable rebase actions inside a `jam::PaneComponent`.
 */
class RebaseView : public jam::PaneComponent,
                   private jam::ListBoxModel,
                   private jam::Properties::Listener
{
public:
    /**
     * @brief Constructs the interactive rebase list bound to `Id::rebase`.
     * @param properties  Application properties owning the `Id::rebase` subtree.
     */
    explicit RebaseView (jam::Properties properties);

    /** @brief Detaches the root state listener on destruction. */
    ~RebaseView() override;

    /** @brief Lays out the internal `juce::ListBox` inside `getContentBounds()`. */
    void resized() override;

    /**
     * @brief Repaints active selection styling when focus enters the pane.
     * @param cause  Reason for the focus change.
     */
    void focusGained (jam::Component::FocusChangeType cause) override;

    /**
     * @brief Repaints active selection styling when focus leaves the pane.
     * @param cause  Reason for the focus change.
     */
    void focusLost (jam::Component::FocusChangeType cause) override;

    /**
     * @brief Handles row-selection movement via `ListNavigation::getRowDelta()`.
     * @param key  Incoming key press event.
     * @return True when the key moved selection.
     */
    bool keyPressed (const jam::KeyPress& key) override;

private:
    /** @brief Returns the number of commits in `Id::rebase`. */
    int getNumRows() override;

    /**
     * @brief Delegates rebase commit row rendering to `TITStyle::drawCommitRow()`.
     * @param rowNumber      Zero-based row index.
     * @param g              Target graphics context.
     * @param width          Row width in cells.
     * @param height         Row height in cells.
     * @param rowIsSelected  True when the row is selected.
     */
    void paintListBoxItem (int rowNumber, jam::Graphics& g, int width, int height, bool rowIsSelected) override;

    /**
     * @brief Writes the newly selected row index back to `Id::rebase`.
     * @param lastRowSelected  Zero-based selected row index.
     */
    void selectedRowsChanged (int lastRowSelected) override;

    /**
     * @brief Refreshes list content when rebase selection, action, message, or mode changes.
     * @param tree      Modified `jam::Properties`.
     * @param property  Identifier of the changed property.
     */
    void propertyChanged (jam::Properties& tree, const jam::Identifier& property) override;

    /**
     * @brief Refreshes list content when commits are appended to `Id::rebase`.
     * @param parent  Parent `jam::Properties`.
     * @param child   Added child `jam::Properties`.
     */
    void childAdded (jam::Properties& parent, jam::Properties& child) override;

    /**
     * @brief Refreshes list content when commits are removed from `Id::rebase`.
     * @param parent  Parent `jam::Properties`.
     * @param child   Removed child `jam::Properties`.
     * @param index   Former index of @p child.
     */
    void childRemoved (jam::Properties& parent, jam::Properties& child, int index) override;

    /**
     * @brief Refreshes list content when commits are reordered in `Id::rebase`.
     * @param parent    Parent `jam::Properties`.
     * @param oldIndex  Previous index of the moved child.
     * @param newIndex  New index of the moved child.
     */
    void childOrderChanged (jam::Properties& parent, int oldIndex, int newIndex) override;

    /** @brief Synchronizes `juce::ListBox` rows and selection with `Id::rebase`. */
    void setContent();

    /**
     * @brief Advances `Id::selectedIndex` on `Id::rebase` by @p delta, clamped to valid bounds.
     * @param delta  Signed row offset.
     */
    void moveSelection (int delta);

    /**
     * @brief Maps a rebase action verb to its semantic `map::ColourId`.
     * @param action  Action string (`pick`, `reword`, `squash`, `fixup`, `drop`).
     * @return Semantic colour ID for rendering @p action.
     */
    static int getActionColourId (const jam::String& action);

    jam::ListBox list { {}, this };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (RebaseView)
};
