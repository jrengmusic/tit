#pragma once
#include <JuceHeader.h>
#include "generated/Generated.h"

class Spinner
    : public juce::Component
    , public jam::Model::Object
    , private juce::Value::Listener
{
public:
    Spinner();
    ~Spinner() override;

    juce::Value& getValueObject() noexcept override;
    void start();
    void stop();
    void paint (juce::Graphics& g) override;

private:
    void valueChanged (juce::Value& source) override;

    juce::Value value;
    int frameIndex { 0 };
    juce::TimedCallback timer;

    //==============================================================================
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (Spinner)
};
