/**
 * @file SetupWizardView.h
 * @brief Guided first-time git and SSH setup pane.
 */

#pragma once
#include <JuceHeader.h>
#include "generated/Generated.h"

/**
 * @class SetupWizardView
 * @brief Renders the active `map::SetupStep` instructions inside a `jam::PaneComponent`.
 */
class SetupWizardView : public jam::PaneComponent,
                        private jam::Properties::Listener
{
public:
    /**
     * @brief Constructs the setup wizard bound to `TITModel::getProperties()`.
     * @param properties  Application properties holding `Id::setupStep`, `Id::gitEnvironment`, and `Id::publicKey`.
     */
    explicit SetupWizardView (jam::Properties properties);

    /** @brief Detaches the root state listener on destruction. */
    ~SetupWizardView() override;

    /**
     * @brief Paints the pane frame and delegates step lines to `TITStyle::drawTextLines()`.
     * @param g  Target graphics context.
     */
    void paint (jam::Graphics& g) override;

private:
    /**
     * @brief Repaints when setup step, environment, mode, error message, or public key changes.
     * @param tree      Modified `jam::Properties`.
     * @param property  Identifier of the changed property.
     */
    void propertyChanged (jam::Properties& tree, const jam::Identifier& property) override;
    /**
     * @brief Builds the display lines for the requested `map::SetupStep`.
     * @param step  Active `map::SetupStep` ordinal.
     * @return Ordered text lines with title at index `0`.
     */
    jam::Strings getStepLines (int step) const;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (SetupWizardView)
};
