#include "ConflictView.h"
#include "ListNavigation.h"
#include "TITStyle.h"

class ConflictView::FilesPane : public jam::PaneComponent,
                                private jam::ListBoxModel,
                                private jam::Properties::Listener
{
public:
    FilesPane (jam::Properties parentState, jam::UUID uuid)
        : jam::PaneComponent (parentState, jam::Identifier::toType (Id::conflict), uuid)
    {
        setName (text::Reading::filesInspectTitle);
        setWantsKeyboardFocus (true);
        list.setWantsKeyboardFocus (false);
        list.getViewport().setScrollBarsShown (true, false);
        list.setColour (map::ColourId::listBoxBackgroundColourId, juce::Colours::transparentBlack);
        addAndMakeVisible (list);
        getProperties().getRoot().addListener (this);
        setContent();
    }

    ~FilesPane() override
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

        if (jam::PropertyConvert::toInt (root.getProperty (Id::focusedPane)) != map::ConflictPane::files)
            root.setProperty (Id::focusedPane, static_cast<int> (map::ConflictPane::files));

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
        return getProperties().getRoot().getChildWithName (jam::Identifier::toType (Id::conflict)).getNumChildren();
    }

    void paintListBoxItem (int rowNumber, jam::Graphics& g, int width, int height, bool rowIsSelected) override
    {
        const auto conflict { getProperties().getRoot().getChildWithName (jam::Identifier::toType (Id::conflict)) };

        if (const auto file { conflict.getChild (rowNumber) }; file.isValid())
        {
            const auto& style { getStyle() };
            const auto gap { list.getViewport().isVerticalScrollBarShown() ? style.getScrollBarContentGap() : 0 };
            const auto mark { jam::PropertyConvert::toString (file.getProperty (Id::attribute)) };
            const auto path { jam::PropertyConvert::toString (file.getProperty (Id::value)) };
            const bool isMarked { jam::PropertyConvert::toInt (file.getProperty (Id::selectedIndex, -1)) >= 0 };

            TITStyle::drawListRow (style, g, { 0, 0, std::max (0, width - gap), height }, path, mark,
                               isMarked ? map::TerminalColourId::consoleSuccessColourId : map::ColourId::paneComponentOutlineColourId,
                               rowIsSelected and hasKeyboardFocus (true), false);
        }
    }

    void selectedRowsChanged (int lastRowSelected) override
    {
        auto conflict { getProperties().getRoot().getChildWithName (jam::Identifier::toType (Id::conflict)) };

        if (lastRowSelected >= 0 and lastRowSelected < conflict.getNumChildren())
            conflict.setProperty (Id::selectedIndex, lastRowSelected);
    }

    void propertyChanged (jam::Properties& tree, const jam::Identifier& property) override
    {
        if ((tree.hasType (jam::Identifier::toType (Id::conflict)) and property == Id::selectedIndex)
            or (tree.hasType (jam::Identifier::toType (Id::file)) and (property == Id::attribute or property == Id::selectedIndex))
            or property == Id::mode)
            setContent();
    }

    void childAdded (jam::Properties& parent, jam::Properties&) override
    {
        if (parent.hasType (jam::Identifier::toType (Id::conflict)))
            setContent();
    }

    void childRemoved (jam::Properties& parent, jam::Properties&, int) override
    {
        if (parent.hasType (jam::Identifier::toType (Id::conflict)))
            setContent();
    }

    void setContent()
    {
        const auto conflict { getProperties().getRoot().getChildWithName (jam::Identifier::toType (Id::conflict)) };
        const auto count { conflict.getNumChildren() };

        list.updateContent();

        if (count > 0)
            list.selectRow (jam::clip (jam::PropertyConvert::toInt (conflict.getProperty (Id::selectedIndex, 0)), 0, count - 1), false, true);

        list.repaint();
    }

    void moveSelection (int delta)
    {
        auto conflict { getProperties().getRoot().getChildWithName (jam::Identifier::toType (Id::conflict)) };
        const auto count { conflict.getNumChildren() };

        if (count > 0)
        {
            const auto current { jam::PropertyConvert::toInt (conflict.getProperty (Id::selectedIndex, 0)) };
            conflict.setProperty (Id::selectedIndex, jam::clip (current + delta, 0, count - 1));
        }
    }

    jam::ListBox list { {}, this };
};

