/**
 * @file Spinner.h
 * @brief Animated Braille activity indicator for asynchronous git operations.
 */

#pragma once
#include <JuceHeader.h>
#include "generated/Generated.h"

/**
 * @class Spinner
 * @brief `jam::Model::Object` animated spinner driven by a boolean `juce::Value`.
 */
class Spinner
    : public juce::Component
    , public jam::Model::Object
    , private juce::Value::Listener
{
public:
    /** @brief Constructs the spinner and registers its activity value listener. */
    Spinner();

    /** @brief Detaches the value listener. */
    ~Spinner() override;

    /**
     * @brief Returns the `juce::Value` controlling spinner active state.
     * @return Reference to the boolean activity value.
     */
    juce::Value& getValueObject() noexcept override;

    /**
     * @brief Paints the current Braille spinner frame. The spinner is visible only while active.
     * @param g  Target graphics context.
     */
    void paint (juce::Graphics& g) override;

private:
    /** @brief Shows the spinner and starts the animation. */
    void start();

    /** @brief Stops the animation and hides the spinner. */
    void stop();

    void valueChanged (juce::Value& source) override;

    juce::Value value;
    /** @brief Animation of this component. Each frame repaints it. */
    jam::Spinner spinner;

    //==============================================================================
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (Spinner)
};
