/**
 * @file TITModel.h
 * @brief Runtime state model for TIT.
 */

#pragma once
#include <JuceHeader.h>
#include "generated/Generated.h"

/** @brief Runtime `jam::Model` (`TIT`) populated from `Source/parameters.md` and `map::Chain`. */
class TITModel : public jam::Model
{
public:
    /** @brief Default constructor initializing the model state */
    TITModel();
    /** @brief Destructor for TITModel instance cleanup */
    ~TITModel() override = default;

    /**
     * @brief Returns the active `TITModel` shared instance, or `nullptr` if none exists.
     * @return Active `TITModel` pointer, or `nullptr`.
     */
    static TITModel* getInstance() noexcept;
    /**
     * @brief Static accessor to retrieve the active commit from state
     * @param state The current root `jam::Properties`
     * @return jam::Properties containing the active commit
     */
    static jam::Properties getActiveCommit (const jam::Properties& state);
    /**
     * @brief Static accessor to retrieve the active file from state
     * @param state The current root `jam::Properties`
     * @return jam::Properties containing the active file
     */
    static jam::Properties getActiveFile (const jam::Properties& state);

    /**
     * @brief Replaces any existing child of `state` matching @p child's type and appends @p child.
     * @param child Child `jam::Properties` to store under `state`.
     */
    void setChild (jam::Properties child);
    /** @brief Resets all `Id::git` parameters except `Id::gitEnvironment` to their `Source/parameters.md` defaults. */
    void resetGit();

private:
    //==============================================================================
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (TITModel)
};
