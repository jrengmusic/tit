#include "Spinner.h"

Spinner::Spinner()
    : spinner ([this] { repaint(); })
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
    setVisible (true);
    spinner.start();
}

void Spinner::stop()
{
    spinner.stop();
    setVisible (false);
}

void Spinner::paint (juce::Graphics& g)
{
    spinner.draw (g, static_cast<const jam::StyleCustom&> (getLookAndFeel()), getLocalBounds());
}

void Spinner::valueChanged (juce::Value& source)
{
    if (static_cast<bool> (source.getValue()))
        start();
    else
        stop();
}
