#include "HistoryView.h"
#include "TITModel.h"

HistoryView::HistoryView (jam::Properties properties,
                          jam::TerminalProcessor::Getters& patchGetters,
                          jam::Registry::Events& patchEvents)
    : jam::MatrixComponent (properties.getOrCreateChildWithName (jam::Identifier::toType (Id::historyMatrix)))
    , searchBar (properties.getPropertyAsValue (Id::filterText))
    , commitModal (properties)
    , helpModal (properties)
{
    setOpaque (false);
    setWantsKeyboardFocus (true);

    MatrixComponent::add (timelineUuid, std::make_unique<TimelinePane> (getProperties(), timelineUuid));
    setFocusedChild (timelineUuid);
    filesUuid = split (Id::right);
    setFocusedChild (timelineUuid);
    getProperties().getRoot().setProperty (Id::focusedPane, static_cast<int> (map::Pane::records));

    MatrixComponent::add (viewerUuid, std::make_unique<ViewerPane> (getProperties(), viewerUuid, patchGetters, patchEvents));
    getProperties().removeChild (MatrixComponent::get (viewerUuid).getProperties());

    addChildComponent (searchBar);
    addChildComponent (commitModal);
    addChildComponent (helpModal);

    registerEvents();
    getProperties().getRoot().addListener (this);
    setPaneAssignments();
}

HistoryView::~HistoryView()
{
    getProperties().getRoot().removeListener (this);
}

std::unique_ptr<jam::OwnedComponent> HistoryView::createChild (jam::UUID uuid)
{
    return std::make_unique<FilesPane> (getProperties(), uuid);
}

std::unique_ptr<jam::OwnedComponent> HistoryView::createChild (const jam::Properties& row)
{
    return std::make_unique<FilesPane> (row);
}

void HistoryView::resized()
{
    jam::MatrixComponent::resized();

    if (timelineUuid != jam::UUID::none() and filesUuid != jam::UUID::none() and viewerUuid != jam::UUID::none())
    {
        const auto root { getProperties().getRoot() };
        const auto area { getLocalBounds() };
        const auto isInspect { jam::PropertyConvert::toInt (root.getProperty (Id::historyState, static_cast<int> (map::HistoryState::browse))) == map::HistoryState::inspect };
        const auto isZoomed { jam::PropertyConvert::toBool (root.getProperty (Id::isZoomed, false)) };
        const auto isLeftFocused { isLeftPaneFocused() };

        auto& leftPane { static_cast<jam::PaneComponent&> (MatrixComponent::get (isInspect ? filesUuid : timelineUuid)) };
        auto& rightPane { static_cast<jam::PaneComponent&> (MatrixComponent::get (isInspect ? viewerUuid : filesUuid)) };
        auto& inactivePane { MatrixComponent::get (isInspect ? timelineUuid : viewerUuid) };

        inactivePane.setVisible (false);

        if (isZoomed)
        {
            leftPane.setVisible (isLeftFocused);
            rightPane.setVisible (not isLeftFocused);
            (isLeftFocused ? leftPane : rightPane).setBounds (area);
        }
        else
        {
            leftPane.setVisible (true);
            rightPane.setVisible (true);
        }

        const auto isSearch { jam::PropertyConvert::toInt (root.getProperty (Id::mode)) == map::EditorMode::search };

        searchBar.setVisible (isSearch);

        if (isSearch)
        {
            const auto& style { getStyle() };
            const auto rows { style.getMetric<int> (Id::searchRows) };
            auto& activePane { isLeftFocused ? leftPane : rightPane };
            const auto target { getLocalArea (&activePane, activePane.getContentBounds()) };

            searchBar.setBounds (target.withTop (std::max (target.getY(), target.getBottom() - rows)));
            searchBar.toFront (false);
        }

        const auto modal { jam::PropertyConvert::toInt (root.getProperty (Id::activeModal, static_cast<int> (map::HistoryModal::none))) };

        commitModal.setVisible (modal == map::HistoryModal::commitInspect);
        helpModal.setVisible (modal == map::HistoryModal::help);

        if (commitModal.isVisible())
        {
            commitModal.setBounds (area);
            commitModal.toFront (false);
        }

        if (helpModal.isVisible())
        {
            helpModal.setBounds (area);
            helpModal.toFront (false);
        }
    }
}

void HistoryView::styleSheetChanged()
{
    resized();
}

void HistoryView::visibilityChanged()
{
    if (isVisible())
        setFocus();
}

void HistoryView::focusGained (jam::Component::FocusChangeType)
{
    setFocus();
}

