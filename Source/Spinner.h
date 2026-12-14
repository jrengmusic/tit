/**
 * @file Spinner.h
 * @brief Animated Braille activity indicator for asynchronous git operations.
 */

#pragma once
#include <JuceHeader.h>

/**
 * @class Spinner
 * @brief `jam::Component` animated spinner driven by a boolean `jam::Value`.
 */
class Spinner
    : public jam::Component
    , private jam::Value::Listener
{
public:
    /** @brief Constructs the spinner and registers its activity value listener. */
    Spinner();

    /** @brief Detaches the value listener. */
    ~Spinner() override;

    /**
     * @brief Paints the current Braille spinner frame. The spinner is visible only while active.
     * @param g  Target graphics context.
     */
    void paint (jam::Graphics& g) override;

private:
    /** @brief Shows the spinner and starts the animation. */
    void start();

    /** @brief Stops the animation and hides the spinner. */
    void stop();

    void valueChanged (jam::Value& source) override;

    jam::Spinner spinner;

    //==============================================================================
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (Spinner)
};
