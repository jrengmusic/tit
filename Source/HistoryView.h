/**
 * @file HistoryView.h
 * @brief Two-pane vertical sliding window built directly on `jam::MatrixComponent`.
 */

#pragma once
#include <JuceHeader.h>
#include "generated/Generated.h"
#include "TITModel.h"
#include "TimelinePane.h"
#include "FilesPane.h"
#include "ViewerPane.h"
#include "SearchBar.h"
#include "CommitInspectModal.h"
#include "HelpModal.h"

/**
 * @class HistoryView
 * @brief Stateless `jam::MatrixComponent` hosting the two sliding History Explorer panes, `SearchBar`, and modals.
 */
class HistoryView : public jam::MatrixComponent
{
public:
    /**
     * @brief Constructs the two-pane History Explorer matrix over @p stateToUse.
     * @param modelToUse    Owning `TITModel` instance.
     * @param stateToUse    Root `TITModel::state` tree.
     * @param patchGetters  Getter registry of `TITGitProcessor::patch`.
     * @param patchEvents   Event registry of `TITGitProcessor::patch`.
     */
    HistoryView (TITModel& modelToUse, juce::ValueTree stateToUse,
                 jam::Registry::Getters& patchGetters, jam::Registry::Events& patchEvents);

    /** @brief Destructor detaching the `ValueTree` listener. */
    ~HistoryView() override;

    /** @brief Lays out the two-pane `MatrixComponent`, zoom override, `SearchBar`, and modal overlays. */
    void resized() override;

    /**
     * @brief Forwards keyboard focus to the active modal, `SearchBar`, or focused pane.
     * @param cause  Reason for the focus change.
     */
    void focusGained (FocusChangeType cause) override;

private:
    class PaneSlot;

    std::unique_ptr<jam::OwnedComponent> createChild (jam::UUID uuid) override;
    std::unique_ptr<jam::OwnedComponent> createChild (const juce::ValueTree& row) override;
    void valueTreePropertyChanged (juce::ValueTree& tree, const juce::Identifier& property) override;
    void registerEvents();
    void setPaneAssignments();
    void setPaneTitles();
    void setFocus();
    void setSplitProportion (float delta);
    void resetSplitProportion();
    bool isLeftPaneFocused() const noexcept;

    jam::Function::Map<juce::Identifier, jam::Function::pointerCapacity, void (juce::ValueTree&)> events;
    jam::Function::Map<int, jam::Function::pointerCapacity, void ()> navigation;
    juce::ValueTree rootState;
    jam::UUID leftUuid;
    jam::UUID rightUuid { jam::UUID::none() };
    TimelinePane timelinePane;
    FilesPane filesPane;
    ViewerPane viewerPane;
    SearchBar searchBar;
    CommitInspectModal commitModal;
    HelpModal helpModal;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (HistoryView)
};
