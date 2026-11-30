#include "HistoryView.h"

class HistoryView::PaneSlot : public jam::PaneComponent
{
public:
    PaneSlot (jam::Model& modelToUse, juce::ValueTree parentState, jam::UUID uuid)
        : jam::PaneComponent (modelToUse, parentState, jam::Format::toType (Id::history), uuid)
    {
    }

    PaneSlot (jam::Model& modelToUse, juce::ValueTree existingState)
        : jam::PaneComponent (modelToUse, existingState)
    {
    }

    void resized() override
    {
        jam::PaneComponent::resized();

        const auto inner { getLocalBounds().reduced (1) };

        for (auto* child : getChildren())
            if (child->isVisible())
                child->setBounds (inner);
    }
};

HistoryView::HistoryView (TITModel& modelToUse, juce::ValueTree stateToUse,
                          jam::Registry::Getters& patchGetters, jam::Registry::Events& patchEvents)
    : jam::MatrixComponent (modelToUse, stateToUse.getOrCreateChildWithName (jam::Format::toType (Id::historyMatrix), nullptr))
    , rootState (stateToUse)
    , timelinePane (stateToUse)
    , filesPane (stateToUse)
    , viewerPane (stateToUse, patchGetters, patchEvents)
    , searchBar (stateToUse)
    , commitModal (stateToUse)
    , helpModal (stateToUse)
{
    setOpaque (false);
    setWantsKeyboardFocus (true);

    leftUuid = jam::UUID {};
    MatrixComponent::add (leftUuid, createChild (leftUuid));
    setFocusedChild (leftUuid);
    rightUuid = split (Id::right);

    addChildComponent (searchBar);
    addChildComponent (commitModal);
    addChildComponent (helpModal);

    registerEvents();
    rootState.addListener (this);
    setPaneAssignments();
}

HistoryView::~HistoryView()
{
    rootState.removeListener (this);
}

std::unique_ptr<jam::OwnedComponent> HistoryView::createChild (jam::UUID uuid)
{
    return std::make_unique<PaneSlot> (model, state, uuid);
}

std::unique_ptr<jam::OwnedComponent> HistoryView::createChild (const juce::ValueTree& row)
{
    return std::make_unique<PaneSlot> (model, row);
}

void HistoryView::resized()
{
    jam::MatrixComponent::resized();

    if (leftUuid != jam::UUID::none() and rightUuid != jam::UUID::none())
    {
        const auto area { getLocalBounds() };
        const auto isZoomed { static_cast<bool> (rootState.getProperty (Id::isZoomed, false)) };
        const auto isLeftFocused { isLeftPaneFocused() };

        auto& leftSlot { MatrixComponent::get (leftUuid) };
        auto& rightSlot { MatrixComponent::get (rightUuid) };

        if (isZoomed)
        {
            leftSlot.setVisible (isLeftFocused);
            rightSlot.setVisible (not isLeftFocused);
            (isLeftFocused ? leftSlot : rightSlot).setBounds (area);
        }
        else
        {
            leftSlot.setVisible (true);
            rightSlot.setVisible (true);
        }

        const auto isSearch { static_cast<int> (rootState.getProperty (Id::mode)) == map::EditorMode::search };

        searchBar.setVisible (isSearch);

        if (isSearch)
        {
            const auto& style { static_cast<const jam::StyleCustom&> (getLookAndFeel()) };
            const auto rows { style.getMetric (Id::searchRows) };
            const auto target { (isLeftFocused ? leftSlot : rightSlot).getBounds().reduced (1) };

            searchBar.setBounds (target.withTop (juce::jmax (target.getY(), target.getBottom() - rows)));
            searchBar.toFront (false);
        }

        const auto modal { static_cast<int> (rootState.getProperty (Id::activeModal, static_cast<int> (map::HistoryModal::none))) };

        commitModal.setVisible (modal == map::HistoryModal::commitInspect);
        helpModal.setVisible (modal == map::HistoryModal::help);

        if (commitModal.isVisible()) { commitModal.setBounds (area); commitModal.toFront (false); }
        if (helpModal.isVisible())   { helpModal.setBounds (area); helpModal.toFront (false); }
    }
}

void HistoryView::focusGained (FocusChangeType)
{
    setFocus();
}

