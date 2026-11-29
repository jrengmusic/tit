#pragma once
#include <JuceHeader.h>
#include "generated/Generated.h"
#include "TITProcessor.h"
#include "TITStyle.h"
#include "BannerView.h"
#include "MenuView.h"
#include "Separator.h"
#include "Spinner.h"

class TITView : public jam::TerminalView
{
public:
    explicit TITView (TITProcessor& processorToUse);
    ~TITView() override = default;

    void paint (juce::Graphics& g) override;
    void resized() override;
    bool keyPressed (const juce::KeyPress& key) override;
    void fileChanged (const juce::File& file, jam::File::Watcher::Event event) override;

private:
    bool isSpaceAvailable() const;
    void registerEvents();
    void setRepoRows (bool isRepo);
    void valueTreePropertyChanged (juce::ValueTree& tree, const juce::Identifier& property) override;

    std::unique_ptr<jam::ViewPanel> panel;
    std::unique_ptr<jam::ViewPanel> editor;
    jam::Function::Map<juce::Identifier, jam::Function::pointerCapacity, void (juce::ValueTree&)> events;

    //==============================================================================
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (TITView)
};