/**
 * @file BranchView.h
 * @brief Two-pane branch picker view built on `jam::MatrixComponent`.
 */

#pragma once
#include <JuceHeader.h>
#include "generated/Generated.h"
#include "TITModel.h"
#include "TextView.h"

/**
 * @class BranchView
 * @brief Hosts the branch list pane and details pane inside a `jam::MatrixComponent` split layout.
 */
class BranchView : public jam::MatrixComponent
{
public:
    /**
     * @brief Constructs the branch picker bound to the shared `TITModel`.
     * @param modelToUse  Application model holding `Id::branches` and `Id::branchMatrix`.
     */
    explicit BranchView (TITModel& modelToUse);

    /** @brief Detaches the root state listener on destruction. */
    ~BranchView() override;

    /** @brief Syncs active pane keyboard focus when the view becomes visible. */
    void visibilityChanged() override;

    /**
     * @brief Forwards keyboard focus to the active child pane.
     * @param cause  Reason for the focus change.
     */
    void focusGained (juce::Component::FocusChangeType cause) override;

    /**
     * @brief Returns the currently selected branch child from `Id::branches`.
     * @return Selected branch `juce::ValueTree`, or invalid when empty.
     */
    juce::ValueTree getBranch() const;

    static constexpr int numPanes { 2 }; ///< Number of panes in the branch picker layout.

private:
    class ListPane;
    class DetailsPane;

    /**
     * @brief Creates the details pane when splitting a new matrix cell.
     * @param uuid  Unique identifier assigned by `jam::MatrixComponent`.
     * @return Newly constructed details pane.
     */
    std::unique_ptr<jam::OwnedComponent> createChild (jam::UUID uuid) override;

    /**
     * @brief Reconstructs the details pane from an existing matrix row.
     * @param row  Persisted matrix child `juce::ValueTree`.
     * @return Reconstructed details pane.
     */
    std::unique_ptr<jam::OwnedComponent> createChild (const juce::ValueTree& row) override;

    /**
     * @brief Bridges `Id::focusedPane` updates between `Id::branchMatrix` and `TITModel::state`.
     * @param tree      Modified `juce::ValueTree`.
     * @param property  Identifier of the changed property.
     */
    void valueTreePropertyChanged (juce::ValueTree& tree, const juce::Identifier& property) override;

    /** @brief Applies keyboard focus to the child pane matching `Id::focusedPane`. */
    void setFocus();

    jam::UUID listUuid;
    jam::UUID detailsUuid { jam::UUID::none() };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (BranchView)
};
