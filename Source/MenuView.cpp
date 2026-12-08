#include "MenuView.h"

MenuView::MenuView()
    : jam::Model::Component<MenuView> (TITModel::getInstance()->state)
    , spinner ([this] { list.repaint(); })
{
    setOpaque (false);
    setInterceptsMouseClicks (false, false);
    setWantsKeyboardFocus (true);

    list.setRowHeight (jam::StyleManager::getInstance()->getMetrics<int> (jam::CssDocument::getSheetType (files::styleSheet), Id::listRowHeight));
    list.setWantsKeyboardFocus (false);
    list.setColour (juce::ListBox::backgroundColourId, juce::Colours::transparentBlack);
    addAndMakeVisible (list);

    registerKeys();
    state.addListener (this);

    valueTreePropertyChanged (state, Id::isCacheReady.toJuceIdentifier());

    updateContent();
}

MenuView::~MenuView()
{
    state.removeListener (this);
}

void MenuView::resized()
{
    const auto area { getLocalBounds() };
    const auto& style { static_cast<const jam::StyleCustom&> (getLookAndFeel()) };
    const auto width { juce::jmin (area.getWidth(), style.getMetric<int> (Id::menuWidth)) };
    const auto height { juce::jmin (area.getHeight(), getNumRows() * list.getRowHeight()) };
    list.setBounds (area.withSizeKeepingCentre (width, height));
}

bool MenuView::keyPressed (const juce::KeyPress& key)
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
    return state.getChildWithName (jam::Identifier::toType (Id::menu).toJuceIdentifier()).getNumChildren();
}

void MenuView::paintListBoxItem (int rowNumber, juce::Graphics& g, int width, int height, bool rowIsSelected)
{
    const auto menuTree { state.getChildWithName (jam::Identifier::toType (Id::menu).toJuceIdentifier()) };

    if (const auto itemTree { menuTree.getChild (rowNumber) }; itemTree.isValid())
    {
        const auto isSeparator { itemTree.hasType (jam::Identifier::toType (Id::separator).toJuceIdentifier()) };
        const auto isActive { static_cast<bool> (itemTree.getProperty (Id::isEnabled.toJuceIdentifier(), true)) };
        const auto text { itemTree.getProperty (Id::text.toJuceIdentifier()).toString() };
        const auto shortcut { itemTree.getProperty (Id::shortcut.toJuceIdentifier()).toString() };

        getLookAndFeel().drawPopupMenuItem (g, { 0, 0, width, height }, isSeparator, isActive, rowIsSelected,
                                            false, false, text, shortcut, nullptr, nullptr);

        if (static_cast<int> (itemTree.getProperty (Id::command.toJuceIdentifier())) == map::CommandId::history and not isActive)
            spinner.draw (g, static_cast<const jam::StyleCustom&> (getLookAndFeel()), juce::Rectangle<int> { 0, 0, width, height }.reduced (jam::StyleTerminal::popupMenuItemInsetCells, 0));
    }
}

void MenuView::returnKeyPressed (int lastRowSelected)
{
    const auto menuTree { state.getChildWithName (jam::Identifier::toType (Id::menu).toJuceIdentifier()) };

    if (const auto itemTree { menuTree.getChild (lastRowSelected) };
        itemTree.isValid() and not itemTree.hasType (jam::Identifier::toType (Id::separator).toJuceIdentifier()) and static_cast<bool> (itemTree.getProperty (Id::isEnabled.toJuceIdentifier(), true)))
    {
        if (const auto commandId { static_cast<int> (itemTree.getProperty (Id::command.toJuceIdentifier(), 0)) }; commandId != 0)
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

    keys.add (juce::KeyPress::downKey, selectNext);
    keys.add (static_cast<int> (Chars::lowerJ), selectNext);
    keys.add (juce::KeyPress::upKey, selectPrevious);
    keys.add (static_cast<int> (Chars::lowerK), selectPrevious);
    keys.add (juce::KeyPress::returnKey, invokeCurrent);
    keys.add (juce::KeyPress::spaceKey, invokeCurrent);
}

void MenuView::selectNextRow (int delta)
{
    auto menuTree { state.getChildWithName (jam::Identifier::toType (Id::menu).toJuceIdentifier()) };
    const auto count { menuTree.getNumChildren() };

    if (count > 0)
    {
        auto index { static_cast<int> (menuTree.getProperty (Id::selectedIndex.toJuceIdentifier(), 0)) };

        for (int step { 0 }; step < count; ++step)
        {
            index = (index + delta + count) % count;

            if (not menuTree.getChild (index).hasType (jam::Identifier::toType (Id::separator).toJuceIdentifier()))
            {
                menuTree.setProperty (Id::selectedIndex.toJuceIdentifier(), index, nullptr);
                return;
            }
        }
    }
}

void MenuView::updateContent()
{
    const auto menuTree { state.getChildWithName (jam::Identifier::toType (Id::menu).toJuceIdentifier()) };
    const auto selected { static_cast<int> (menuTree.getProperty (Id::selectedIndex.toJuceIdentifier(), 0)) };

    list.updateContent();
    resized();
    list.selectRow (selected, false, true);
    list.repaint();
}

void MenuView::valueTreePropertyChanged (juce::ValueTree& tree, const juce::Identifier& property)
{
    if (tree.hasType (jam::Identifier::toType (Id::menu).toJuceIdentifier()) and jam::Identifier { property } == Id::selectedIndex)
        updateContent();

    if (tree == state and jam::Identifier { property } == Id::isCacheReady)
    {
        if (static_cast<bool> (state.getProperty (Id::isCacheReady.toJuceIdentifier())))
            spinner.stop();
        else
            spinner.start();
    }
}

void MenuView::valueTreeChildAdded (juce::ValueTree& parent, juce::ValueTree& child)
{
    const auto menuType { jam::Identifier::toType (Id::menu).toJuceIdentifier() };

    if (parent.hasType (menuType) or (parent == state and child.hasType (menuType)))
        updateContent();
}

void MenuView::valueTreeChildRemoved (juce::ValueTree& parent, juce::ValueTree&, int)
{
    if (parent.hasType (jam::Identifier::toType (Id::menu).toJuceIdentifier()))
        updateContent();
}
