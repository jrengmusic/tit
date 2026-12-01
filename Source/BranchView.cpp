#include "BranchView.h"

BranchView::BranchView (juce::ValueTree stateToUse)
    : jam::Model::Component<BranchView> (stateToUse)
{
    setOpaque (false);
    setInterceptsMouseClicks (false, false);
    state.addListener (this);
    setWantsKeyboardFocus (true);
    addAndMakeVisible (details);
}

void BranchView::resized()
{
    details.setBounds (getLocalBounds());
}

void BranchView::focusGained (juce::Component::FocusChangeType)
{
    setFocus();
}

void BranchView::setFocus()
{
    if (static_cast<int> (state.getProperty (Id::focusedPane)) == map::Pane::records)
        grabKeyboardFocus();
    else
        details.grabKeyboardFocus();
}

juce::ValueTree BranchView::getBranch() const
{
    const auto branches { state.getChildWithName (jam::Format::toType (Id::branches)) };

    return branches.getChild (static_cast<int> (branches.getProperty (Id::selectedIndex)));
}

void BranchView::valueTreePropertyChanged (juce::ValueTree&, const juce::Identifier& property)
{
    const auto isShown { static_cast<int> (state.getProperty (Id::mode)) == map::EditorMode::branchPicker };

    if (isShown and (property == Id::selectedIndex or property == Id::mode))
        details.setText (getBranch().getProperty (Id::text).toString());

    if (property == Id::focusedPane and hasKeyboardFocus (true))
        setFocus();
}