class ConflictView::VersionPane : public jam::PaneComponent,
                                  private jam::Properties::Listener
{
public:
    VersionPane (jam::Properties parentState, jam::UUID uuid,
                 int versionIndexToUse, jam::TerminalProcessor::Getters& getters, jam::Registry::Events& events)
        : jam::PaneComponent (parentState, jam::Identifier::toType (Id::conflict), uuid)
        , versionIndex (versionIndexToUse)
        , consoleView (parentState.getRoot().getChildWithName (jam::Identifier::toType (getStageId (versionIndexToUse))),
                       getters, events)
    {
        initialise();
    }

    VersionPane (jam::Properties existingState,
                 int versionIndexToUse, jam::TerminalProcessor::Getters& getters, jam::Registry::Events& events)
        : jam::PaneComponent (existingState)
        , versionIndex (versionIndexToUse)
        , consoleView (existingState.getRoot().getChildWithName (jam::Identifier::toType (getStageId (versionIndexToUse))),
                       getters, events)
    {
        initialise();
    }

    ~VersionPane() override
    {
        getProperties().getRoot().removeListener (this);
    }

    void resized() override
    {
        jam::PaneComponent::resized();
        consoleView.setBounds (getContentBounds());
    }

    void focusGained (jam::Component::FocusChangeType cause) override
    {
        jam::PaneComponent::focusGained (cause);

        const auto targetPane { map::ConflictPane::base + versionIndex };
        auto root { getProperties().getRoot() };

        if (jam::PropertyConvert::toInt (root.getProperty (Id::focusedPane)) != targetPane)
            root.setProperty (Id::focusedPane, targetPane);

        consoleView.grabKeyboardFocus();
    }

private:
    static const jam::Identifier& getStageId (int index) noexcept
    {
        static const std::array<jam::Identifier, numVersions> stageIds { Id::base, Id::ours, Id::theirs };
        return stageIds.at (static_cast<size_t> (jam::clip (index, 0, numVersions - 1)));
    }

    void initialise()
    {
        setWantsKeyboardFocus (true);
        consoleView.setMode (map::EditorMode::reader);
        addAndMakeVisible (consoleView);
        getProperties().getRoot().addListener (this);
        setTitle();
    }

    void propertyChanged (jam::Properties& tree, const jam::Identifier& property) override
    {
        if ((tree.hasType (jam::Identifier::toType (Id::conflict)) and property == Id::selectedIndex) or property == Id::mode)
            setTitle();
    }

    void childAdded (jam::Properties& parent, jam::Properties&) override
    {
        if (parent.hasType (jam::Identifier::toType (Id::conflict)))
            setTitle();
    }

    void setTitle()
    {
        const auto conflict { getProperties().getRoot().getChildWithName (jam::Identifier::toType (Id::conflict)) };
        const auto file { conflict.getChild (jam::PropertyConvert::toInt (conflict.getProperty (Id::selectedIndex, 0))) };

        setName (jam::PropertyConvert::toString (file.getChild (versionIndex).getProperty (Id::value)).upTo (jam::String::charToString (Chars::newline), false));
        repaint();
    }

    int versionIndex;
    jam::ConsoleView consoleView;
};

