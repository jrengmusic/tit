/**
 * @file RebaseView.h
 * @brief Interactive rebase commit-list pane bound to `Id::rebase`.
 */

#pragma once
#include <JuceHeader.h>
#include "generated/Generated.h"
#include "TITModel.h"

/**
 * @class RebaseView
 * @brief Displays unpushed commits with editable rebase actions inside a `jam::PaneComponent`.
 */
class RebaseView : public jam::PaneComponent,
                   private juce::ListBoxModel,
                   private juce::ValueTree::Listener
{
public:
    /**
     * @brief Constructs the interactive rebase list bound to `Id::rebase`.
     * @param modelToUse  Application model owning the `Id::rebase` subtree.
     */
    explicit RebaseView (TITModel& modelToUse);

    /** @brief Detaches the root state listener on destruction. */
    ~RebaseView() override;

    /** @brief Lays out the internal `juce::ListBox` inside `getContentBounds()`. */
    void resized() override;

    /**
     * @brief Repaints active selection styling when focus enters the pane.
     * @param cause  Reason for the focus change.
     */
    void focusGained (juce::Component::FocusChangeType cause) override;

    /**
     * @brief Repaints active selection styling when focus leaves the pane.
     * @param cause  Reason for the focus change.
     */
    void focusLost (juce::Component::FocusChangeType cause) override;

    /**
     * @brief Handles row-selection movement via `ListNavigation::getRowDelta()`.
     * @param key  Incoming key press event.
     * @return True when the key moved selection.
     */
    bool keyPressed (const juce::KeyPress& key) override;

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
    void paintListBoxItem (int rowNumber, juce::Graphics& g, int width, int height, bool rowIsSelected) override;

    /**
     * @brief Writes the newly selected row index back to `Id::rebase`.
     * @param lastRowSelected  Zero-based selected row index.
     */
    void selectedRowsChanged (int lastRowSelected) override;

    /**
     * @brief Refreshes list content when rebase selection, action, message, or mode changes.
     * @param tree      Modified `juce::ValueTree`.
     * @param property  Identifier of the changed property.
     */
    void valueTreePropertyChanged (juce::ValueTree& tree, const juce::Identifier& property) override;

    /**
     * @brief Refreshes list content when commits are appended to `Id::rebase`.
     * @param parent  Parent `juce::ValueTree`.
     * @param child   Added child `juce::ValueTree`.
     */
    void valueTreeChildAdded (juce::ValueTree& parent, juce::ValueTree& child) override;

    /**
     * @brief Refreshes list content when commits are removed from `Id::rebase`.
     * @param parent  Parent `juce::ValueTree`.
     * @param child   Removed child `juce::ValueTree`.
     * @param index   Former index of @p child.
     */
    void valueTreeChildRemoved (juce::ValueTree& parent, juce::ValueTree& child, int index) override;

    /**
     * @brief Refreshes list content when commits are reordered in `Id::rebase`.
     * @param parent    Parent `juce::ValueTree`.
     * @param oldIndex  Previous index of the moved child.
     * @param newIndex  New index of the moved child.
     */
    void valueTreeChildOrderChanged (juce::ValueTree& parent, int oldIndex, int newIndex) override;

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
    static int getActionColourId (const juce::String& action);

    juce::ListBox list { {}, this };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (RebaseView)
};
