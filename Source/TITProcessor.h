#pragma once
#include <JuceHeader.h>
#include "generated/Generated.h"
#include "TITModel.h"
#include "TITGitProcessor.h"

class TITProcessor
    : public jam::TerminalAppProcessor
    , private juce::ValueTree::Listener
{
public:
    TITProcessor();
    ~TITProcessor() override;

    void prepare() override;
    void releaseResources() override;
    jam::Model& getModel() noexcept override { return *model; }
    TITGitProcessor& getGit() noexcept { return git; }
    std::unique_ptr<juce::Component> createView() override;

private:
    void registerEvents();
    void setHeader();
    void setFooter();
    void setMenu();
    void setModeFromOperation();
    void valueTreePropertyChanged (juce::ValueTree& tree, const juce::Identifier& property) override;
    void valueTreeChildAdded (juce::ValueTree& parent, juce::ValueTree& child) override;

    jam::SharedInstance<TITModel> model { std::in_place };
    TITGitProcessor git;
    jam::Function::Map<juce::Identifier, jam::Function::pointerCapacity, void (juce::ValueTree&)> events;

    //==============================================================================
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (TITProcessor)
};