ConflictView::ConflictView (jam::Properties properties, VersionGetters gettersToUse, VersionEvents eventsToUse)
    : jam::MatrixComponent (properties.getOrCreateChildWithName (jam::Identifier::toType (Id::conflictMatrix)))
    , versionGetters (gettersToUse)
    , versionEvents (eventsToUse)
{
    static constexpr float versionSplitRatio { 1.0f / static_cast<float> (numVersions) };
    const auto listRatio { getStyle().getMetric<float> (Id::conflictListWidthRatio) };

    setOpaque (false);
    setWantsKeyboardFocus (true);

    MatrixComponent::add (filesUuid, std::make_unique<FilesPane> (getProperties(), filesUuid));
    setFocusedChild (filesUuid);

    nextVersionIndex = 0;
    versionUuids.at (0) = split (Id::right, listRatio);
    setFocusedChild (versionUuids.at (0));

    nextVersionIndex = 1;
    versionUuids.at (1) = split (Id::right, versionSplitRatio);
    setFocusedChild (versionUuids.at (1));

    nextVersionIndex = 2;
    versionUuids.at (2) = split (Id::right, defaultProportion);
    setFocusedChild (filesUuid);

    getProperties().getRoot().addListener (this);
}

ConflictView::~ConflictView()
{
    getProperties().getRoot().removeListener (this);
}

std::unique_ptr<jam::OwnedComponent> ConflictView::createChild (jam::UUID uuid)
{
    const auto index { jam::clip (nextVersionIndex, 0, numVersions - 1) };
    const auto slot { static_cast<size_t> (index) };

    return std::make_unique<VersionPane> (getProperties(), uuid, index, versionGetters.at (slot).get(), versionEvents.at (slot).get());
}

std::unique_ptr<jam::OwnedComponent> ConflictView::createChild (const jam::Properties& row)
{
    const auto index { jam::clip (nextVersionIndex, 0, numVersions - 1) };
    const auto slot { static_cast<size_t> (index) };

    return std::make_unique<VersionPane> (row, index, versionGetters.at (slot).get(), versionEvents.at (slot).get());
}

void ConflictView::visibilityChanged()
{
    if (isVisible())
        setFocus();
}

void ConflictView::focusGained (jam::Component::FocusChangeType)
{
    setFocus();
}

jam::Properties ConflictView::getFile() const
{
    const auto conflict { getProperties().getRoot().getChildWithName (jam::Identifier::toType (Id::conflict)) };

    return conflict.getChild (jam::PropertyConvert::toInt (conflict.getProperty (Id::selectedIndex, 0)));
}

void ConflictView::propertyChanged (jam::Properties& tree, const jam::Identifier& property)
{
    jam::MatrixComponent::propertyChanged (tree, property);

    auto root { getProperties().getRoot() };

    if (tree == getProperties() and property == Id::focusedPane)
    {
        const auto focusedUuid { getFocusedChild() };

        if (focusedUuid != jam::UUID::none())
        {
            const auto nextPane { focusedUuid == filesUuid          ? static_cast<int> (map::ConflictPane::files)
                                : focusedUuid == versionUuids.at (0) ? static_cast<int> (map::ConflictPane::base)
                                : focusedUuid == versionUuids.at (1) ? static_cast<int> (map::ConflictPane::ours)
                                                                     : static_cast<int> (map::ConflictPane::theirs) };

            if (jam::PropertyConvert::toInt (root.getProperty (Id::focusedPane, static_cast<int> (map::ConflictPane::files))) != nextPane)
                root.setProperty (Id::focusedPane, nextPane);
        }
    }
    else if (property == Id::focusedPane and jam::PropertyConvert::toInt (root.getProperty (Id::mode)) == map::EditorMode::conflictResolve)
    {
        setFocus();
    }
}

void ConflictView::setFocus()
{
    if (isShowing() and filesUuid != jam::UUID::none() and versionUuids.at (0) != jam::UUID::none())
    {
        const auto pane { jam::PropertyConvert::toInt (getProperties().getRoot().getProperty (Id::focusedPane, static_cast<int> (map::ConflictPane::files))) };
        const auto targetUuid { pane == map::ConflictPane::files
                                    ? filesUuid
                                    : versionUuids.at (static_cast<size_t> (jam::clip (pane - map::ConflictPane::base, 0, numVersions - 1))) };

        setFocusedChild (targetUuid);
        MatrixComponent::get (targetUuid).grabKeyboardFocus();
    }
}
