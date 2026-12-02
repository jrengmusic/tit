#include "BranchView.h"
#include "ListNavigation.h"
#include "TITStyle.h"

class BranchView::ListPane : public jam::PaneComponent,
                             private juce::ListBoxModel,
                             private juce::ValueTree::Listener
{
public:
    ListPane (jam::Model& modelToUse, juce::ValueTree parentState, jam::UUID uuid)
        : jam::PaneComponent (modelToUse, parentState, jam::Format::toType (Id::branches), uuid)
    {
        setName (text::Branch::heading);
        setWantsKeyboardFocus (true);
        list.setRowHeight (jam::StyleManager::getInstance()->getMetrics<int> (jam::CssDocument::getSheetType (files::styleSheet), Id::listRowHeight));
        list.setWantsKeyboardFocus (false);
        list.getViewport()->setScrollBarsShown (true, false);
        list.setColour (juce::ListBox::backgroundColourId, juce::Colours::transparentBlack);
        addAndMakeVisible (list);
        model.state.addListener (this);
        setContent();
    }

    ~ListPane() override
    {
        model.state.removeListener (this);
    }

    void resized() override
    {
        jam::PaneComponent::resized();
        list.setBounds (getContentBounds());
    }

    void focusGained (juce::Component::FocusChangeType cause) override
    {
        jam::PaneComponent::focusGained (cause);

        if (static_cast<int> (model.state.getProperty (Id::focusedPane)) != map::Pane::records)
            model.state.setProperty (Id::focusedPane, static_cast<int> (map::Pane::records), nullptr);

        list.repaint();
    }

    void focusLost (juce::Component::FocusChangeType cause) override
    {
        jam::PaneComponent::focusLost (cause);
        list.repaint();
    }

    bool keyPressed (const juce::KeyPress& key) override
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
        return model.state.getChildWithName (jam::Format::toType (Id::branches)).getNumChildren();
    }

    void paintListBoxItem (int rowNumber, juce::Graphics& g, int width, int height, bool rowIsSelected) override
    {
        const auto branches { model.state.getChildWithName (jam::Format::toType (Id::branches)) };

        if (const auto branch { branches.getChild (rowNumber) }; branch.isValid())
        {
            const auto& style { static_cast<const TITStyle&> (getLookAndFeel()) };
            const auto gap { list.getViewport()->isVerticalScrollBarShown() ? style.getScrollBarContentGap() : 0 };
            const auto attr { branch.getProperty (Id::attribute).toString() };
            const auto name { branch.getProperty (Id::value).toString() };
            const bool isCurrent { static_cast<int> (branch.getProperty (Id::isCurrent, 0)) != 0 };

            style.drawListRow (g, { 0, 0, juce::jmax (0, width - gap), height }, name, attr,
                               isCurrent ? map::ColourId::consoleSuccessColourId : map::ColourId::paneComponentOutlineColourId,
                               rowIsSelected and hasKeyboardFocus (true), isCurrent);
        }
    }

    void selectedRowsChanged (int lastRowSelected) override
    {
        auto branches { model.state.getChildWithName (jam::Format::toType (Id::branches)) };

        if (lastRowSelected >= 0 and lastRowSelected < branches.getNumChildren())
            branches.setProperty (Id::selectedIndex, lastRowSelected, nullptr);
    }

    void valueTreePropertyChanged (juce::ValueTree& tree, const juce::Identifier& property) override
    {
        if ((tree.hasType (jam::Format::toType (Id::branches)) and property == Id::selectedIndex) or property == Id::mode)
            setContent();
    }

    void valueTreeChildAdded (juce::ValueTree& parent, juce::ValueTree&) override
    {
        if (parent.hasType (jam::Format::toType (Id::branches)))
            setContent();
    }

    void valueTreeChildRemoved (juce::ValueTree& parent, juce::ValueTree&, int) override
    {
        if (parent.hasType (jam::Format::toType (Id::branches)))
            setContent();
    }

    void setContent()
    {
        const auto branches { model.state.getChildWithName (jam::Format::toType (Id::branches)) };
        const auto count { branches.getNumChildren() };

        list.updateContent();

        if (count > 0)
            list.selectRow (juce::jlimit (0, count - 1, static_cast<int> (branches.getProperty (Id::selectedIndex, 0))), false, true);

        list.repaint();
    }

    void moveSelection (int delta)
    {
        auto branches { model.state.getChildWithName (jam::Format::toType (Id::branches)) };
        const auto count { branches.getNumChildren() };

        if (count > 0)
        {
            const auto current { static_cast<int> (branches.getProperty (Id::selectedIndex, 0)) };
            branches.setProperty (Id::selectedIndex, juce::jlimit (0, count - 1, current + delta), nullptr);
        }
    }

    juce::ListBox list { {}, this };
};
class BranchView::DetailsPane : public jam::PaneComponent,
                                private juce::ValueTree::Listener
{
public:
    DetailsPane (jam::Model& modelToUse, juce::ValueTree parentState, jam::UUID uuid)
        : jam::PaneComponent (modelToUse, parentState, jam::Format::toType (Id::branches), uuid)
    {
        initialise();
    }

    DetailsPane (jam::Model& modelToUse, juce::ValueTree existingState)
        : jam::PaneComponent (modelToUse, existingState)
    {
        initialise();
    }

    ~DetailsPane() override
    {
        model.state.removeListener (this);
    }

    void resized() override
    {
        jam::PaneComponent::resized();
        details.setBounds (getContentBounds());
    }

    void focusGained (juce::Component::FocusChangeType cause) override
    {
        jam::PaneComponent::focusGained (cause);

        if (static_cast<int> (model.state.getProperty (Id::focusedPane)) != map::Pane::text)
            model.state.setProperty (Id::focusedPane, static_cast<int> (map::Pane::text), nullptr);

        details.grabKeyboardFocus();
    }

private:
    void initialise()
    {
        setName (text::Branch::tipHeading);
        setWantsKeyboardFocus (true);
        addAndMakeVisible (details);
        model.state.addListener (this);
        setContent();
    }

    void valueTreePropertyChanged (juce::ValueTree& tree, const juce::Identifier& property) override
    {
        if ((tree.hasType (jam::Format::toType (Id::branches)) and property == Id::selectedIndex) or property == Id::mode)
            setContent();
    }

    void valueTreeChildAdded (juce::ValueTree& parent, juce::ValueTree&) override
    {
        if (parent.hasType (jam::Format::toType (Id::branches)))
            setContent();
    }

    void setContent()
    {
        const auto branches { model.state.getChildWithName (jam::Format::toType (Id::branches)) };
        const auto branch { branches.getChild (static_cast<int> (branches.getProperty (Id::selectedIndex, 0))) };

        details.setText (branch.getProperty (Id::text).toString());
    }

    TextView details;
};

