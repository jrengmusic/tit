#include "RebaseView.h"
#include "ListNavigation.h"
#include "TITStyle.h"

RebaseView::RebaseView (TITModel& modelToUse)
    : jam::PaneComponent (modelToUse, modelToUse.state.getChildWithName (jam::Format::toType (Id::rebase)))
{
    setWantsKeyboardFocus (true);
    list.setRowHeight (jam::StyleManager::getInstance()->getMetrics<int> (jam::CssDocument::getSheetType (files::styleSheet), Id::listRowHeight));
    list.setWantsKeyboardFocus (false);
    list.getViewport()->setScrollBarsShown (true, false);
    list.setColour (juce::ListBox::backgroundColourId, juce::Colours::transparentBlack);
    addAndMakeVisible (list);

    model.state.addListener (this);
    setContent();
}

RebaseView::~RebaseView()
{
    model.state.removeListener (this);
}

void RebaseView::resized()
{
    jam::PaneComponent::resized();
    list.setBounds (getContentBounds());
}

void RebaseView::focusGained (juce::Component::FocusChangeType cause)
{
    jam::PaneComponent::focusGained (cause);
    list.repaint();
}

void RebaseView::focusLost (juce::Component::FocusChangeType cause)
{
    jam::PaneComponent::focusLost (cause);
    list.repaint();
}

bool RebaseView::keyPressed (const juce::KeyPress& key)
{
    if (const auto delta { ListNavigation::getRowDelta (key) }; delta != 0)
    {
        moveSelection (delta);
        return true;
    }

    return false;
}

int RebaseView::getNumRows()
{
    return model.state.getChildWithName (jam::Format::toType (Id::rebase)).getNumChildren();
}

void RebaseView::paintListBoxItem (int rowNumber, juce::Graphics& g, int width, int height, bool rowIsSelected)
{
    const auto rebase { model.state.getChildWithName (jam::Format::toType (Id::rebase)) };

    if (const auto commit { rebase.getChild (rowNumber) }; commit.isValid())
    {
        const auto& style { static_cast<const TITStyle&> (getLookAndFeel()) };
        const auto gap { list.getViewport()->isVerticalScrollBarShown() ? style.getScrollBarContentGap() : 0 };
        const auto action { commit.getProperty (Id::attribute).toString() };
        const auto sha { commit.getProperty (Id::shortHash).toString() };
        const auto subject { commit.getProperty (Id::value).toString() };

        style.drawCommitRow (g, { 0, 0, juce::jmax (0, width - gap), height },
                             action, style.getMetric (Id::rebaseActionWidth), getActionColourId (action),
                             sha, style.getMetric (Id::rebaseShaWidth),
                             subject, {}, rowIsSelected and hasKeyboardFocus (true));
    }
}

void RebaseView::selectedRowsChanged (int lastRowSelected)
{
    auto rebase { model.state.getChildWithName (jam::Format::toType (Id::rebase)) };

    if (lastRowSelected >= 0 and lastRowSelected < rebase.getNumChildren())
        rebase.setProperty (Id::selectedIndex, lastRowSelected, nullptr);
}

void RebaseView::valueTreePropertyChanged (juce::ValueTree& tree, const juce::Identifier& property)
{
    if ((tree.hasType (jam::Format::toType (Id::rebase)) and property == Id::selectedIndex)
        or (tree.hasType (jam::Format::toType (Id::commit)) and (property == Id::attribute or property == Id::text))
        or property == Id::mode)
        setContent();
}

void RebaseView::valueTreeChildAdded (juce::ValueTree& parent, juce::ValueTree&)
{
    if (parent.hasType (jam::Format::toType (Id::rebase)))
        setContent();
}

void RebaseView::valueTreeChildRemoved (juce::ValueTree& parent, juce::ValueTree&, int)
{
    if (parent.hasType (jam::Format::toType (Id::rebase)))
        setContent();
}

void RebaseView::valueTreeChildOrderChanged (juce::ValueTree& parent, int, int)
{
    if (parent.hasType (jam::Format::toType (Id::rebase)))
        setContent();
}

void RebaseView::setContent()
{
    const auto rebase { model.state.getChildWithName (jam::Format::toType (Id::rebase)) };
    const auto count { rebase.getNumChildren() };

    list.updateContent();

    if (count > 0)
    {
        const auto selected { juce::jlimit (0, count - 1, static_cast<int> (rebase.getProperty (Id::selectedIndex, 0))) };
        list.selectRow (selected, false, true);
    }

    list.repaint();
}

void RebaseView::moveSelection (int delta)
{
    auto rebase { model.state.getChildWithName (jam::Format::toType (Id::rebase)) };
    const auto count { rebase.getNumChildren() };

    if (count > 0)
    {
        const auto current { static_cast<int> (rebase.getProperty (Id::selectedIndex, 0)) };
        rebase.setProperty (Id::selectedIndex, juce::jlimit (0, count - 1, current + delta), nullptr);
    }
}
int RebaseView::getActionColourId (const juce::String& action)
{
    static const jam::HashMap<juce::String, int> actionColours {
        { text::Rebase::drop, map::ColourId::textEditorRemovedColourId },
        { text::Rebase::squash, map::ColourId::textEditorModifiedColourId },
        { text::Rebase::fixup, map::ColourId::textEditorModifiedColourId },
        { text::Rebase::reword, map::ColourId::ansiColour6ColourId },
    };

    return actionColours.contains (action) ? actionColours.at (action) : static_cast<int> (map::ColourId::consoleSuccessColourId);
}
