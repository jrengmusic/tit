#include "Spinner.h"

Spinner::Spinner()
    : timer ([this]
    {
        const auto frames { juce::String::fromUTF8 (text::Header::spinnerFrames) };

        if (frames.isNotEmpty())
            frameIndex = (frameIndex + 1) % frames.length();

        repaint();
    })
{
    setOpaque (false);
    setInterceptsMouseClicks (false, false);
    value.addListener (this);
}

Spinner::~Spinner()
{
    value.removeListener (this);
}

juce::Value& Spinner::getValueObject() noexcept
{
    return value;
}

void Spinner::start()
{
    const auto& style { static_cast<const jam::StyleCustom&> (getLookAndFeel()) };

    setVisible (true);
    timer.startTimer (style.getMetric (Id::spinnerInterval));
    repaint();
}

void Spinner::stop()
{
    timer.stopTimer();
    frameIndex = 0;
    setVisible (false);
}

void Spinner::paint (juce::Graphics& g)
{
    const auto frames { juce::String::fromUTF8 (text::Header::spinnerFrames) };

    if (frames.isNotEmpty())
    {
        const auto& style { static_cast<const jam::StyleCustom&> (getLookAndFeel()) };
        const auto index { frameIndex % frames.length() };

        g.setColour (findColour (map::ColourId::headerViewAccentColourId));
        g.setFont (juce::Font { style.getMonoBoldFont() });
        g.drawText (frames.substring (index, index + 1), getLocalBounds(), juce::Justification::centredLeft, false);
    }
}

void Spinner::valueChanged (juce::Value& source)
{
    if (static_cast<bool> (source.getValue()))
        start();
    else
        stop();
}
