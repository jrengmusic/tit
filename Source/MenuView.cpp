#include "MenuView.h"

MenuView::MenuView()
    : spinner ([this] { list.repaint(); })
{
    setProperties (TITModel::getInstance()->getProperties());
    setOpaque (false);
    setInterceptsMouseClicks (false, false);
    setWantsKeyboardFocus (true);

    list.setWantsKeyboardFocus (false);
    list.setColour (map::ColourId::listBoxBackgroundColourId, juce::Colours::transparentBlack);
    addAndMakeVisible (list);

    registerKeys();
    auto props { getProperties() };
    props.addListener (this);

    updateContent();
}

MenuView::~MenuView()
{
    getProperties().removeListener (this);
}

void MenuView::resized()
{
    const auto area { getLocalBounds() };
    const auto& style { getStyle() };
    const auto width { std::min (area.getWidth(), style.getMetric<int> (Id::menuWidth)) };
    const auto height { std::min (area.getHeight(), getNumRows() * list.getRowHeight()) };
    list.setBounds (area.withSizeKeepingCentre (width, height));
}

bool MenuView::keyPressed (const jam::KeyPress& key)
{
    if (not key.getModifiers().isAnyModifierKeyDown())
    {
        const auto code { key.getTextCharacter() != 0 ? static_cast<int> (key.getTextCharacter()) : key.getKeyCode() };

        if (keys.contains (code))
        {
            keys.get (code);
            return true;
        }
    }

    return false;
}

int MenuView::getNumRows()
{
    return getProperties().getChildWithName (jam::Identifier::toType (Id::menu)).getNumChildren();
}

void MenuView::paintListBoxItem (int rowNumber, jam::Graphics& g, int width, int height, bool rowIsSelected)
{
    const auto menuTree { getProperties().getChildWithName (jam::Identifier::toType (Id::menu)) };

    if (const auto itemTree { menuTree.getChild (rowNumber) }; itemTree.isValid())
    {
        const auto isSeparator { itemTree.hasType (jam::Identifier::toType (Id::separator)) };
        const auto isActive { jam::PropertyConvert::toBool (itemTree.getProperty (Id::isEnabled, true)) };
        const juce::Rectangle<int> area { 0, 0, width, height };
        const auto& style { getStyle() };
        juce::PopupMenu::Item item { jam::PropertyConvert::toString (itemTree.getProperty (Id::text)).toJuceString() };

        item.isEnabled = isActive;
        item.shortcutKeyDescription = jam::PropertyConvert::toString (itemTree.getProperty (Id::shortcut)).toJuceString();
        style.draw (isSeparator ? Id::popupMenuSeparator : Id::popupMenuItem, g, area, rowIsSelected, item);

        if (jam::PropertyConvert::toInt (itemTree.getProperty (Id::command)) == map::CommandId::history
            and not isActive
            and not jam::PropertyConvert::toBool (getProperties().getProperty (Id::isCacheReady)))
        {
            spinner.draw (g, style, area.reduced (style.getMetric<int> (Id::popupMenuItemInset), 0));
        }
    }
}

void MenuView::returnKeyPressed (int lastRowSelected)
{
    const auto menuTree { getProperties().getChildWithName (jam::Identifier::toType (Id::menu)) };

    if (const auto itemTree { menuTree.getChild (lastRowSelected) };
        itemTree.isValid() and not itemTree.hasType (jam::Identifier::toType (Id::separator)) and jam::PropertyConvert::toBool (itemTree.getProperty (Id::isEnabled, true)))
    {
        if (const auto commandId { jam::PropertyConvert::toInt (itemTree.getProperty (Id::command, 0)) }; commandId != 0)
            jam::SharedInstance<jam::CommandManager>::getInstance()->invokeDirectly (commandId, false);
    }
}

void MenuView::registerKeys()
{
    static constexpr int nextRowDelta { 1 };
    static constexpr int previousRowDelta { -1 };

    auto selectNext = [this] (int) { selectNextRow (nextRowDelta); };
    auto selectPrevious = [this] (int) { selectNextRow (previousRowDelta); };
    auto invokeCurrent = [this] (int) { returnKeyPressed (list.getSelectedRow()); };

    keys.add (jam::KeyPress::downKey, selectNext);
    keys.add (static_cast<int> (Chars::lowerJ), selectNext);
    keys.add (jam::KeyPress::upKey, selectPrevious);
    keys.add (static_cast<int> (Chars::lowerK), selectPrevious);
    keys.add (jam::KeyPress::returnKey, invokeCurrent);
    keys.add (jam::KeyPress::spaceKey, invokeCurrent);
}

void MenuView::selectNextRow (int delta)
{
    auto menuTree { getProperties().getChildWithName (jam::Identifier::toType (Id::menu)) };
    const auto count { menuTree.getNumChildren() };

    if (count > 0)
    {
        auto index { jam::PropertyConvert::toInt (menuTree.getProperty (Id::selectedIndex, 0)) };

        for (int step { 0 }; step < count; ++step)
        {
            index = (index + delta + count) % count;

            if (not menuTree.getChild (index).hasType (jam::Identifier::toType (Id::separator)))
            {
                menuTree.setProperty (Id::selectedIndex, index);
                return;
            }
        }
    }
}

void MenuView::updateContent()
{
    const auto menuTree { getProperties().getChildWithName (jam::Identifier::toType (Id::menu)) };
    const auto selected { jam::PropertyConvert::toInt (menuTree.getProperty (Id::selectedIndex, 0)) };

    list.updateContent();
    resized();
    list.selectRow (selected, false, true);
    list.repaint();
    setSpinner();
}

void MenuView::setSpinner()
{
    if (not jam::PropertyConvert::toBool (getProperties().getProperty (Id::isCacheReady)))
    {
        const auto menuTree { getProperties().getChildWithName (jam::Identifier::toType (Id::menu)) };

        for (int index { 0 }; index < menuTree.getNumChildren(); ++index)
        {
            const auto item { menuTree.getChild (index) };

            if (jam::PropertyConvert::toInt (item.getProperty (Id::command)) == map::CommandId::history
                and not jam::PropertyConvert::toBool (item.getProperty (Id::isEnabled, true)))
            {
                spinner.start();
                return;
            }
        }
    }

    spinner.stop();
}

void MenuView::propertyChanged (jam::Properties& tree, const jam::Identifier& property)
{
    if (tree.hasType (jam::Identifier::toType (Id::menu)) and property == Id::selectedIndex)
        updateContent();

    if (tree == getProperties() and property == Id::isCacheReady)
    {
        setSpinner();
        list.repaint();
    }
}

void MenuView::childAdded (jam::Properties& parent, jam::Properties& child)
{
    const auto menuType { jam::Identifier::toType (Id::menu) };

    if (parent.hasType (menuType) or (parent == getProperties() and child.hasType (menuType)))
        updateContent();
}

void MenuView::childRemoved (jam::Properties& parent, jam::Properties& child, int)
{
    if (parent.hasType (jam::Identifier::toType (Id::menu)) or child.hasType (jam::Identifier::toType (Id::menu)))
        updateContent();
}
