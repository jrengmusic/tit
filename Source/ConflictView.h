/**
 * @file ConflictView.h
 * @brief Four-pane merge conflict resolver built on `jam::MatrixComponent`.
 */

#pragma once
#include <JuceHeader.h>
#include "generated/Generated.h"
#include "TITModel.h"

/**
 * @class ConflictView
 * @brief Displays conflicted files alongside Base, Ours, and Theirs read-only version panes.
 */
class ConflictView : public jam::MatrixComponent
{
public:
    static constexpr int numPanes { static_cast<int> (map::ConflictPane::theirs) + 1 }; ///< Total panes (files + 3 versions).
    static constexpr int numVersions { static_cast<int> (map::ConflictPane::theirs) - static_cast<int> (map::ConflictPane::base) + 1 }; ///< Number of conflict version panes.

    using VersionGetters = std::array<std::reference_wrapper<jam::TerminalProcessor::Getters>, numVersions>; ///< Per-version PTY getter registries.
    using VersionEvents = std::array<std::reference_wrapper<jam::Registry::Events>, numVersions>;   ///< Per-version PTY event registries.

    /**
     * @brief Constructs the conflict resolver view bound to the model and version PTY channels.
     * @param modelToUse    Application model holding `Id::conflict` and `Id::conflictMatrix`.
     * @param gettersToUse  Getter registries for Base, Ours, and Theirs console views.
     * @param eventsToUse   Event registries for Base, Ours, and Theirs console views.
     */
    ConflictView (TITModel& modelToUse, VersionGetters gettersToUse, VersionEvents eventsToUse);

    /** @brief Detaches the root state listener on destruction. */
    ~ConflictView() override;

    /** @brief Syncs active pane keyboard focus when the view becomes visible. */
    void visibilityChanged() override;

    /**
     * @brief Forwards keyboard focus to the active conflict pane.
     * @param cause  Reason for the focus change.
     */
    void focusGained (juce::Component::FocusChangeType cause) override;

    /**
     * @brief Returns the currently selected conflicted file entry.
     * @return Selected file `juce::ValueTree`, or invalid when empty.
     */
    juce::ValueTree getFile() const;

private:
    class FilesPane;
    class VersionPane;

    /**
     * @brief Creates the next version pane when splitting a new matrix cell.
     * @param uuid  Unique identifier assigned by `jam::MatrixComponent`.
     * @return Newly constructed version pane.
     */
    std::unique_ptr<jam::OwnedComponent> createChild (jam::UUID uuid) override;

    /**
     * @brief Reconstructs a version pane from an existing matrix row.
     * @param row  Persisted matrix child `juce::ValueTree`.
     * @return Reconstructed version pane.
     */
    std::unique_ptr<jam::OwnedComponent> createChild (const juce::ValueTree& row) override;

    /**
     * @brief Bridges `Id::focusedPane` updates between `Id::conflictMatrix` and `TITModel::state`.
     * @param tree      Modified `juce::ValueTree`.
     * @param property  Identifier of the changed property.
     */
    void valueTreePropertyChanged (juce::ValueTree& tree, const juce::Identifier& property) override;

    /** @brief Applies keyboard focus to the child pane matching `Id::focusedPane`. */
    void setFocus();

    VersionGetters versionGetters;
    VersionEvents versionEvents;
    int nextVersionIndex { 0 };
    jam::UUID filesUuid;
    std::array<jam::UUID, numVersions> versionUuids { jam::UUID::none(), jam::UUID::none(), jam::UUID::none() };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (ConflictView)
};
