/**
 * @file FilesPane.h
 * @brief Changed-files and full-tree `jam::PaneComponent` for the TIT history explorer.
 */

#pragma once
#include <JuceHeader.h>
#include "generated/Generated.h"

/**
 * @class FilesPane
 * @brief `jam::PaneComponent` leaf that projects commit changed files or repository files into `Id::fileTree` for `jam::FileTreeComponent`.
 */
class FilesPane : public jam::PaneComponent,
                  private jam::Properties::Listener
{
public:
    /**
     * @brief Build-or-adopt constructor used when `HistoryView::createChild (UUID)` splits the matrix.
     * @param parentState  `MatrixComponent` state tree owning this pane row.
     * @param uuid         Unique pane identifier within `HistoryView`.
     */
    FilesPane (jam::Properties parentState, jam::UUID uuid);

    /**
     * @brief Adopt constructor used when `HistoryView::createChild (const Properties&)` restores a row.
     * @param existingState  Existing pane row `Properties` to adopt.
     */
    explicit FilesPane (jam::Properties existingState);

    /** @brief Detaches the `jam::Properties` listener from `getProperties().getRoot()`. */
    ~FilesPane() override;

    /**
     * @brief Paints the `jam::PaneComponent` border and browse-mode commit summary header.
     * @param g  Target graphics context.
     */
    void paint (jam::Graphics& g) override;

    /** @brief Lays out the `jam::PaneComponent` chrome and places `fileTree` inside `getContentBounds()`. */
    void resized() override;

    /**
     * @brief Repaints the border and active selection highlight when this pane gains keyboard focus.
     * @param cause  Reason for the focus change.
     */
    void focusGained (jam::Component::FocusChangeType cause) override;

    /**
     * @brief Repaints the border and clears the active selection highlight when this pane loses keyboard focus.
     * @param cause  Reason for the focus change.
     */
    void focusLost (jam::Component::FocusChangeType cause) override;

    /**
     * @brief Handles `h`/`j`/`k`, arrow keys, and `Return` for folder folding and row navigation.
     * @param key  Pressed key event.
     * @return True when consumed.
     */
    bool keyPressed (const jam::KeyPress& key) override;

private:
    /** @brief Configures `fileTree`, registers event listeners, and populates the initial file tree. */
    void initialise();

    /**
     * @brief Dispatches `getProperties().getRoot()` property changes through `events`.
     * @param tree      Changed `jam::Properties`.
     * @param property  Changed property identifier.
     */
    void propertyChanged (jam::Properties& tree, const jam::Identifier& property) override;

    /** @brief Populates the `navigation` and `events` dispatch maps. */
    void registerEvents();

    /** @brief Rebuilds the compacted `Id::fileTree` hierarchy from the active commit or `allFiles` tree. */
    void setTree();

    /**
     * @brief Collapses single-child directory chains in @p directoryTree in place.
     * @param directoryTree  Directory `jam::Properties` whose single-child chains are compacted.
     */
    static void compactSingleChildDirectories (jam::Properties& directoryTree);

    /**
     * @brief Returns the number of browse-mode commit summary rows drawn above `fileTree`.
     * @return `0` in inspect mode or without a commit, `2` when the commit has a body, or `1` otherwise.
     */
    int getHeaderRows() const noexcept;

    /**
     * @brief Maps a git single-letter status code (`A`, `M`, `D`, `R`, `?`, `U`) to its `map::IconId` and `map::ColourId`.
     * @param status  Git file status string.
     * @return Pair of `{ iconId, colourId }`.
     */
    static std::pair<int, int> getStatusPresentation (std::string_view status) noexcept;

    jam::FileTreeComponent fileTree;
    jam::Fuzzy::Slab fuzzySlab;
    jam::Function::Map<jam::Identifier, jam::Function::pointerCapacity, void (jam::Properties&)> events;
    jam::Function::Map<int, jam::Function::pointerCapacity, void ()> navigation;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (FilesPane)
};
