/**
 * @file ConflictView.h
 * @brief Four-pane merge conflict resolver built on `jam::MatrixComponent`.
 */

#pragma once
#include <jam.h>
#include "generated/Generated.h"

/**
 * @class ConflictView
 * @brief Displays Ours and Theirs conflict file lists above their read-only version preview panes.
 */
class ConflictView : public jam::MatrixComponent
{
public:
    /** @brief Constant defining the total number of panes in the conflict view. */
    static constexpr int numPanes { static_cast<int> (map::ConflictPane::theirsPreview) + 1 };
    /** @brief Constant defining the number of conflict sides (Ours and Theirs) available for comparison. */
    static constexpr int numVersions { static_cast<int> (map::ConflictPane::theirsFiles) - static_cast<int> (map::ConflictPane::oursFiles) + 1 };

    /**
     * @brief Type alias representing an array of reference wrappers to version getter registries.
     * Used to manage PTY getters for each version pane.
     */
    using VersionGetters = std::array<std::reference_wrapper<jam::TerminalProcessor::Getters>, numVersions>; ///< Per-version PTY getter registries.
    /**
     * @brief Type alias representing an array of reference wrappers to version event registries.
     * Used to manage PTY events for each version pane.
     */
    using VersionEvents = std::array<std::reference_wrapper<jam::Registry::Events>, numVersions>;   ///< Per-version PTY event registries.

    /**
     * @brief Constructs the conflict resolver view bound to the model and version PTY channels.
     * @param properties    Application properties holding `Id::conflict` and `Id::conflictMatrix`.
     * @param gettersToUse  Getter registries for Ours and Theirs console views.
     * @param eventsToUse   Event registries for Ours and Theirs console views.
     */
    ConflictView (jam::Properties properties, VersionGetters gettersToUse, VersionEvents eventsToUse);

    /** @brief Detaches the root state listener on destruction. */
    ~ConflictView() override;

    /** @brief Syncs active pane keyboard focus when the view becomes visible. */
    void visibilityChanged() override;

    /**
     * @brief Forwards keyboard focus to the active conflict pane.
     * @param cause  Reason for the focus change.
     */
    void focusGained (jam::Component::FocusChangeType cause) override;

    /**
     * @brief Returns the currently selected conflicted file entry.
     * @return Selected file `jam::Properties`, or invalid when empty.
     */
    jam::Properties getFile() const;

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
     * @param row  Persisted matrix child `jam::Properties`.
     * @return Reconstructed version pane.
     */
    std::unique_ptr<jam::OwnedComponent> createChild (const jam::Properties& row) override;

    /**
     * @brief Bridges `Id::focusedPane` updates between `Id::conflictMatrix` and `TITModel::getProperties()`.
     * @param tree      Modified `jam::Properties`.
     * @param property  Identifier of the changed property.
     */
    void propertyChanged (jam::Properties& tree, const jam::Identifier& property) override;

    /** @brief Applies keyboard focus to the child pane matching `Id::focusedPane`. */
    void setFocus();

    int getNextPaneIndex() const noexcept;

    /** @brief Member variable storing the getter registries for all versions. */
    VersionGetters versionGetters;
    /** @brief Member variable storing the event registries for all versions. */
    VersionEvents versionEvents;
    /** @brief Member array storing unique identifiers for each pane. */
    std::array<jam::UUID, numPanes> paneUuids { jam::UUID::none(), jam::UUID::none(), jam::UUID::none(), jam::UUID::none() };
    JAM_DECLARE_NON_COPYABLE (ConflictView)
};
