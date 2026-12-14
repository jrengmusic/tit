/**
 * @file HistoryView.h
 * @brief Two-pane sliding `jam::MatrixComponent` history explorer for TIT.
 */

#pragma once
#include <JuceHeader.h>
#include "generated/Generated.h"
#include "TimelinePane.h"
#include "FilesPane.h"
#include "ViewerPane.h"

#include "CommitInspectModal.h"
#include "HelpModal.h"

/**
 * @class HistoryView
 * @brief Stateless `jam::MatrixComponent` orchestrator hosting `TimelinePane`, `FilesPane`, and `ViewerPane` directly across `browse` and `inspect` states.
 */
class HistoryView : public jam::MatrixComponent
{
public:
    /**
     * @brief Constructs the two-pane history matrix and binds its panes and modals to @p properties.
     * @param properties    Shared application properties owning `Id::historyMatrix` and history state properties.
     * @param patchGetters  Lock-free PTY getters forwarded to `ViewerPane`.
     * @param patchEvents   PTY event map forwarded to `ViewerPane`.
     */
    HistoryView (jam::Properties properties, jam::TerminalProcessor::Getters& patchGetters, jam::Registry::Events& patchEvents);

    /** @brief Detaches the `jam::Properties` listener from `getProperties().getRoot()`. */
    ~HistoryView() override;

    /** @brief Lays out the active two-pane split (or zoomed pane), `searchBar`, and active modal overlay. */
    void resized() override;

    /** @brief Relays out panes and overlays when StyleSheet metrics or border insets change. */
    void styleSheetChanged() override;

    /** @brief Transfers keyboard focus to the active pane as soon as `HistoryView` becomes visible. */
    void visibilityChanged() override;

    /**
     * @brief Routes keyboard focus to the active modal, `searchBar`, or focused pane.
     * @param cause  Reason for the focus change.
     */
    void focusGained (jam::Component::FocusChangeType cause) override;

private:
    /**
     * @brief Creates the `FilesPane` child during the initial `split (Id::right)` call.
     * @param uuid  Generated pane identifier.
     * @return Newly constructed `FilesPane`.
     */
    std::unique_ptr<jam::OwnedComponent> createChild (jam::UUID uuid) override;

    /**
     * @brief Adopts an existing `FilesPane` row from state.
     * @param row  Existing pane row `jam::Properties`.
     * @return Newly constructed `FilesPane`.
     */
    std::unique_ptr<jam::OwnedComponent> createChild (const jam::Properties& row) override;

    /**
     * @brief Syncs `MatrixComponent` focused-child changes with `getProperties().getRoot()` (`Id::focusedPane`) and dispatches `events`.
     * @param tree      Changed `jam::Properties`.
     * @param property  Changed property identifier.
     */
    void propertyChanged (jam::Properties& tree, const jam::Identifier& property) override;

    /** @brief Populates the `navigation` and `events` dispatch maps. */
    void registerEvents();

    /** @brief Binds the `EDGE` head and tail children to `(TimelinePane, FilesPane)` in `browse` or `(FilesPane, ViewerPane)` in `inspect`. */
    void setPaneAssignments();

    /** @brief Updates the active left and right pane border titles from the selected commit, file, and diff mode. */
    void setPaneTitles();

    /** @brief Directs keyboard focus to the active modal, `searchBar`, or focused `PaneComponent`. */
    void setFocus();

    /**
     * @brief Shifts the `EDGE` split proportion by @p delta clamped to `minLeftWidth` and `minRightWidth`.
     * @param delta  Signed proportion delta.
     */
    void setSplitProportion (float delta);

    /** @brief Resets the `EDGE` split proportion to `MatrixComponent::defaultProportion`. */
    void resetSplitProportion();

    /**
     * @brief Returns true when the currently focused `map::Pane` occupies the left slot of the active `HistoryState`.
     * @return True when the left pane holds logical focus.
     */
    bool isLeftPaneFocused() const noexcept;

    jam::Function::Map<jam::Identifier, jam::Function::pointerCapacity, void (jam::Properties&)> events;
    jam::Function::Map<int, jam::Function::pointerCapacity, void ()> navigation;
    jam::UUID timelineUuid;
    jam::UUID filesUuid { jam::UUID::none() };
    jam::UUID viewerUuid;
    jam::SearchBar searchBar;
    CommitInspectModal commitModal;
    HelpModal helpModal;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (HistoryView)
};
