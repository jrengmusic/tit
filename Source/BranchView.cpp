#include "BranchView.h"
#include "ListNavigation.h"
#include "TITStyle.h"

class BranchView::ListPane : public jam::PaneComponent,
                             private jam::ListBoxModel,
                             private juce::ValueTree::Listener
{
public:
    ListPane (jam::Model& modelToUse, juce::ValueTree parentState, jam::UUID uuid)
        : jam::PaneComponent (modelToUse, parentState, jam::Identifier::toType (Id::branches), uuid)
    {
        setName (text::Branch::heading);
        setWantsKeyboardFocus (true);
        list.setWantsKeyboardFocus (false);
        list.getViewport().setScrollBarsShown (true, false);
        list.setColour (map::ColourId::listBoxBackgroundColourId, juce::Colours::transparentBlack);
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

    void focusGained (jam::Component::FocusChangeType cause) override
    {
        jam::PaneComponent::focusGained (cause);

        if (static_cast<int> (model.state.getProperty (Id::focusedPane.toJuceIdentifier())) != map::Pane::records)
            model.state.setProperty (Id::focusedPane.toJuceIdentifier(), static_cast<int> (map::Pane::records), nullptr);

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
        return model.state.getChildWithName (jam::Identifier::toType (Id::branches).toJuceIdentifier()).getNumChildren();
    }

    void paintListBoxItem (int rowNumber, jam::Graphics& g, int width, int height, bool rowIsSelected) override
    {
        const auto branches { model.state.getChildWithName (jam::Identifier::toType (Id::branches).toJuceIdentifier()) };

        if (const auto branch { branches.getChild (rowNumber) }; branch.isValid())
        {
            const auto& style { getStyle() };
            const auto gap { list.getViewport().isVerticalScrollBarShown() ? style.getScrollBarContentGap() : 0 };
            const jam::String attr { branch.getProperty (Id::attribute.toJuceIdentifier()).toString() };
            const jam::String name { branch.getProperty (Id::value.toJuceIdentifier()).toString() };
            const bool isCurrent { static_cast<int> (branch.getProperty (Id::isCurrent.toJuceIdentifier(), 0)) != 0 };

            TITStyle::drawListRow (style, g, { 0, 0, jam::Math::max (0, width - gap), height }, name, attr,
                               isCurrent ? map::TerminalColourId::consoleSuccessColourId : map::ColourId::paneComponentOutlineColourId,
                               rowIsSelected and hasKeyboardFocus (true), isCurrent);
        }
    }

    void selectedRowsChanged (int lastRowSelected) override
    {
        auto branches { model.state.getChildWithName (jam::Identifier::toType (Id::branches).toJuceIdentifier()) };

        if (lastRowSelected >= 0 and lastRowSelected < branches.getNumChildren())
            branches.setProperty (Id::selectedIndex.toJuceIdentifier(), lastRowSelected, nullptr);
    }

    void valueTreePropertyChanged (juce::ValueTree& tree, const juce::Identifier& property) override
    {
        if ((tree.hasType (jam::Identifier::toType (Id::branches).toJuceIdentifier()) and jam::Identifier { property } == Id::selectedIndex) or jam::Identifier { property } == Id::mode)
            setContent();
    }

    void valueTreeChildAdded (juce::ValueTree& parent, juce::ValueTree&) override
    {
        if (parent.hasType (jam::Identifier::toType (Id::branches).toJuceIdentifier()))
            setContent();
    }

    void valueTreeChildRemoved (juce::ValueTree& parent, juce::ValueTree&, int) override
    {
        if (parent.hasType (jam::Identifier::toType (Id::branches).toJuceIdentifier()))
            setContent();
    }

    void setContent()
    {
        const auto branches { model.state.getChildWithName (jam::Identifier::toType (Id::branches).toJuceIdentifier()) };
        const auto count { branches.getNumChildren() };

        list.updateContent();

        if (count > 0)
            list.selectRow (jam::Math::clip (static_cast<int> (branches.getProperty (Id::selectedIndex.toJuceIdentifier(), 0)), 0, count - 1), false, true);

        list.repaint();
    }

    void moveSelection (int delta)
    {
        auto branches { model.state.getChildWithName (jam::Identifier::toType (Id::branches).toJuceIdentifier()) };
        const auto count { branches.getNumChildren() };

        if (count > 0)
        {
            const auto current { static_cast<int> (branches.getProperty (Id::selectedIndex.toJuceIdentifier(), 0)) };
            branches.setProperty (Id::selectedIndex.toJuceIdentifier(), jam::Math::clip (current + delta, 0, count - 1), nullptr);
        }
    }

    jam::ListBox list { {}, this };
};
class BranchView::DetailsPane : public jam::PaneComponent,
                                private juce::ValueTree::Listener
{
public:
    DetailsPane (jam::Model& modelToUse, juce::ValueTree parentState, jam::UUID uuid)
        : jam::PaneComponent (modelToUse, parentState, jam::Identifier::toType (Id::branches), uuid)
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

    void focusGained (jam::Component::FocusChangeType cause) override
    {
        jam::PaneComponent::focusGained (cause);

        if (static_cast<int> (model.state.getProperty (Id::focusedPane.toJuceIdentifier())) != map::Pane::text)
            model.state.setProperty (Id::focusedPane.toJuceIdentifier(), static_cast<int> (map::Pane::text), nullptr);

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
        if ((tree.hasType (jam::Identifier::toType (Id::branches).toJuceIdentifier()) and jam::Identifier { property } == Id::selectedIndex) or jam::Identifier { property } == Id::mode)
            setContent();
    }

    void valueTreeChildAdded (juce::ValueTree& parent, juce::ValueTree&) override
    {
        if (parent.hasType (jam::Identifier::toType (Id::branches).toJuceIdentifier()))
            setContent();
    }

    void setContent()
    {
        const auto branches { model.state.getChildWithName (jam::Identifier::toType (Id::branches).toJuceIdentifier()) };
        const auto branch { branches.getChild (static_cast<int> (branches.getProperty (Id::selectedIndex.toJuceIdentifier(), 0))) };

        details.setText (jam::String { branch.getProperty (Id::text.toJuceIdentifier()).toString() });
    }

    TextView details;
};

BranchView::BranchView (TITModel& modelToUse)
    : jam::MatrixComponent (modelToUse, modelToUse.state.getOrCreateChildWithName (jam::Identifier::toType (Id::branchMatrix).toJuceIdentifier(), nullptr))
{
    setOpaque (false);
    setWantsKeyboardFocus (true);

    MatrixComponent::add (listUuid, std::make_unique<ListPane> (model, state, listUuid));
    setFocusedChild (listUuid);
    detailsUuid = split (Id::right, getStyle().getMetric<float> (Id::branchListWidthRatio));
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

void BranchView::focusGained (jam::Component::FocusChangeType)
{
    setFocus();
}

juce::ValueTree BranchView::getBranch() const
{
    const auto branches { model.state.getChildWithName (jam::Identifier::toType (Id::branches).toJuceIdentifier()) };

    return branches.getChild (static_cast<int> (branches.getProperty (Id::selectedIndex.toJuceIdentifier(), 0)));
}

void BranchView::valueTreePropertyChanged (juce::ValueTree& tree, const juce::Identifier& property)
{
    jam::MatrixComponent::valueTreePropertyChanged (tree, property);

    if (tree == state and jam::Identifier { property } == Id::focusedPane)
    {
        const auto focusedUuid { getFocusedChild() };
        const auto nextPane { focusedUuid == listUuid ? static_cast<int> (map::Pane::records) : static_cast<int> (map::Pane::text) };

        if (focusedUuid != jam::UUID::none()
            and static_cast<int> (model.state.getProperty (Id::focusedPane.toJuceIdentifier(), static_cast<int> (map::Pane::records))) != nextPane)
            model.state.setProperty (Id::focusedPane.toJuceIdentifier(), nextPane, nullptr);
    }
    else if (jam::Identifier { property } == Id::focusedPane and static_cast<int> (model.state.getProperty (Id::mode.toJuceIdentifier())) == map::EditorMode::branchPicker)
    {
        setFocus();
    }
}

void BranchView::setFocus()
{
    if (isShowing() and listUuid != jam::UUID::none() and detailsUuid != jam::UUID::none())
    {
        const auto targetUuid { static_cast<int> (model.state.getProperty (Id::focusedPane.toJuceIdentifier(), static_cast<int> (map::Pane::records))) == map::Pane::records
                                    ? listUuid
                                    : detailsUuid };

        setFocusedChild (targetUuid);
        MatrixComponent::get (targetUuid).grabKeyboardFocus();
    }
}