void HistoryView::registerEvents()
{
    navigation.add (map::CommandId::historyShrinkLeft, [this] (int)
    {
        const auto& style { static_cast<const jam::StyleCustom&> (getLookAndFeel()) };
        setSplitProportion (-static_cast<float> (style.getMetric (Id::splitStep)) / static_cast<float> (juce::jmax (1, getWidth())));
    });

    navigation.add (map::CommandId::historyGrowLeft, [this] (int)
    {
        const auto& style { static_cast<const jam::StyleCustom&> (getLookAndFeel()) };
        setSplitProportion (static_cast<float> (style.getMetric (Id::splitStep)) / static_cast<float> (juce::jmax (1, getWidth())));
    });

    navigation.add (map::CommandId::historyResetSplit, [this] (int) { resetSplitProportion(); });

    events.add (Id::mode, [this] (const juce::Identifier&, juce::ValueTree&) { resized(); setFocus(); });
    events.add (Id::historyState, [this] (const juce::Identifier&, juce::ValueTree&) { setPaneAssignments(); resized(); setFocus(); });
    events.add (Id::isZoomed, [this] (const juce::Identifier&, juce::ValueTree&) { resized(); });
    events.add (Id::activeModal, [this] (const juce::Identifier&, juce::ValueTree&) { resized(); setFocus(); });
    events.add (Id::focusedPane, [this] (const juce::Identifier&, juce::ValueTree&) { resized(); setFocus(); });
    events.add (Id::selectedIndex, [this] (const juce::Identifier&, juce::ValueTree&) { setPaneTitles(); });
    events.add (Id::isFullFileMode, [this] (const juce::Identifier&, juce::ValueTree&) { setPaneTitles(); });
    events.add (Id::isSplitDiff, [this] (const juce::Identifier&, juce::ValueTree&) { setPaneTitles(); });
    events.add (Id::isCompareMode, [this] (const juce::Identifier&, juce::ValueTree&) { setPaneTitles(); });

    events.add (Id::navigationSeq, [this] (const juce::Identifier&, juce::ValueTree&)
    {
        const auto cmd { static_cast<int> (rootState.getProperty (Id::navigationCommand, 0)) };

        if (navigation.contains (cmd))
            navigation.get (cmd);
    });
}

void HistoryView::valueTreePropertyChanged (juce::ValueTree& tree, const juce::Identifier& property)
{
    jam::MatrixComponent::valueTreePropertyChanged (tree, property);

    if (events.contains (property))
        events.get (property, tree);
}

void HistoryView::setPaneAssignments()
{
    const auto isState2 { static_cast<int> (rootState.getProperty (Id::historyState, static_cast<int> (map::HistoryState::browse))) == map::HistoryState::inspect };
    auto& leftSlot { MatrixComponent::get (leftUuid) };
    auto& rightSlot { MatrixComponent::get (rightUuid) };

    timelinePane.setVisible (not isState2);
    filesPane.setVisible (true);
    viewerPane.setVisible (isState2);

    if (isState2)
    {
        leftSlot.addAndMakeVisible (filesPane);
        rightSlot.addAndMakeVisible (viewerPane);
    }
    else
    {
        leftSlot.addAndMakeVisible (timelinePane);
        rightSlot.addAndMakeVisible (filesPane);
    }

    setPaneTitles();
    leftSlot.resized();
    rightSlot.resized();
}