BranchView::BranchView (TITModel& modelToUse)
    : jam::MatrixComponent (modelToUse, modelToUse.state.getOrCreateChildWithName (jam::Format::toType (Id::branchMatrix), nullptr))
{
    setOpaque (false);
    setWantsKeyboardFocus (true);

    MatrixComponent::add (listUuid, std::make_unique<ListPane> (model, state, listUuid));
    setFocusedChild (listUuid);
    detailsUuid = split (Id::right, jam::StyleManager::getInstance()->getMetrics<float> (jam::CssDocument::getSheetType (files::styleSheet), Id::branchListWidthRatio));
    setFocusedChild (listUuid);

    model.state.addListener (this);
}

BranchView::~BranchView()
{
    model.state.removeListener (this);
}

std::unique_ptr<jam::OwnedComponent> BranchView::createChild (jam::UUID uuid)
{
    return std::make_unique<DetailsPane> (model, state, uuid);
}

std::unique_ptr<jam::OwnedComponent> BranchView::createChild (const juce::ValueTree& row)
{
    return std::make_unique<DetailsPane> (model, row);
}

void BranchView::visibilityChanged()
{
    if (isVisible())
        setFocus();
}

void BranchView::focusGained (juce::Component::FocusChangeType)
{
    setFocus();
}

juce::ValueTree BranchView::getBranch() const
{
    const auto branches { model.state.getChildWithName (jam::Format::toType (Id::branches)) };

    return branches.getChild (static_cast<int> (branches.getProperty (Id::selectedIndex, 0)));
}

void BranchView::valueTreePropertyChanged (juce::ValueTree& tree, const juce::Identifier& property)
{
    jam::MatrixComponent::valueTreePropertyChanged (tree, property);

    if (tree == state and property == Id::focusedPane)
    {
        const auto focusedUuid { getFocusedChild() };
        const auto nextPane { focusedUuid == listUuid ? static_cast<int> (map::Pane::records) : static_cast<int> (map::Pane::text) };

        if (focusedUuid != jam::UUID::none()
            and static_cast<int> (model.state.getProperty (Id::focusedPane, static_cast<int> (map::Pane::records))) != nextPane)
            model.state.setProperty (Id::focusedPane, nextPane, nullptr);
    }
    else if (property == Id::focusedPane and static_cast<int> (model.state.getProperty (Id::mode)) == map::EditorMode::branchPicker)
    {
        setFocus();
    }
}

void BranchView::setFocus()
{
    if (isShowing() and listUuid != jam::UUID::none() and detailsUuid != jam::UUID::none())
    {
        const auto targetUuid { static_cast<int> (model.state.getProperty (Id::focusedPane, static_cast<int> (map::Pane::records))) == map::Pane::records
                                    ? listUuid
                                    : detailsUuid };

        setFocusedChild (targetUuid);
        MatrixComponent::get (targetUuid).grabKeyboardFocus();
    }
}
