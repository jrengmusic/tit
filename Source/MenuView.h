/**
 * @file MenuView.h
 * @brief Interactive terminal menu list view backed by `TITModel`.
 */

#pragma once
#include <JuceHeader.h>
#include "generated/Generated.h"
#include "TITModel.h"

/**
 * @class MenuView
 * @brief Displays and navigates the active `Id::menu` tree via `jam::ListBox`.
 *
 * Paints each row with the `Id::popupMenuItem` painter of the StyleSheet, skips separator
 * rows during keyboard navigation (`j`/`k`/arrows), and invokes the selected
 * command through `jam::CommandManager` on Return or Space.
 */
class MenuView
    : public jam::Component
    , private jam::ListBoxModel
    , private jam::Properties::Listener
{
public:
    /** @brief Constructs the menu view and binds it to `TITModel::getProperties()`. */
    MenuView();

    /** @brief Detaches the `jam::Properties` listener from `TITModel::getProperties()`. */
    ~MenuView() override;

    /** @brief Centres the internal `juce::ListBox` to `Id::menuWidth` and the current row count. */
    void resized() override;

    /**
     * @brief Dispatches menu navigation and activation keys through the key LUT.
     * @param key  The key press to handle.
     * @return True when the key matched a registered menu action.
     */
    bool keyPressed (const jam::KeyPress& key) override;

private:
    /** @brief Returns the number of rows in the active `Id::menu` subtree. */
    int getNumRows() override;

    /**
     * @brief Paints a single menu row or separator with the `Id::popupMenuItem` painter.
     * @param rowNumber      Zero-based row index.
     * @param g              Target graphics context.
     * @param width          Row width in terminal cells.
     * @param height         Row height in terminal cells.
     * @param rowIsSelected  True when the row is currently highlighted.
     */
    void paintListBoxItem (int rowNumber, jam::Graphics& g, int width, int height, bool rowIsSelected) override;

    /**
     * @brief Invokes the `Id::command` of the selected enabled menu item.
     * @param lastRowSelected  Zero-based index of the activated row.
     */
    void returnKeyPressed (int lastRowSelected) override;

    /** @brief Refreshes selection when `Id::selectedIndex` changes on `Id::menu`. */
    void propertyChanged (jam::Properties& tree, const jam::Identifier& property) override;

    /** @brief Refreshes the list when `Id::menu` or one of its rows is added. */
    void childAdded (jam::Properties& parent, jam::Properties& child) override;

    /** @brief Refreshes the list when a row is removed from `Id::menu`. */
    void childRemoved (jam::Properties& parent, jam::Properties& child, int index) override;

    /** @brief Populates the O(1) key dispatch LUT (`down`/`j`, `up`/`k`, `return`/`space`). */
    void registerKeys();

    /**
     * @brief Advances `Id::selectedIndex` by @p delta, wrapping and skipping separators.
     * @param delta  Step direction (`+1` for next row, `-1` for previous row).
     */
    void selectNextRow (int delta);
    /** @brief Synchronizes `juce::ListBox` row count, bounds, selection, and paint state with `Id::menu`. */
    void updateContent();
    /** @brief Starts or stops `spinner` based on `Id::isCacheReady` and whether `map::CommandId::history` is pending. */
    void setSpinner();

    jam::Function::Map<int, jam::Function::pointerCapacity, void ()> keys;
    jam::ListBox list { {}, this };
    /** @brief Spinner painted in the History row while `isCacheReady` is 0. Each frame repaints the list. */
    jam::Spinner spinner;

    //==============================================================================
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MenuView)
};
