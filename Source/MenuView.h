#pragma once
#include <JuceHeader.h>
#include "generated/Generated.h"
#include "TITModel.h"

class MenuView
    : public juce::Component
    , public jam::Model::Component<MenuView>
    , private juce::ListBoxModel
    , private juce::ValueTree::Listener
{
public:
    MenuView();
    ~MenuView() override;

    void resized() override;
    bool keyPressed (const juce::KeyPress& key) override;

private:
    int getNumRows() override;
    void paintListBoxItem (int rowNumber, juce::Graphics& g, int width, int height, bool rowIsSelected) override;
    void valueTreePropertyChanged (juce::ValueTree& tree, const juce::Identifier& property) override;
    void valueTreeChildAdded (juce::ValueTree& parent, juce::ValueTree& child) override;
    void valueTreeChildRemoved (juce::ValueTree& parent, juce::ValueTree& child, int index) override;

    void moveSelection (int delta);
    void syncList();

    juce::ListBox list { {}, this };

    //==============================================================================
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MenuView)
};