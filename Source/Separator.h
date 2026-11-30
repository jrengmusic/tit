/**
 * @file Separator.h
 * @brief Horizontal rule component for terminal header and panel chrome.
 */

#pragma once
#include <JuceHeader.h>
#include "generated/Generated.h"

/**
 * @class Separator
 * @brief Stateless horizontal divider drawn with `text::Header::separator`.
 */
class Separator : public juce::Component
{
public:
    /** @brief Constructs the horizontal separator component. */
    Separator();

    /** @brief Default destructor. */
    ~Separator() override = default;

    /**
     * @brief Paints a full-width horizontal divider line.
     * @param g  Target graphics context.
     */
    void paint (juce::Graphics& g) override;

private:
    //==============================================================================
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (Separator)
};