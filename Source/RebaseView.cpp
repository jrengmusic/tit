#include "RebaseView.h"
#include "ListNavigation.h"
#include "TITStyle.h"

RebaseView::RebaseView (jam::Properties properties)
    : jam::PaneComponent (properties.getChildWithName (jam::Identifier::toType (Id::rebase)))
{
    setWantsKeyboardFocus (true);
    list.setWantsKeyboardFocus (false);
    list.getViewport().setScrollBarsShown (true, false);
    list.setColour (map::ColourId::listBoxBackgroundColourId, jam::Colour {});
    addAndMakeVisible (list);

    getProperties().getRoot().addListener (this);
    setContent();
}

RebaseView::~RebaseView()
{
    getProperties().getRoot().removeListener (this);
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
    return getProperties().getNumChildren();
}

void RebaseView::paintListBoxItem (int rowNumber, jam::Graphics& g, int width, int height, bool rowIsSelected)
{
    if (const auto commit { getProperties().getChild (rowNumber) }; commit.isValid())
    {
        const auto& style { getStyle() };
        const auto gap { list.getViewport().isVerticalScrollBarShown() ? style.getScrollBarContentGap() : 0 };
        const auto action { jam::PropertyConvert::toString (commit.getProperty (Id::attribute)) };
        const auto sha { jam::PropertyConvert::toString (commit.getProperty (Id::shortHash)) };
        const auto subject { jam::PropertyConvert::toString (commit.getProperty (Id::text)).upTo (jam::String::charToString (Chars::newline), false) };

        TITStyle::drawCommitRow (style, g, { 0, 0, std::max (0, width - gap), height },
                             action, style.getMetric<int> (Id::rebaseActionWidth), getActionColourId (action),
                             sha, style.getMetric<int> (Id::rebaseShaWidth),
                             subject, {}, rowIsSelected and hasKeyboardFocus (true));
    }
}

void RebaseView::selectedRowsChanged (int lastRowSelected)
{
    auto rebase { getProperties() };

    if (lastRowSelected >= 0 and lastRowSelected < rebase.getNumChildren())
        rebase.setProperty (Id::selectedIndex, lastRowSelected);
}

void RebaseView::propertyChanged (jam::Properties& tree, const jam::Identifier& property)
{
    if ((tree.hasType (jam::Identifier::toType (Id::rebase)) and property == Id::selectedIndex)
        or (tree.hasType (jam::Identifier::toType (Id::commit)) and (property == Id::attribute or property == Id::text))
        or property == Id::mode)
        setContent();
}

void RebaseView::childAdded (jam::Properties& parent, jam::Properties&)
{
    if (parent.hasType (jam::Identifier::toType (Id::rebase)))
        setContent();
}

void RebaseView::childRemoved (jam::Properties& parent, jam::Properties&, int)
{
    if (parent.hasType (jam::Identifier::toType (Id::rebase)))
        setContent();
}

void RebaseView::childOrderChanged (jam::Properties& parent, int, int)
{
    if (parent.hasType (jam::Identifier::toType (Id::rebase)))
        setContent();
}

void RebaseView::setContent()
{
    const auto rebase { getProperties() };
    const auto count { rebase.getNumChildren() };

    list.updateContent();

    if (count > 0)
    {
        const auto selected { jam::clip (jam::PropertyConvert::toInt (rebase.getProperty (Id::selectedIndex, 0)), 0, count - 1) };
        list.selectRow (selected, false, true);
    }

    list.repaint();
}

void RebaseView::moveSelection (int delta)
{
    auto rebase { getProperties() };
    const auto count { rebase.getNumChildren() };

    if (count > 0)
    {
        const auto current { jam::PropertyConvert::toInt (rebase.getProperty (Id::selectedIndex, 0)) };
        rebase.setProperty (Id::selectedIndex, jam::clip (current + delta, 0, count - 1));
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
