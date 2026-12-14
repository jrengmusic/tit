#include "BranchView.h"
#include "ListNavigation.h"
#include "TITStyle.h"

class BranchView::ListPane : public jam::PaneComponent,
                             private jam::ListBoxModel,
                             private jam::Properties::Listener
{
public:
    ListPane (jam::Properties parentState, jam::UUID uuid)
        : jam::PaneComponent (parentState, jam::Identifier::toType (Id::branches), uuid)
    {
        setName (text::Branch::heading);
        setWantsKeyboardFocus (true);
        list.setWantsKeyboardFocus (false);
        list.getViewport().setScrollBarsShown (true, false);
        list.setColour (map::ColourId::listBoxBackgroundColourId, juce::Colours::transparentBlack);
        addAndMakeVisible (list);
        getProperties().getRoot().addListener (this);
        setContent();
    }

    ~ListPane() override
    {
        getProperties().getRoot().removeListener (this);
    }

    void resized() override
    {
        jam::PaneComponent::resized();
        list.setBounds (getContentBounds());
    }

    void focusGained (jam::Component::FocusChangeType cause) override
    {
        jam::PaneComponent::focusGained (cause);

        auto root { getProperties().getRoot() };

        if (jam::PropertyConvert::toInt (root.getProperty (Id::focusedPane)) != map::Pane::records)
            root.setProperty (Id::focusedPane, static_cast<int> (map::Pane::records));

        list.repaint();
    }

    void focusLost (jam::Component::FocusChangeType cause) override
    {
        jam::PaneComponent::focusLost (cause);
        list.repaint();
    }

    bool keyPressed (const jam::KeyPress& key) override
    {
        if (const auto delta { ListNavigation::getRowDelta (key) }; delta != 0)
        {
            moveSelection (delta);
            return true;
        }

        return false;
    }

private:
    int getNumRows() override
    {
        return getProperties().getRoot().getChildWithName (jam::Identifier::toType (Id::branches)).getNumChildren();
    }

    void paintListBoxItem (int rowNumber, jam::Graphics& g, int width, int height, bool rowIsSelected) override
    {
        const auto branches { getProperties().getRoot().getChildWithName (jam::Identifier::toType (Id::branches)) };

        if (const auto branch { branches.getChild (rowNumber) }; branch.isValid())
        {
            const auto& style { getStyle() };
            const auto gap { list.getViewport().isVerticalScrollBarShown() ? style.getScrollBarContentGap() : 0 };
            const auto attr { jam::PropertyConvert::toString (branch.getProperty (Id::attribute)) };
            const auto name { jam::PropertyConvert::toString (branch.getProperty (Id::value)) };
            const bool isCurrent { jam::PropertyConvert::toInt (branch.getProperty (Id::isCurrent, 0)) != 0 };

            TITStyle::drawListRow (style, g, { 0, 0, std::max (0, width - gap), height }, name, attr,
                               isCurrent ? map::TerminalColourId::consoleSuccessColourId : map::ColourId::paneComponentOutlineColourId,
                               rowIsSelected and hasKeyboardFocus (true), isCurrent);
        }
    }

    void selectedRowsChanged (int lastRowSelected) override
    {
        auto branches { getProperties().getRoot().getChildWithName (jam::Identifier::toType (Id::branches)) };

        if (lastRowSelected >= 0 and lastRowSelected < branches.getNumChildren())
            branches.setProperty (Id::selectedIndex, lastRowSelected);
    }

    void propertyChanged (jam::Properties& tree, const jam::Identifier& property) override
    {
        if ((tree.hasType (jam::Identifier::toType (Id::branches)) and property == Id::selectedIndex) or property == Id::mode)
            setContent();
    }

    void childAdded (jam::Properties& parent, jam::Properties&) override
    {
        if (parent.hasType (jam::Identifier::toType (Id::branches)))
            setContent();
    }

    void childRemoved (jam::Properties& parent, jam::Properties&, int) override
    {
        if (parent.hasType (jam::Identifier::toType (Id::branches)))
            setContent();
    }

    void setContent()
    {
        const auto branches { getProperties().getRoot().getChildWithName (jam::Identifier::toType (Id::branches)) };
        const auto count { branches.getNumChildren() };

        list.updateContent();

        if (count > 0)
            list.selectRow (jam::clip (jam::PropertyConvert::toInt (branches.getProperty (Id::selectedIndex, 0)), 0, count - 1), false, true);

        list.repaint();
    }

    void moveSelection (int delta)
    {
        auto branches { getProperties().getRoot().getChildWithName (jam::Identifier::toType (Id::branches)) };
        const auto count { branches.getNumChildren() };

        if (count > 0)
        {
            const auto current { jam::PropertyConvert::toInt (branches.getProperty (Id::selectedIndex, 0)) };
            branches.setProperty (Id::selectedIndex, jam::clip (current + delta, 0, count - 1));
        }
    }

    jam::ListBox list { {}, this };
};