void HistoryView::setPaneTitles()
{
    const auto isState2 { static_cast<int> (rootState.getProperty (Id::historyState, static_cast<int> (map::HistoryState::browse))) == map::HistoryState::inspect };
    const auto commit { TITModel::getActiveCommit (rootState) };
    const auto sha { commit.isValid() ? commit.getProperty (Id::shortHash).toString() : juce::String {} };
    auto& leftSlot { MatrixComponent::get (leftUuid) };
    auto& rightSlot { MatrixComponent::get (rightUuid) };

    if (isState2)
    {
        const auto file { TITModel::getActiveFile (rootState) };
        const auto path { file.isValid() ? file.getProperty (Id::id).toString() : juce::String {} };
        const auto isFull { static_cast<bool> (rootState.getProperty (Id::isFullFileMode, false)) };
        const auto hasSplit { rootState.getProperty (Id::splitPreviewText).toString().isNotEmpty() };
        const auto badge { isFull ? juce::String { text::Reading::fullFileBadge }
                                  : hasSplit ? juce::String { text::Reading::splitDiffBadge }
                                             : juce::String { text::Reading::inlineDiffBadge } };

        leftSlot.setName (sha.isNotEmpty() ? juce::String { text::Reading::filesInspectTitle } + " (" + sha + ")"
                                           : juce::String { text::Reading::filesInspectTitle });
        rightSlot.setName (juce::String { text::Reading::viewerTitle }
                           + (sha.isNotEmpty() and path.isNotEmpty() ? ": " + sha + ":" + path : juce::String {})
                           + " " + badge);
    }
    else
    {
        leftSlot.setName (text::Reading::timelineTitle);
        rightSlot.setName (sha.isNotEmpty() ? juce::String { text::Reading::filesTitle } + " (" + sha + ")"
                                            : juce::String { text::Reading::filesTitle });
    }

    leftSlot.repaint();
    rightSlot.repaint();
}

void HistoryView::setFocus()
{
    if (isShowing())
    {
        const auto modal { static_cast<int> (rootState.getProperty (Id::activeModal, static_cast<int> (map::HistoryModal::none))) };
        const std::array<std::pair<bool, juce::Component*>, 3> overlays { {
            { modal == map::HistoryModal::commitInspect, &commitModal },
            { modal == map::HistoryModal::help, &helpModal },
            { static_cast<int> (rootState.getProperty (Id::mode)) == map::EditorMode::search, &searchBar },
        } };

        for (const auto& [isActive, target] : overlays)
        {
            if (isActive)
            {
                target->grabKeyboardFocus();
                return;
            }
        }
        const auto focused { static_cast<int> (rootState.getProperty (Id::focusedPane, static_cast<int> (map::Pane::records))) };
        if (leftUuid != jam::UUID::none() and rightUuid != jam::UUID::none())
        {
            setFocusedChild (isLeftPaneFocused() ? leftUuid : rightUuid);

            static const jam::HashMap<int, std::function<juce::Component* (HistoryView&)>> targets {
                { map::Pane::records, [] (HistoryView& view) -> juce::Component* { return &view.timelinePane; } },
                { map::Pane::files, [] (HistoryView& view) -> juce::Component* { return &view.filesPane; } },
                { map::Pane::text, [] (HistoryView& view) -> juce::Component* { return &view.viewerPane; } },
            };

            jassert (targets.contains (focused));
            targets.at (focused) (*this)->grabKeyboardFocus();

            MatrixComponent::get (leftUuid).repaint();
            MatrixComponent::get (rightUuid).repaint();
        }
    }
}

bool HistoryView::isLeftPaneFocused() const noexcept
{
    const auto isState2 { static_cast<int> (rootState.getProperty (Id::historyState, static_cast<int> (map::HistoryState::browse))) == map::HistoryState::inspect };
    const auto focused { static_cast<int> (rootState.getProperty (Id::focusedPane, static_cast<int> (map::Pane::records))) };

    return (isState2 and focused == map::Pane::files) or (not isState2 and focused == map::Pane::records);
}

void HistoryView::setSplitProportion (float delta)
{
    if (auto edge { state.getChild (0) }; edge.isValid() and edge.hasProperty (Id::proportions))
    {
        const auto& style { static_cast<const jam::StyleCustom&> (getLookAndFeel()) };
        const auto totalWidth { static_cast<float> (juce::jmax (1, getWidth())) };
        const auto minRatio { static_cast<float> (style.getMetric (Id::minLeftWidth)) / totalWidth };
        const auto maxRatio { juce::jmax (minRatio, 1.0f - static_cast<float> (style.getMetric (Id::minRightWidth)) / totalWidth) };
        const auto current { edge.getProperty (Id::proportions).toString().getFloatValue() };
        const auto next { juce::jlimit (minRatio, maxRatio, current + delta) };

        edge.setProperty (Id::proportions, juce::String (next, 3) + " " + juce::String (1.0f - next, 3), nullptr);
    }
}

void HistoryView::resetSplitProportion()
{
    if (auto edge { state.getChild (0) }; edge.isValid() and edge.hasProperty (Id::proportions))
        edge.setProperty (Id::proportions, defaultProportion, nullptr);
}