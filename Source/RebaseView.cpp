#include "RebaseView.h"
#include "ListNavigation.h"
#include "TITStyle.h"

RebaseView::RebaseView (TITModel& modelToUse)
    : jam::PaneComponent (modelToUse, modelToUse.state.getChildWithName (jam::Identifier::toType (Id::rebase).toJuceIdentifier()))
{
    setWantsKeyboardFocus (true);
    list.setWantsKeyboardFocus (false);
    list.getViewport().setScrollBarsShown (true, false);
    list.setColour (map::ColourId::listBoxBackgroundColourId, juce::Colours::transparentBlack);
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

void RebaseView::focusGained (jam::Component::FocusChangeType cause)
{
    jam::PaneComponent::focusGained (cause);
    list.repaint();
}

void RebaseView::focusLost (jam::Component::FocusChangeType cause)
{
    jam::PaneComponent::focusLost (cause);
    list.repaint();
}

bool RebaseView::keyPressed (const jam::KeyPress& key)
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
    return model.state.getChildWithName (jam::Identifier::toType (Id::rebase).toJuceIdentifier()).getNumChildren();
}

void RebaseView::paintListBoxItem (int rowNumber, jam::Graphics& g, int width, int height, bool rowIsSelected)
{
    const auto rebase { model.state.getChildWithName (jam::Identifier::toType (Id::rebase).toJuceIdentifier()) };

    if (const auto commit { rebase.getChild (rowNumber) }; commit.isValid())
    {
        const auto& style { getStyle() };
        const auto gap { list.getViewport().isVerticalScrollBarShown() ? style.getScrollBarContentGap() : 0 };
        const jam::String action { commit.getProperty (Id::attribute.toJuceIdentifier()).toString() };
        const jam::String sha { commit.getProperty (Id::shortHash.toJuceIdentifier()).toString() };
        const jam::String subject { commit.getProperty (Id::value.toJuceIdentifier()).toString() };

        TITStyle::drawCommitRow (style, g, { 0, 0, jam::Math::max (0, width - gap), height },
                             action, style.getMetric<int> (Id::rebaseActionWidth), getActionColourId (action),
                             sha, style.getMetric<int> (Id::rebaseShaWidth),
                             subject, {}, rowIsSelected and hasKeyboardFocus (true));
    }
}

void RebaseView::selectedRowsChanged (int lastRowSelected)
{
    auto rebase { model.state.getChildWithName (jam::Identifier::toType (Id::rebase).toJuceIdentifier()) };

    if (lastRowSelected >= 0 and lastRowSelected < rebase.getNumChildren())
        rebase.setProperty (Id::selectedIndex.toJuceIdentifier(), lastRowSelected, nullptr);
}

void RebaseView::valueTreePropertyChanged (juce::ValueTree& tree, const juce::Identifier& property)
{
    if ((tree.hasType (jam::Identifier::toType (Id::rebase).toJuceIdentifier()) and jam::Identifier { property } == Id::selectedIndex)
        or (tree.hasType (jam::Identifier::toType (Id::commit).toJuceIdentifier()) and (jam::Identifier { property } == Id::attribute or jam::Identifier { property } == Id::text))
        or jam::Identifier { property } == Id::mode)
        setContent();
}

void RebaseView::valueTreeChildAdded (juce::ValueTree& parent, juce::ValueTree&)
{
    if (parent.hasType (jam::Identifier::toType (Id::rebase).toJuceIdentifier()))
        setContent();
}

void RebaseView::valueTreeChildRemoved (juce::ValueTree& parent, juce::ValueTree&, int)
{
    if (parent.hasType (jam::Identifier::toType (Id::rebase).toJuceIdentifier()))
        setContent();
}

void RebaseView::valueTreeChildOrderChanged (juce::ValueTree& parent, int, int)
{
    if (parent.hasType (jam::Identifier::toType (Id::rebase).toJuceIdentifier()))
        setContent();
}

void RebaseView::setContent()
{
    const auto rebase { model.state.getChildWithName (jam::Identifier::toType (Id::rebase).toJuceIdentifier()) };
    const auto count { rebase.getNumChildren() };

    list.updateContent();

    if (count > 0)
    {
        const auto selected { jam::Math::clip (static_cast<int> (rebase.getProperty (Id::selectedIndex.toJuceIdentifier(), 0)), 0, count - 1) };
        list.selectRow (selected, false, true);
    }

    list.repaint();
}

void RebaseView::moveSelection (int delta)
{
    auto rebase { model.state.getChildWithName (jam::Identifier::toType (Id::rebase).toJuceIdentifier()) };
    const auto count { rebase.getNumChildren() };

    if (count > 0)
    {
        const auto current { static_cast<int> (rebase.getProperty (Id::selectedIndex.toJuceIdentifier(), 0)) };
        rebase.setProperty (Id::selectedIndex.toJuceIdentifier(), jam::Math::clip (current + delta, 0, count - 1), nullptr);
    }
}

int RebaseView::getActionColourId (const jam::String& action)
{
    static const jam::HashMap<jam::String, int> actionColours {
        { text::Rebase::drop, map::ColourId::textEditorRemovedColourId },
        { text::Rebase::squash, map::ColourId::textEditorModifiedColourId },
        { text::Rebase::fixup, map::ColourId::textEditorModifiedColourId },
        { text::Rebase::reword, map::ColourId::ansiColour6ColourId },
    };

    return actionColours.contains (action) ? actionColours.at (action) : static_cast<int> (map::TerminalColourId::consoleSuccessColourId);
}
