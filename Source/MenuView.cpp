#include "MenuView.h"

MenuView::MenuView()
    : jam::Model::Component<MenuView> (TITModel::getInstance()->state)
{
    setOpaque (false);
    setInterceptsMouseClicks (false, false);

    list.setRowHeight (1);
    list.setOutlineThickness (0);
    list.setWantsKeyboardFocus (false);
    list.setColour (juce::ListBox::backgroundColourId, juce::Colours::transparentBlack);
    addAndMakeVisible (list);

    state.addListener (this);
    syncList();
}

MenuView::~MenuView()
{
    state.removeListener (this);
}

void MenuView::resized()
{
    const auto area { getLocalBounds() };
    const auto* style { dynamic_cast<const jam::StyleCustom*> (&getLookAndFeel()) };
    const auto width { style != nullptr ? juce::jmin (area.getWidth(), style->getMetric (Id::menuWidth)) : area.getWidth() };
    const auto height { juce::jmin (area.getHeight(), getNumRows() * list.getRowHeight()) };
    list.setBounds (area.withSizeKeepingCentre (width, height));
}

bool MenuView::keyPressed (const juce::KeyPress& key)
{
    if (key == juce::KeyPress::downKey or key.getTextCharacter() == 'j')
    {
        moveSelection (1);
        return true;
    }

    if (key == juce::KeyPress::upKey or key.getTextCharacter() == 'k')
    {
        moveSelection (-1);
        return true;
    }

    return false;
}

int MenuView::getNumRows()
{
    return state.getChildWithName (jam::Format::toType (Id::menu)).getNumChildren();
}

void MenuView::paintListBoxItem (int rowNumber, juce::Graphics& g, int width, int height, bool rowIsSelected)
{
    const auto menuTree { state.getChildWithName (jam::Format::toType (Id::menu)) };

    if (const auto itemTree { menuTree.getChild (rowNumber) }; itemTree.isValid())
    {
        const auto isSeparator { itemTree.hasType (jam::Format::toType (Id::separator)) };
        const auto isActive { static_cast<bool> (itemTree.getProperty (Id::isEnabled, true)) };
        const auto text { itemTree.getProperty (Id::text).toString() };
        const auto shortcut { itemTree.getProperty (Id::shortcut).toString() };

        getLookAndFeel().drawPopupMenuItem (g, { 0, 0, width, height }, isSeparator, isActive, rowIsSelected,
                                            false, false, text, shortcut, nullptr, nullptr);
    }
}

void MenuView::moveSelection (int delta)
{
    auto menuTree { state.getChildWithName (jam::Format::toType (Id::menu)) };
    const auto count { menuTree.getNumChildren() };

    if (count > 0)
    {
        auto index { static_cast<int> (menuTree.getProperty (Id::selectedIndex, 0)) };

        for (int step { 0 }; step < count; ++step)
        {
            index = (index + delta + count) % count;

            if (not menuTree.getChild (index).hasType (jam::Format::toType (Id::separator)))
            {
                menuTree.setProperty (Id::selectedIndex, index, nullptr);
                return;
            }
        }
    }
}

void MenuView::syncList()
{
    const auto menuTree { state.getChildWithName (jam::Format::toType (Id::menu)) };
    const auto selected { static_cast<int> (menuTree.getProperty (Id::selectedIndex, 0)) };

    list.updateContent();
    resized();
    list.selectRow (selected, false, true);
    list.repaint();
}

void MenuView::valueTreePropertyChanged (juce::ValueTree& tree, const juce::Identifier& property)
{
    if (tree.hasType (jam::Format::toType (Id::menu)) and property == Id::selectedIndex)
        syncList();
}

void MenuView::valueTreeChildAdded (juce::ValueTree& parent, juce::ValueTree&)
{
    if (parent.hasType (jam::Format::toType (Id::menu)) or parent == state)
        syncList();
}

void MenuView::valueTreeChildRemoved (juce::ValueTree& parent, juce::ValueTree&, int)
{
    if (parent.hasType (jam::Format::toType (Id::menu)))
        syncList();
}