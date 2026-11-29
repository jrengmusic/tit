#include "Separator.h"

Separator::Separator()
{
    setOpaque (false);
    setInterceptsMouseClicks (false, false);
}

void Separator::paint (juce::Graphics& g)
{
    const auto& style { static_cast<const jam::StyleCustom&> (getLookAndFeel()) };

    g.setColour (findColour (map::ColourId::headerViewSeparatorColourId));
    g.setFont (juce::Font { style.getMonoFont() });
    g.drawText (juce::String::repeatedString (juce::String::fromUTF8 (text::Header::separator), getWidth()),
                getLocalBounds(), juce::Justification::centredLeft, false);
}