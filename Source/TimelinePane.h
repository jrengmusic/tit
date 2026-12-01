/**
 * @file TimelinePane.h
 * @brief Left commit-timeline pane of the TIT history explorer.
 */

#pragma once
#include <JuceHeader.h>
#include "generated/Generated.h"

/**
 * @class TimelinePane
 * @brief `jam::PaneComponent` leaf that renders commit records in a `juce::ListBox` with hex-prefix and fuzzy filtering.
 */
class TimelinePane : public jam::PaneComponent,
                     private juce::ListBoxModel,
                     private juce::ValueTree::Listener
{
public:
    /**
     * @brief Constructs the timeline pane under @p parentState with identity @p uuid.
     * @param modelToUse   Owning `jam::Model` whose `state` holds commit sources and filter text.
     * @param parentState  `MatrixComponent` state tree owning this pane row.
     * @param uuid         Unique pane identifier within `HistoryView`.
     */
    TimelinePane (jam::Model& modelToUse, juce::ValueTree parentState, jam::UUID uuid);

    /** @brief Detaches the `ValueTree` listener from `model.state`. */
    ~TimelinePane() override;

    /**
     * @brief Paints the `jam::PaneComponent` border, optional file-history banner, and empty-list message.
     * @param g  Target graphics context.
     */
    void paint (juce::Graphics& g) override;

    /** @brief Lays out the `jam::PaneComponent` chrome and sizes the `juce::ListBox` inside `getContentBounds()`. */
    void resized() override;

    /**
     * @brief Repaints the border and active selection highlight when this pane gains keyboard focus.
     * @param cause  Reason for the focus change.
     */
    void focusGained (juce::Component::FocusChangeType cause) override;

    /**
     * @brief Repaints the border and clears the active selection highlight when this pane loses keyboard focus.
     * @param cause  Reason for the focus change.
     */
    void focusLost (juce::Component::FocusChangeType cause) override;

    /**
     * @brief Handles `j`/`k` row movement and `l`/`Right`/`Return` focus advance to `FilesPane`.
     * @param key  Pressed key event.
     * @return True when consumed.
     */
    bool keyPressed (const juce::KeyPress& key) override;
private:
    /**
     * @brief Returns the number of visible commit rows after filtering.
     * @return Filtered commit count.
     */
    int getNumRows() override;

    /**
     * @brief Paints one commit row with short SHA, subject, `[current]` badge, and relative date.
     * @param rowNumber      Visible row index.
     * @param g              Target graphics context.
     * @param width          Row width in cells.
     * @param height         Row height in cells.
     * @param rowIsSelected  True when the row is selected.
     */
    void paintListBoxItem (int rowNumber, juce::Graphics& g, int width, int height, bool rowIsSelected) override;

    /**
     * @brief Publishes the selected commit index onto the active commit source `ValueTree`.
     * @param lastRowSelected  Newly selected visible row index.
     */
    void selectedRowsChanged (int lastRowSelected) override;

    /**
     * @brief Selects the clicked row and opens `CommitInspectModal` on context click.
     * @param row    Clicked visible row index.
     * @param event  Mouse event details.
     */
    void listBoxItemClicked (int row, const juce::MouseEvent& event) override;

    /**
     * @brief Advances focus to `FilesPane` when `Return` is pressed on a row.
     * @param lastRowSelected  Active row index.
     */
    void returnKeyPressed (int lastRowSelected) override;

    /**
     * @brief Dispatches `model.state` property changes through `events`.
     * @param tree      Changed `ValueTree`.
     * @param property  Changed property identifier.
     */
    void valueTreePropertyChanged (juce::ValueTree& tree, const juce::Identifier& property) override;

    /** @brief Populates the `navigation` and `events` dispatch maps. */
    void registerEvents();

    /** @brief Rebuilds `filteredIndices` and refreshes `list` selection and bounds. */
    void setContent();

    /**
     * @brief Moves the selected row by @p delta clamped to the filtered range.
     * @param delta  Signed row offset.
     */
    void moveSelection (int delta);

    /**
     * @brief Computes visible commit indices matching @p query by hex SHA prefix or `jam::Fuzzy` score.
     * @param source  Commit table `ValueTree` (`HISTORY`, `READING`, etc.).
     * @param query   Trimmed filter query string.
     * @param slab    Reusable fuzzy-matcher scratch slab.
     * @return Ordered vector of source child indices.
     */
    static std::vector<int> getFilteredIndices (const juce::ValueTree& source, const juce::String& query, jam::Fuzzy::Slab& slab);

    /**
     * @brief Returns true when @p query is a 4-to-40 character hexadecimal SHA prefix.
     * @param query  Candidate query string.
     * @return True when @p query is a valid hex prefix.
     */
    static bool isHexPrefixQuery (std::string_view query) noexcept;

    static constexpr int rowHeight { 1 };
    static constexpr int shaWidth { 7 };
    static constexpr int minHexPrefix { 4 };
    static constexpr int maxHexPrefix { 40 };
    static constexpr int shaBoost { 100000 };

    juce::ListBox list { {}, this };
    std::vector<int> filteredIndices;
    jam::Fuzzy::Slab fuzzySlab;
    jam::Function::Map<juce::Identifier, jam::Function::pointerCapacity, void (juce::ValueTree&)> events;
    jam::Function::Map<int, jam::Function::pointerCapacity, void ()> navigation;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (TimelinePane)
};
