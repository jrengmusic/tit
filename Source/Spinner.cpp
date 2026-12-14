#include "Spinner.h"

Spinner::Spinner()
    : spinner ([this] { repaint(); })
{
    setOpaque (false);
    setInterceptsMouseClicks (false, false);
    setProperty (Id::value, jam::PropertyValue { false });
    getProperties().getValue (Id::value).addListener (this);
    setVisible (false);
}

Spinner::~Spinner()
{
    getProperties().getValue (Id::value).removeListener (this);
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

void Spinner::paint (jam::Graphics& g)
{
    spinner.draw (g, getStyle(), getLocalBounds());
}

void Spinner::valueChanged (jam::Value& source)
{
    if (jam::PropertyConvert::toBool (source.getValue()))
        start();
    else
        stop();
}
