/**
 * @file SetupWizardView.h
 * @brief Guided first-time git and SSH setup pane.
 */

#pragma once
#include <JuceHeader.h>
#include "generated/Generated.h"
#include "TITModel.h"

/**
 * @class SetupWizardView
 * @brief Renders the active `map::SetupStep` instructions inside a `jam::PaneComponent`.
 */
class SetupWizardView : public jam::PaneComponent,
                        private juce::ValueTree::Listener
{
public:
    /**
     * @brief Constructs the setup wizard bound to `TITModel::state`.
     * @param modelToUse  Application model holding `Id::setupStep`, `Id::gitEnvironment`, and `Id::publicKey`.
     */
    explicit SetupWizardView (TITModel& modelToUse);

    /** @brief Detaches the root state listener on destruction. */
    ~SetupWizardView() override;

    /**
     * @brief Paints the pane frame and delegates step lines to `TITStyle::drawTextLines()`.
     * @param g  Target graphics context.
     */
    void paint (juce::Graphics& g) override;

private:
    /**
     * @brief Repaints when setup step, environment, mode, error message, or public key changes.
     * @param tree      Modified `juce::ValueTree`.
     * @param property  Identifier of the changed property.
     */
    void valueTreePropertyChanged (juce::ValueTree& tree, const juce::Identifier& property) override;

    /**
     * @brief Builds the display lines for the requested `map::SetupStep`.
     * @param step  Active `map::SetupStep` ordinal.
     * @return Ordered text lines with title at index `0`.
     */
    juce::StringArray getStepLines (int step) const;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (SetupWizardView)
};
