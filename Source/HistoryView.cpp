#include "HistoryView.h"

HistoryView::HistoryView (TITModel& modelToUse,
                          jam::TerminalProcessor::Getters& patchGetters,
                          jam::Registry::Events& patchEvents)
    : jam::MatrixComponent (modelToUse, modelToUse.state.getOrCreateChildWithName (jam::Identifier::toType (Id::historyMatrix).toJuceIdentifier(), nullptr))
    , searchBar (modelToUse.state.getPropertyAsValue (Id::filterText.toJuceIdentifier(), nullptr), getLookAndFeel())
    , commitModal (modelToUse.state)
    , helpModal (modelToUse.state)
{
    setOpaque (false);
    setWantsKeyboardFocus (true);

    MatrixComponent::add (timelineUuid, std::make_unique<TimelinePane> (model, state, timelineUuid));
    setFocusedChild (timelineUuid);
    filesUuid = split (Id::right);
    setFocusedChild (timelineUuid);
    model.state.setProperty (Id::focusedPane.toJuceIdentifier(), static_cast<int> (map::Pane::records), nullptr);

    MatrixComponent::add (viewerUuid, std::make_unique<ViewerPane> (model, state, viewerUuid, patchGetters, patchEvents));
    state.removeChild (MatrixComponent::get (viewerUuid).getValueTree(), nullptr);

    addChildComponent (searchBar);
    addChildComponent (commitModal);
    addChildComponent (helpModal);

    registerEvents();
    model.state.addListener (this);
    setPaneAssignments();
}

HistoryView::~HistoryView()
{
    model.state.removeListener (this);
}

std::unique_ptr<jam::OwnedComponent> HistoryView::createChild (jam::UUID uuid)
{
    return std::make_unique<FilesPane> (model, state, uuid);
}

std::unique_ptr<jam::OwnedComponent> HistoryView::createChild (const juce::ValueTree& row)
{
    return std::make_unique<FilesPane> (model, row);
}

