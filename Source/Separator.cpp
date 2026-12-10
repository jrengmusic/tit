#include "Separator.h"

Separator::Separator()
{
    setOpaque (false);
    setInterceptsMouseClicks (false, false);
}

void Separator::paint (jam::Graphics& g)
{
    const auto& style { getStyle() };
    jam::String separator;

    for (int column { 0 }; column < getWidth(); ++column)
        separator += text::Header::separator;

    g.setColour (findColour (map::ColourId::headerViewSeparatorColourId));
    g.setFont (style.getMonoFont());
    g.drawText (separator, getLocalBounds(), juce::Justification::centredLeft);
}