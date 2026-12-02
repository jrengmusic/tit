/**
 * @file FilesPane.h
 * @brief Changed-files and full-tree `jam::PaneComponent` for the TIT history explorer.
 */

#pragma once
#include <JuceHeader.h>
#include "generated/Generated.h"
#include "TITModel.h"

/**
 * @class FilesPane
 * @brief `jam::PaneComponent` leaf that projects commit changed files or repository files into `Id::fileTree` for `jam::FileTreeComponent`.
 */
class FilesPane : public jam::PaneComponent,
                  private juce::ValueTree::Listener
{
public:
    /**
     * @brief Build-or-adopt constructor used when `HistoryView::createChild (UUID)` splits the matrix.
     * @param modelToUse   Owning `jam::Model` whose `state` holds commits, file lists, and filter state.
     * @param parentState  `MatrixComponent` state tree owning this pane row.
     * @param uuid         Unique pane identifier within `HistoryView`.
     */
    FilesPane (jam::Model& modelToUse, juce::ValueTree parentState, jam::UUID uuid);

    /**
     * @brief Adopt constructor used when `HistoryView::createChild (const ValueTree&)` restores a row.
     * @param modelToUse     Owning `jam::Model`.
     * @param existingState  Existing pane row `ValueTree` to adopt.
     */
    FilesPane (jam::Model& modelToUse, juce::ValueTree existingState);

    /** @brief Detaches the `ValueTree` listener from `model.state`. */
    ~FilesPane() override;

    /**
     * @brief Paints the `jam::PaneComponent` border and browse-mode commit summary header.
     * @param g  Target graphics context.
     */
    void paint (juce::Graphics& g) override;

    /** @brief Lays out the `jam::PaneComponent` chrome and places `fileTree` inside `getContentBounds()`. */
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
     * @brief Handles `h`/`j`/`k`, arrow keys, and `Return` for folder folding and row navigation.
     * @param key  Pressed key event.
     * @return True when consumed.
     */
    bool keyPressed (const juce::KeyPress& key) override;

private:
    /** @brief Configures `fileTree`, registers event listeners, and populates the initial file tree. */
    void initialise();

    /**
     * @brief Dispatches `model.state` property changes through `events`.
     * @param tree      Changed `ValueTree`.
     * @param property  Changed property identifier.
     */
    void valueTreePropertyChanged (juce::ValueTree& tree, const juce::Identifier& property) override;

    /** @brief Populates the `navigation` and `events` dispatch maps. */
    void registerEvents();

    /** @brief Rebuilds the compacted `Id::fileTree` hierarchy from the active commit or `allFiles` tree. */
    void setTree();

    /**
     * @brief Collapses single-child directory chains in @p directoryTree in place.
     * @param directoryTree  Directory `ValueTree` whose single-child chains are compacted.
     */
    static void compactSingleChildDirectories (juce::ValueTree& directoryTree);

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
    static std::pair<int, int> getStatusPresentation (const juce::String& status) noexcept;

    jam::FileTreeComponent fileTree;
    jam::Fuzzy::Slab fuzzySlab;
    jam::Function::Map<juce::Identifier, jam::Function::pointerCapacity, void (juce::ValueTree&)> events;
    jam::Function::Map<int, jam::Function::pointerCapacity, void ()> navigation;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (FilesPane)
};
