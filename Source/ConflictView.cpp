#include "ConflictView.h"
#include "ListNavigation.h"
#include "TITStyle.h"

class ConflictView::FilesPane : public jam::PaneComponent,
                                private jam::ListBoxModel,
                                private jam::Properties::Listener
{
public:
    FilesPane (jam::Properties parentState, jam::UUID uuid, int versionIndexToUse)
        : jam::PaneComponent (parentState, jam::Identifier::toType (Id::conflict), uuid)
        , versionIndex (versionIndexToUse)
    {
        initialise();
    }

    FilesPane (jam::Properties existingState, int versionIndexToUse)
        : jam::PaneComponent (existingState)
        , versionIndex (versionIndexToUse)
    {
        initialise();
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

        const auto targetPane { map::ConflictPane::oursFiles + versionIndex };
        auto root { getProperties().getRoot() };

        if (jam::PropertyConvert::toInt (root.getProperty (Id::focusedPane)) != targetPane)
            root.setProperty (Id::focusedPane, targetPane);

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
    static constexpr int noVersion { -1 };

    void initialise()
    {
        setWantsKeyboardFocus (true);
        list.setWantsKeyboardFocus (false);
        list.getViewport().setScrollBarsShown (true, false);
        list.setColour (map::ColourId::listBoxBackgroundColourId, jam::Colour {});
        addAndMakeVisible (list);
        getProperties().getRoot().addListener (this);
        setContent();
    }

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
            const auto path { jam::PropertyConvert::toString (file.getProperty (Id::value)) };
            const auto selected { jam::PropertyConvert::toInt (file.getProperty (Id::selectedIndex, noVersion)) };
            const bool isMarked { selected >= 0 and selected == versionIndex };
            const auto mark { isMarked ? text::Conflict::marked : text::Conflict::unmarked };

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
            or (tree.hasType (jam::Identifier::toType (Id::file)) and property == Id::selectedIndex)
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
        if (count > 0)
        {
            const auto firstFile { conflict.getChild (0) };
            EXPECT (versionIndex < firstFile.getNumChildren());

            if (const auto version { firstFile.getChild (versionIndex) }; version.isValid())
                setName (jam::PropertyConvert::toString (version.getProperty (Id::title)));
        }
        list.updateContent();

        if (count > 0)
            list.selectRow (jam::clip (jam::PropertyConvert::toInt (conflict.getProperty (Id::selectedIndex, 0)), 0, count - 1), false, true);

        list.repaint();
        repaint();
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

    int versionIndex { 0 };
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

        const auto targetPane { map::ConflictPane::oursPreview + versionIndex };
        auto root { getProperties().getRoot() };

        if (jam::PropertyConvert::toInt (root.getProperty (Id::focusedPane)) != targetPane)
            root.setProperty (Id::focusedPane, targetPane);

        consoleView.grabKeyboardFocus();
    }

private:
    static const jam::Identifier& getStageId (int index) noexcept
    {
        static const std::array<jam::Identifier, numVersions> stageIds { Id::ours, Id::theirs };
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

        setName (jam::PropertyConvert::toString (file.getProperty (Id::value)));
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
    const auto listHeightRatio { getStyle().getMetric<float> (Id::conflictListHeightRatio) };

    setOpaque (false);
    setWantsKeyboardFocus (true);

    paneUuids.at (map::ConflictPane::oursFiles) = jam::UUID {};
    MatrixComponent::add (paneUuids.at (map::ConflictPane::oursFiles), std::make_unique<FilesPane> (getProperties(), paneUuids.at (map::ConflictPane::oursFiles), 0));
    setFocusedChild (paneUuids.at (map::ConflictPane::oursFiles));

    paneUuids.at (map::ConflictPane::theirsFiles) = split (Id::right, defaultProportion);

    setFocusedChild (paneUuids.at (map::ConflictPane::oursFiles));
    paneUuids.at (map::ConflictPane::oursPreview) = split (Id::bottom, listHeightRatio);

    setFocusedChild (paneUuids.at (map::ConflictPane::theirsFiles));
    paneUuids.at (map::ConflictPane::theirsPreview) = split (Id::bottom, listHeightRatio);

    setFocusedChild (paneUuids.at (map::ConflictPane::oursFiles));

    getProperties().getRoot().addListener (this);
}

ConflictView::~ConflictView()
{
    getProperties().getRoot().removeListener (this);
}

int ConflictView::getNextPaneIndex() const noexcept
{
    return static_cast<int> (std::count_if (paneUuids.begin(), paneUuids.end(), [] (jam::UUID id) { return id != jam::UUID::none(); }));
}

std::unique_ptr<jam::OwnedComponent> ConflictView::createChild (jam::UUID uuid)
{
    const int paneIndex { getNextPaneIndex() };

    if (paneIndex == map::ConflictPane::oursFiles or paneIndex == map::ConflictPane::theirsFiles)
        return std::make_unique<FilesPane> (getProperties(), uuid, paneIndex - map::ConflictPane::oursFiles);

    const auto versionIndex { jam::clip (paneIndex - map::ConflictPane::oursPreview, 0, numVersions - 1) };
    const auto slot { static_cast<size_t> (versionIndex) };

    return std::make_unique<VersionPane> (getProperties(), uuid, versionIndex, versionGetters.at (slot).get(), versionEvents.at (slot).get());
}

std::unique_ptr<jam::OwnedComponent> ConflictView::createChild (const jam::Properties& row)
{
    const int paneIndex { getNextPaneIndex() };

    if (paneIndex == map::ConflictPane::oursFiles or paneIndex == map::ConflictPane::theirsFiles)
        return std::make_unique<FilesPane> (row, paneIndex - map::ConflictPane::oursFiles);

    const auto versionIndex { jam::clip (paneIndex - map::ConflictPane::oursPreview, 0, numVersions - 1) };
    const auto slot { static_cast<size_t> (versionIndex) };

    return std::make_unique<VersionPane> (row, versionIndex, versionGetters.at (slot).get(), versionEvents.at (slot).get());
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
            int nextPane { map::ConflictPane::oursFiles };

            for (int index { 0 }; index < numPanes; ++index)
                if (paneUuids.at (static_cast<size_t> (index)) == focusedUuid)
                    nextPane = index;

            if (jam::PropertyConvert::toInt (root.getProperty (Id::focusedPane, static_cast<int> (map::ConflictPane::oursFiles))) != nextPane)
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
    if (isShowing() and paneUuids.at (0) != jam::UUID::none())
    {
        const auto pane { jam::PropertyConvert::toInt (getProperties().getRoot().getProperty (Id::focusedPane, static_cast<int> (map::ConflictPane::oursFiles))) };
        const auto targetUuid { paneUuids.at (static_cast<size_t> (jam::clip (pane, 0, numPanes - 1))) };

        setFocusedChild (targetUuid);
        MatrixComponent::get (targetUuid).grabKeyboardFocus();
    }
}