void HistoryView::registerEvents()
{
    navigation.add (map::CommandId::historyShrinkLeft, [this] (int)
    {
        const auto& style { getStyle() };
        setSplitProportion (-static_cast<float> (style.getMetric<int> (Id::splitStep)) / static_cast<float> (std::max (1, getWidth())));
    });

    navigation.add (map::CommandId::historyGrowLeft, [this] (int)
    {
        const auto& style { getStyle() };
        setSplitProportion (static_cast<float> (style.getMetric<int> (Id::splitStep)) / static_cast<float> (std::max (1, getWidth())));
    });

    navigation.add (map::CommandId::historyResetSplit, [this] (int) { resetSplitProportion(); });

    events.add (Id::mode, [this] (const jam::Identifier&, jam::Properties&)
    {
        resized();
        setFocus();
    });

    events.add (Id::historyState, [this] (const jam::Identifier&, jam::Properties&)
    {
        setPaneAssignments();
        resized();
        setFocus();
    });

    events.add (Id::isZoomed, [this] (const jam::Identifier&, jam::Properties&) { resized(); });

    events.add (Id::activeModal, [this] (const jam::Identifier&, jam::Properties&)
    {
        resized();
        setFocus();
    });

    events.add (Id::focusedPane, [this] (const jam::Identifier&, jam::Properties&)
    {
        resized();
        setFocus();
    });

    events.add (Id::selectedIndex, [this] (const jam::Identifier&, jam::Properties&) { setPaneTitles(); });
    events.add (Id::isFullFileMode, [this] (const jam::Identifier&, jam::Properties&) { setPaneTitles(); });
    events.add (Id::isSplitDiff, [this] (const jam::Identifier&, jam::Properties&) { setPaneTitles(); });
    events.add (Id::isCompareMode, [this] (const jam::Identifier&, jam::Properties&) { setPaneTitles(); });

    events.add (Id::navigationSeq, [this] (const jam::Identifier&, jam::Properties&)
    {
        const auto cmd { jam::PropertyConvert::toInt (getProperties().getRoot().getProperty (Id::navigationCommand, 0)) };

        if (navigation.contains (cmd))
            navigation.get (cmd);
    });
}

void HistoryView::propertyChanged (jam::Properties& tree, const jam::Identifier& property)
{
    jam::MatrixComponent::propertyChanged (tree, property);

    if (tree == getProperties())
    {
        if (property == Id::focusedPane)
        {
            const auto focusedUuid { getFocusedChild() };
            const auto nextPane { focusedUuid == timelineUuid ? static_cast<int> (map::Pane::records)
                                : focusedUuid == filesUuid    ? static_cast<int> (map::Pane::files)
                                                              : static_cast<int> (map::Pane::text) };
            auto root { getProperties().getRoot() };

            if (focusedUuid != jam::UUID::none()
                and jam::PropertyConvert::toInt (root.getProperty (Id::focusedPane, static_cast<int> (map::Pane::records))) != nextPane)
                root.setProperty (Id::focusedPane, nextPane);
        }
    }
    else if (events.contains (property))
    {
        events.get (property, tree);
    }
}

void HistoryView::setPaneAssignments()
{
    const auto isInspect { jam::PropertyConvert::toInt (getProperties().getRoot().getProperty (Id::historyState, static_cast<int> (map::HistoryState::browse))) == map::HistoryState::inspect };
    auto edge { getProperties().getChild (0) };

    if (edge.isValid() and edge.hasType (jam::Identifier::toType (Id::edge)))
    {
        auto leftRow { MatrixComponent::get (isInspect ? filesUuid : timelineUuid).getProperties() };
        auto rightRow { MatrixComponent::get (isInspect ? viewerUuid : filesUuid).getProperties() };

        edge.removeAllChildren();
        edge.addChild (leftRow, jam::PaneEdge::headIndex);
        edge.addChild (rightRow, jam::PaneEdge::tailIndex);
    }

    setPaneTitles();
}