class BranchView::DetailsPane : public jam::PaneComponent,
                                private jam::Properties::Listener
{
public:
    DetailsPane (jam::Properties parentState, jam::UUID uuid)
        : jam::PaneComponent (parentState, jam::Identifier::toType (Id::branches), uuid)
    {
        initialise();
    }

    explicit DetailsPane (jam::Properties existingState)
        : jam::PaneComponent (existingState)
    {
        initialise();
    }

    ~DetailsPane() override
    {
        getProperties().getRoot().removeListener (this);
    }

    void resized() override
    {
        jam::PaneComponent::resized();
        details.setBounds (getContentBounds());
    }

    void focusGained (jam::Component::FocusChangeType cause) override
    {
        jam::PaneComponent::focusGained (cause);

        auto root { getProperties().getRoot() };

        if (jam::PropertyConvert::toInt (root.getProperty (Id::focusedPane)) != map::Pane::text)
            root.setProperty (Id::focusedPane, static_cast<int> (map::Pane::text));

        details.grabKeyboardFocus();
    }

private:
    void initialise()
    {
        setName (text::Branch::tipHeading);
        setWantsKeyboardFocus (true);
        addAndMakeVisible (details);
        getProperties().getRoot().addListener (this);
        setContent();
    }

    void propertyChanged (jam::Properties& tree, const jam::Identifier& property) override
    {
        if ((tree.hasType (jam::Identifier::toType (Id::branches)) and property == Id::selectedIndex) or property == Id::mode)
            setContent();
    }

    void childAdded (jam::Properties& parent, jam::Properties&) override
    {
        if (parent.hasType (jam::Identifier::toType (Id::branches)))
            setContent();
    }

    void setContent()
    {
        const auto branches { getProperties().getRoot().getChildWithName (jam::Identifier::toType (Id::branches)) };
        const auto branch { branches.getChild (jam::PropertyConvert::toInt (branches.getProperty (Id::selectedIndex, 0))) };

        details.setText (jam::PropertyConvert::toString (branch.getProperty (Id::text)));
    }

    TextView details;
};

BranchView::BranchView (jam::Properties properties)
    : jam::MatrixComponent (properties.getOrCreateChildWithName (jam::Identifier::toType (Id::branchMatrix)))
{
    setOpaque (false);
    setWantsKeyboardFocus (true);

    MatrixComponent::add (listUuid, std::make_unique<ListPane> (getProperties(), listUuid));
    setFocusedChild (listUuid);
    detailsUuid = split (Id::right, getStyle().getMetric<float> (Id::branchListWidthRatio));
    setFocusedChild (listUuid);

    getProperties().getRoot().addListener (this);
}

BranchView::~BranchView()
{
    getProperties().getRoot().removeListener (this);
}

std::unique_ptr<jam::OwnedComponent> BranchView::createChild (jam::UUID uuid)
{
    return std::make_unique<DetailsPane> (getProperties(), uuid);
}

std::unique_ptr<jam::OwnedComponent> BranchView::createChild (const jam::Properties& row)
{
    return std::make_unique<DetailsPane> (row);
}

void BranchView::visibilityChanged()
{
    if (isVisible())
        setFocus();
}

void BranchView::focusGained (jam::Component::FocusChangeType)
{
    setFocus();
}

jam::Properties BranchView::getBranch() const
{
    const auto branches { getProperties().getRoot().getChildWithName (jam::Identifier::toType (Id::branches)) };

    return branches.getChild (jam::PropertyConvert::toInt (branches.getProperty (Id::selectedIndex, 0)));
}

void BranchView::propertyChanged (jam::Properties& tree, const jam::Identifier& property)
{
    jam::MatrixComponent::propertyChanged (tree, property);

    auto root { getProperties().getRoot() };

    if (tree == getProperties() and property == Id::focusedPane)
    {
        const auto focusedUuid { getFocusedChild() };
        const auto nextPane { focusedUuid == listUuid ? static_cast<int> (map::Pane::records) : static_cast<int> (map::Pane::text) };

        if (focusedUuid != jam::UUID::none()
            and jam::PropertyConvert::toInt (root.getProperty (Id::focusedPane, static_cast<int> (map::Pane::records))) != nextPane)
            root.setProperty (Id::focusedPane, nextPane);
    }
    else if (property == Id::focusedPane and jam::PropertyConvert::toInt (root.getProperty (Id::mode)) == map::EditorMode::branchPicker)
    {
        setFocus();
    }
}

void BranchView::setFocus()
{
    if (isShowing() and listUuid != jam::UUID::none() and detailsUuid != jam::UUID::none())
    {
        const auto targetUuid { jam::PropertyConvert::toInt (getProperties().getRoot().getProperty (Id::focusedPane, static_cast<int> (map::Pane::records))) == map::Pane::records
                                    ? listUuid
                                    : detailsUuid };

        setFocusedChild (targetUuid);
        MatrixComponent::get (targetUuid).grabKeyboardFocus();
    }
}
