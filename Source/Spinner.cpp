#include "Spinner.h"

Spinner::Spinner()
    : timer ([this]
    {
        frameIndex = (frameIndex + 1) % static_cast<int> (map::spinnerFrames.capacity);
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
    timer.startTimer (style.getMetric<int> (Id::spinnerInterval));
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
    const auto& style { static_cast<const jam::StyleCustom&> (getLookAndFeel()) };

    style.drawSpinner (g, getLocalBounds(), frameIndex, findColour (map::ColourId::consoleSpinnerColourId));
}

void Spinner::valueChanged (juce::Value& source)
{
    if (static_cast<bool> (source.getValue()))
        start();
    else
        stop();
}