void HistoryView::setPaneTitles()
{
    const auto root { getProperties().getRoot() };
    const auto isInspect { jam::PropertyConvert::toInt (root.getProperty (Id::historyState, static_cast<int> (map::HistoryState::browse))) == map::HistoryState::inspect };
    const auto commit { TITModel::getActiveCommit (root) };
    const auto sha { commit.isValid() ? jam::PropertyConvert::toString (commit.getProperty (Id::shortHash)) : jam::String {} };
    auto& leftPane { MatrixComponent::get (isInspect ? filesUuid : timelineUuid) };
    auto& rightPane { MatrixComponent::get (isInspect ? viewerUuid : filesUuid) };

    if (isInspect)
    {
        const auto file { TITModel::getActiveFile (root) };
        const auto path { file.isValid() ? jam::PropertyConvert::toString (file.getProperty (Id::id)) : jam::String {} };
        const auto isFull { jam::PropertyConvert::toBool (root.getProperty (Id::isFullFileMode, false)) };
        const auto hasSplit { jam::PropertyConvert::toString (root.getProperty (Id::splitPreviewText)).isNotEmpty() };
        const std::string_view badge { isFull ? text::Reading::fullFileBadge
                                  : hasSplit ? text::Reading::splitDiffBadge
                                             : text::Reading::inlineDiffBadge };

        leftPane.setName (sha.isNotEmpty() ? jam::String { text::Reading::filesInspectTitle } + " (" + sha + ")"
                                           : jam::String { text::Reading::filesInspectTitle });
        rightPane.setName (jam::String { text::Reading::viewerTitle }
                           + (sha.isNotEmpty() and path.isNotEmpty() ? ": " + sha + ":" + path : jam::String {})
                           + " " + badge);
    }
    else
    {
        leftPane.setName (text::Reading::timelineTitle);
        rightPane.setName (sha.isNotEmpty() ? jam::String { text::Reading::filesTitle } + " (" + sha + ")"
                                            : jam::String { text::Reading::filesTitle });
    }

    leftPane.repaint();
    rightPane.repaint();
}

void HistoryView::setFocus()
{
    if (isShowing())
    {
        const auto root { getProperties().getRoot() };
        const auto modal { jam::PropertyConvert::toInt (root.getProperty (Id::activeModal, static_cast<int> (map::HistoryModal::none))) };
        const auto isSearch { jam::PropertyConvert::toInt (root.getProperty (Id::mode)) == map::EditorMode::search };
        auto* overlay { modal == map::HistoryModal::commitInspect ? static_cast<jam::Component*> (&commitModal)
                      : modal == map::HistoryModal::help          ? static_cast<jam::Component*> (&helpModal)
                      : isSearch                                  ? static_cast<jam::Component*> (&searchBar)
                                                                  : nullptr };

        if (overlay != nullptr)
        {
            overlay->grabKeyboardFocus();
        }
        else if (timelineUuid != jam::UUID::none() and filesUuid != jam::UUID::none() and viewerUuid != jam::UUID::none())
        {
            const auto focused { jam::PropertyConvert::toInt (root.getProperty (Id::focusedPane, static_cast<int> (map::Pane::records))) };
            const auto targetUuid { focused == map::Pane::records ? timelineUuid
                                  : focused == map::Pane::files   ? filesUuid
                                                                  : viewerUuid };

            setFocusedChild (targetUuid);
            MatrixComponent::get (targetUuid).grabKeyboardFocus();
        }
    }
}

bool HistoryView::isLeftPaneFocused() const noexcept
{
    const auto root { getProperties().getRoot() };
    const auto isInspect { jam::PropertyConvert::toInt (root.getProperty (Id::historyState, static_cast<int> (map::HistoryState::browse))) == map::HistoryState::inspect };
    const auto focused { jam::PropertyConvert::toInt (root.getProperty (Id::focusedPane, static_cast<int> (map::Pane::records))) };

    return (isInspect and focused == map::Pane::files) or (not isInspect and focused == map::Pane::records);
}

void HistoryView::setSplitProportion (float delta)
{
    if (auto edge { getProperties().getChild (0) }; edge.isValid() and edge.hasProperty (Id::proportions))
    {
        const auto& style { getStyle() };
        const auto totalWidth { static_cast<float> (std::max (1, getWidth())) };
        const auto minRatio { static_cast<float> (style.getMetric<int> (Id::minLeftWidth)) / totalWidth };
        const auto maxRatio { std::max (minRatio, 1.0f - static_cast<float> (style.getMetric<int> (Id::minRightWidth)) / totalWidth) };
        const auto current { jam::PropertyConvert::toFloat (edge.getProperty (Id::proportions)) };
        const auto next { jam::clip (current + delta, minRatio, maxRatio) };

        edge.setProperty (Id::proportions, static_cast<double> (next));
    }
}

void HistoryView::resetSplitProportion()
{
    if (auto edge { getProperties().getChild (0) }; edge.isValid() and edge.hasProperty (Id::proportions))
        edge.setProperty (Id::proportions, static_cast<double> (defaultProportion));
}