void HistoryView::resized()
{
    jam::MatrixComponent::resized();

    if (timelineUuid != jam::UUID::none() and filesUuid != jam::UUID::none() and viewerUuid != jam::UUID::none())
    {
        const auto area { getLocalBounds() };
        const auto isInspect { static_cast<int> (model.state.getProperty (Id::historyState.toJuceIdentifier(), static_cast<int> (map::HistoryState::browse))) == map::HistoryState::inspect };
        const auto isZoomed { static_cast<bool> (model.state.getProperty (Id::isZoomed.toJuceIdentifier(), false)) };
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

        const auto isSearch { static_cast<int> (model.state.getProperty (Id::mode.toJuceIdentifier())) == map::EditorMode::search };

        searchBar.setVisible (isSearch);

        if (isSearch)
        {
            const auto& style { static_cast<const jam::StyleCustom&> (getLookAndFeel()) };
            const auto rows { style.getMetric<int> (Id::searchRows) };
            auto& activePane { isLeftFocused ? leftPane : rightPane };
            const auto target { getLocalArea (&activePane, activePane.getContentBounds()) };

            searchBar.setBounds (target.withTop (juce::jmax (target.getY(), target.getBottom() - rows)));
            searchBar.toFront (false);
        }

        const auto modal { static_cast<int> (model.state.getProperty (Id::activeModal.toJuceIdentifier(), static_cast<int> (map::HistoryModal::none))) };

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

void HistoryView::lookAndFeelChanged()
{
    resized();
}

void HistoryView::visibilityChanged()
{
    if (isVisible())
        setFocus();
}

void HistoryView::focusGained (juce::Component::FocusChangeType)
{
    setFocus();
}

void HistoryView::registerEvents()
{
    navigation.add (map::CommandId::historyShrinkLeft, [this] (int)
    {
        const auto& style { static_cast<const jam::StyleCustom&> (getLookAndFeel()) };
        setSplitProportion (-static_cast<float> (style.getMetric<int> (Id::splitStep)) / static_cast<float> (juce::jmax (1, getWidth())));
    });

    navigation.add (map::CommandId::historyGrowLeft, [this] (int)
    {
        const auto& style { static_cast<const jam::StyleCustom&> (getLookAndFeel()) };
        setSplitProportion (static_cast<float> (style.getMetric<int> (Id::splitStep)) / static_cast<float> (juce::jmax (1, getWidth())));
    });

    navigation.add (map::CommandId::historyResetSplit, [this] (int) { resetSplitProportion(); });

    events.add (Id::mode, [this] (const jam::Identifier&, juce::ValueTree&)
    {
        resized();
        setFocus();
    });

    events.add (Id::historyState, [this] (const jam::Identifier&, juce::ValueTree&)
    {
        setPaneAssignments();
        resized();
        setFocus();
    });

    events.add (Id::isZoomed, [this] (const jam::Identifier&, juce::ValueTree&) { resized(); });

    events.add (Id::activeModal, [this] (const jam::Identifier&, juce::ValueTree&)
    {
        resized();
        setFocus();
    });

    events.add (Id::focusedPane, [this] (const jam::Identifier&, juce::ValueTree&)
    {
        resized();
        setFocus();
    });

    events.add (Id::selectedIndex, [this] (const jam::Identifier&, juce::ValueTree&) { setPaneTitles(); });
    events.add (Id::isFullFileMode, [this] (const jam::Identifier&, juce::ValueTree&) { setPaneTitles(); });
    events.add (Id::isSplitDiff, [this] (const jam::Identifier&, juce::ValueTree&) { setPaneTitles(); });
    events.add (Id::isCompareMode, [this] (const jam::Identifier&, juce::ValueTree&) { setPaneTitles(); });

    events.add (Id::navigationSeq, [this] (const jam::Identifier&, juce::ValueTree&)
    {
        const auto cmd { static_cast<int> (model.state.getProperty (Id::navigationCommand.toJuceIdentifier(), 0)) };

        if (navigation.contains (cmd))
            navigation.get (cmd);
    });
}

void HistoryView::valueTreePropertyChanged (juce::ValueTree& tree, const juce::Identifier& property)
{
    jam::MatrixComponent::valueTreePropertyChanged (tree, property);

    if (tree == state)
    {
        if (jam::Identifier { property } == Id::focusedPane)
        {
            const auto focusedUuid { getFocusedChild() };
            const auto nextPane { focusedUuid == timelineUuid ? static_cast<int> (map::Pane::records)
                                : focusedUuid == filesUuid    ? static_cast<int> (map::Pane::files)
                                                              : static_cast<int> (map::Pane::text) };

            if (focusedUuid != jam::UUID::none()
                and static_cast<int> (model.state.getProperty (Id::focusedPane.toJuceIdentifier(), static_cast<int> (map::Pane::records))) != nextPane)
                model.state.setProperty (Id::focusedPane.toJuceIdentifier(), nextPane, nullptr);
        }
    }
    else if (const jam::Identifier changedProperty { property }; events.contains (changedProperty))
    {
        events.get (changedProperty, tree);
    }
}

void HistoryView::setPaneAssignments()
{
    const auto isInspect { static_cast<int> (model.state.getProperty (Id::historyState.toJuceIdentifier(), static_cast<int> (map::HistoryState::browse))) == map::HistoryState::inspect };
    auto edge { state.getChild (0) };

    if (edge.isValid() and edge.hasType (jam::Identifier::toType (Id::edge).toJuceIdentifier()))
    {
        auto leftRow { MatrixComponent::get (isInspect ? filesUuid : timelineUuid).getValueTree() };
        auto rightRow { MatrixComponent::get (isInspect ? viewerUuid : filesUuid).getValueTree() };

        edge.removeAllChildren (nullptr);
        edge.addChild (leftRow, jam::PaneEdge::headIndex, nullptr);
        edge.addChild (rightRow, jam::PaneEdge::tailIndex, nullptr);
    }

    setPaneTitles();
}

void HistoryView::setPaneTitles()
{
    const auto isInspect { static_cast<int> (model.state.getProperty (Id::historyState.toJuceIdentifier(), static_cast<int> (map::HistoryState::browse))) == map::HistoryState::inspect };
    const auto commit { TITModel::getActiveCommit (model.state) };
    const auto sha { commit.isValid() ? commit.getProperty (Id::shortHash.toJuceIdentifier()).toString() : juce::String {} };
    auto& leftPane { MatrixComponent::get (isInspect ? filesUuid : timelineUuid) };
    auto& rightPane { MatrixComponent::get (isInspect ? viewerUuid : filesUuid) };

    if (isInspect)
    {
        const auto file { TITModel::getActiveFile (model.state) };
        const auto path { file.isValid() ? file.getProperty (Id::id.toJuceIdentifier()).toString() : juce::String {} };
        const auto isFull { static_cast<bool> (model.state.getProperty (Id::isFullFileMode.toJuceIdentifier(), false)) };
        const auto hasSplit { model.state.getProperty (Id::splitPreviewText.toJuceIdentifier()).toString().isNotEmpty() };
        const auto badge { isFull ? juce::String { text::Reading::fullFileBadge }
                                  : hasSplit ? juce::String { text::Reading::splitDiffBadge }
                                             : juce::String { text::Reading::inlineDiffBadge } };

        leftPane.setName (sha.isNotEmpty() ? juce::String { text::Reading::filesInspectTitle } + " (" + sha + ")"
                                           : juce::String { text::Reading::filesInspectTitle });
        rightPane.setName (juce::String { text::Reading::viewerTitle }
                           + (sha.isNotEmpty() and path.isNotEmpty() ? ": " + sha + ":" + path : juce::String {})
                           + " " + badge);
    }
    else
    {
        leftPane.setName (text::Reading::timelineTitle);
        rightPane.setName (sha.isNotEmpty() ? juce::String { text::Reading::filesTitle } + " (" + sha + ")"
                                            : juce::String { text::Reading::filesTitle });
    }

    leftPane.repaint();
    rightPane.repaint();
}

void HistoryView::setFocus()
{
    if (isShowing())
    {
        const auto modal { static_cast<int> (model.state.getProperty (Id::activeModal.toJuceIdentifier(), static_cast<int> (map::HistoryModal::none))) };
        const auto isSearch { static_cast<int> (model.state.getProperty (Id::mode.toJuceIdentifier())) == map::EditorMode::search };
        auto* overlay { modal == map::HistoryModal::commitInspect ? static_cast<juce::Component*> (&commitModal)
                      : modal == map::HistoryModal::help          ? static_cast<juce::Component*> (&helpModal)
                      : isSearch                                  ? static_cast<juce::Component*> (&searchBar)
                                                                  : nullptr };

        if (overlay != nullptr)
        {
            overlay->grabKeyboardFocus();
        }
        else if (timelineUuid != jam::UUID::none() and filesUuid != jam::UUID::none() and viewerUuid != jam::UUID::none())
        {
            const auto focused { static_cast<int> (model.state.getProperty (Id::focusedPane.toJuceIdentifier(), static_cast<int> (map::Pane::records))) };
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
    const auto isInspect { static_cast<int> (model.state.getProperty (Id::historyState.toJuceIdentifier(), static_cast<int> (map::HistoryState::browse))) == map::HistoryState::inspect };
    const auto focused { static_cast<int> (model.state.getProperty (Id::focusedPane.toJuceIdentifier(), static_cast<int> (map::Pane::records))) };

    return (isInspect and focused == map::Pane::files) or (not isInspect and focused == map::Pane::records);
}

void HistoryView::setSplitProportion (float delta)
{
    if (auto edge { state.getChild (0) }; edge.isValid() and edge.hasProperty (Id::proportions.toJuceIdentifier()))
    {
        const auto& style { static_cast<const jam::StyleCustom&> (getLookAndFeel()) };
        const auto totalWidth { static_cast<float> (juce::jmax (1, getWidth())) };
        const auto minRatio { static_cast<float> (style.getMetric<int> (Id::minLeftWidth)) / totalWidth };
        const auto maxRatio { juce::jmax (minRatio, 1.0f - static_cast<float> (style.getMetric<int> (Id::minRightWidth)) / totalWidth) };
        const auto current { static_cast<float> (edge.getProperty (Id::proportions.toJuceIdentifier())) };
        const auto next { juce::jlimit (minRatio, maxRatio, current + delta) };

        edge.setProperty (Id::proportions.toJuceIdentifier(), next, nullptr);
    }
}

void HistoryView::resetSplitProportion()
{
    if (auto edge { state.getChild (0) }; edge.isValid() and edge.hasProperty (Id::proportions.toJuceIdentifier()))
        edge.setProperty (Id::proportions.toJuceIdentifier(), defaultProportion, nullptr);
}
