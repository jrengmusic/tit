#include "ConflictView.h"
#include "ListNavigation.h"
#include "TITStyle.h"

class ConflictView::FilesPane : public jam::PaneComponent,
                                private juce::ListBoxModel,
                                private juce::ValueTree::Listener
{
public:
    FilesPane (jam::Model& modelToUse, juce::ValueTree parentState, jam::UUID uuid)
        : jam::PaneComponent (modelToUse, parentState, jam::Identifier::toType (Id::conflict), uuid)
    {
        setName (text::Reading::filesInspectTitle);
        setWantsKeyboardFocus (true);
        list.setRowHeight (jam::StyleManager::getInstance()->getMetrics<int> (jam::CssDocument::getSheetType (files::styleSheet), Id::listRowHeight));
        list.setWantsKeyboardFocus (false);
        list.getViewport()->setScrollBarsShown (true, false);
        list.setColour (juce::ListBox::backgroundColourId, juce::Colours::transparentBlack);
        addAndMakeVisible (list);
        model.state.addListener (this);
        setContent();
    }

    ~FilesPane() override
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

        if (static_cast<int> (model.state.getProperty (Id::focusedPane.toJuceIdentifier())) != map::ConflictPane::files)
            model.state.setProperty (Id::focusedPane.toJuceIdentifier(), static_cast<int> (map::ConflictPane::files), nullptr);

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
        return model.state.getChildWithName (jam::Identifier::toType (Id::conflict).toJuceIdentifier()).getNumChildren();
    }

    void paintListBoxItem (int rowNumber, juce::Graphics& g, int width, int height, bool rowIsSelected) override
    {
        const auto conflict { model.state.getChildWithName (jam::Identifier::toType (Id::conflict).toJuceIdentifier()) };

        if (const auto file { conflict.getChild (rowNumber) }; file.isValid())
        {
            const auto& style { static_cast<const TITStyle&> (getLookAndFeel()) };
            const auto gap { list.getViewport()->isVerticalScrollBarShown() ? style.getScrollBarContentGap() : 0 };
            const auto mark { file.getProperty (Id::attribute.toJuceIdentifier()).toString() };
            const auto path { file.getProperty (Id::value.toJuceIdentifier()).toString() };
            const bool isMarked { static_cast<int> (file.getProperty (Id::selectedIndex.toJuceIdentifier(), -1)) >= 0 };

            style.drawListRow (g, { 0, 0, juce::jmax (0, width - gap), height }, path, mark,
                               isMarked ? map::TerminalColourId::consoleSuccessColourId : map::ColourId::paneComponentOutlineColourId,
                               rowIsSelected and hasKeyboardFocus (true), false);
        }
    }

    void selectedRowsChanged (int lastRowSelected) override
    {
        auto conflict { model.state.getChildWithName (jam::Identifier::toType (Id::conflict).toJuceIdentifier()) };

        if (lastRowSelected >= 0 and lastRowSelected < conflict.getNumChildren())
            conflict.setProperty (Id::selectedIndex.toJuceIdentifier(), lastRowSelected, nullptr);
    }

    void valueTreePropertyChanged (juce::ValueTree& tree, const juce::Identifier& property) override
    {
        if ((tree.hasType (jam::Identifier::toType (Id::conflict).toJuceIdentifier()) and jam::Identifier { property } == Id::selectedIndex)
            or (tree.hasType (jam::Identifier::toType (Id::file).toJuceIdentifier()) and (jam::Identifier { property } == Id::attribute or jam::Identifier { property } == Id::selectedIndex))
            or jam::Identifier { property } == Id::mode)
            setContent();
    }

    void valueTreeChildAdded (juce::ValueTree& parent, juce::ValueTree&) override
    {
        if (parent.hasType (jam::Identifier::toType (Id::conflict).toJuceIdentifier()))
            setContent();
    }

    void valueTreeChildRemoved (juce::ValueTree& parent, juce::ValueTree&, int) override
    {
        if (parent.hasType (jam::Identifier::toType (Id::conflict).toJuceIdentifier()))
            setContent();
    }

    void setContent()
    {
        const auto conflict { model.state.getChildWithName (jam::Identifier::toType (Id::conflict).toJuceIdentifier()) };
        const auto count { conflict.getNumChildren() };

        list.updateContent();

        if (count > 0)
            list.selectRow (juce::jlimit (0, count - 1, static_cast<int> (conflict.getProperty (Id::selectedIndex.toJuceIdentifier(), 0))), false, true);

        list.repaint();
    }

    void moveSelection (int delta)
    {
        auto conflict { model.state.getChildWithName (jam::Identifier::toType (Id::conflict).toJuceIdentifier()) };
        const auto count { conflict.getNumChildren() };

        if (count > 0)
        {
            const auto current { static_cast<int> (conflict.getProperty (Id::selectedIndex.toJuceIdentifier(), 0)) };
            conflict.setProperty (Id::selectedIndex.toJuceIdentifier(), juce::jlimit (0, count - 1, current + delta), nullptr);
        }
    }

    juce::ListBox list { {}, this };
};

class ConflictView::VersionPane : public jam::PaneComponent,
                                  private juce::ValueTree::Listener
{
public:
    VersionPane (jam::Model& modelToUse, juce::ValueTree parentState, jam::UUID uuid,
                 int versionIndexToUse, jam::TerminalProcessor::Getters& getters, jam::Registry::Events& events)
        : jam::PaneComponent (modelToUse, parentState, jam::Identifier::toType (Id::conflict), uuid)
        , versionIndex (versionIndexToUse)
        , consoleView (modelToUse.state.getChildWithName (jam::Identifier::toType (getStageId (versionIndexToUse)).toJuceIdentifier()),
                       getters, events)
    {
        initialise();
    }

    VersionPane (jam::Model& modelToUse, juce::ValueTree existingState,
                 int versionIndexToUse, jam::TerminalProcessor::Getters& getters, jam::Registry::Events& events)
        : jam::PaneComponent (modelToUse, existingState)
        , versionIndex (versionIndexToUse)
        , consoleView (modelToUse.state.getChildWithName (jam::Identifier::toType (getStageId (versionIndexToUse)).toJuceIdentifier()),
                       getters, events)
    {
        initialise();
    }

    ~VersionPane() override
    {
        model.state.removeListener (this);
    }

    void resized() override
    {
        jam::PaneComponent::resized();
        consoleView.setBounds (getContentBounds());
    }

    void focusGained (juce::Component::FocusChangeType cause) override
    {
        jam::PaneComponent::focusGained (cause);

        const auto targetPane { map::ConflictPane::base + versionIndex };

        if (static_cast<int> (model.state.getProperty (Id::focusedPane.toJuceIdentifier())) != targetPane)
            model.state.setProperty (Id::focusedPane.toJuceIdentifier(), targetPane, nullptr);

        consoleView.grabKeyboardFocus();
    }

private:
    static const jam::Identifier& getStageId (int index) noexcept
    {
        static const std::array<jam::Identifier, numVersions> stageIds { Id::base, Id::ours, Id::theirs };
        return stageIds.at (static_cast<size_t> (juce::jlimit (0, numVersions - 1, index)));
    }

    void initialise()
    {
        setWantsKeyboardFocus (true);
        consoleView.setMode (map::EditorMode::reader);
        addAndMakeVisible (consoleView);
        model.state.addListener (this);
        setTitle();
    }

    void valueTreePropertyChanged (juce::ValueTree& tree, const juce::Identifier& property) override
    {
        if ((tree.hasType (jam::Identifier::toType (Id::conflict).toJuceIdentifier()) and jam::Identifier { property } == Id::selectedIndex) or jam::Identifier { property } == Id::mode)
            setTitle();
    }

    void valueTreeChildAdded (juce::ValueTree& parent, juce::ValueTree&) override
    {
        if (parent.hasType (jam::Identifier::toType (Id::conflict).toJuceIdentifier()))
            setTitle();
    }

    void setTitle()
    {
        const auto conflict { model.state.getChildWithName (jam::Identifier::toType (Id::conflict).toJuceIdentifier()) };
        const auto file { conflict.getChild (static_cast<int> (conflict.getProperty (Id::selectedIndex.toJuceIdentifier(), 0))) };

        setName (jam::String { file.getChild (versionIndex).getProperty (Id::value.toJuceIdentifier()).toString() }.upTo (jam::String::charToString (Chars::newline), false).toJuceString());
        repaint();
    }

    int versionIndex;
    jam::ConsoleView consoleView;
};

ConflictView::ConflictView (TITModel& modelToUse, VersionGetters gettersToUse, VersionEvents eventsToUse)
    : jam::MatrixComponent (modelToUse, modelToUse.state.getOrCreateChildWithName (jam::Identifier::toType (Id::conflictMatrix).toJuceIdentifier(), nullptr))
    , versionGetters (gettersToUse)
    , versionEvents (eventsToUse)
{
    static constexpr float versionSplitRatio { 1.0f / static_cast<float> (numVersions) };
    const auto listRatio { jam::StyleManager::getInstance()->getMetrics<float> (jam::CssDocument::getSheetType (files::styleSheet), Id::conflictListWidthRatio) };

    setOpaque (false);
    setWantsKeyboardFocus (true);

    MatrixComponent::add (filesUuid, std::make_unique<FilesPane> (model, state, filesUuid));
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

    model.state.addListener (this);
}

ConflictView::~ConflictView()
{
    model.state.removeListener (this);
}

std::unique_ptr<jam::OwnedComponent> ConflictView::createChild (jam::UUID uuid)
{
    const auto index { juce::jlimit (0, numVersions - 1, nextVersionIndex) };
    const auto slot { static_cast<size_t> (index) };

    return std::make_unique<VersionPane> (model, state, uuid, index, versionGetters.at (slot).get(), versionEvents.at (slot).get());
}

std::unique_ptr<jam::OwnedComponent> ConflictView::createChild (const juce::ValueTree& row)
{
    const auto index { juce::jlimit (0, numVersions - 1, nextVersionIndex) };
    const auto slot { static_cast<size_t> (index) };

    return std::make_unique<VersionPane> (model, row, index, versionGetters.at (slot).get(), versionEvents.at (slot).get());
}

void ConflictView::visibilityChanged()
{
    if (isVisible())
        setFocus();
}

void ConflictView::focusGained (juce::Component::FocusChangeType)
{
    setFocus();
}

juce::ValueTree ConflictView::getFile() const
{
    const auto conflict { model.state.getChildWithName (jam::Identifier::toType (Id::conflict).toJuceIdentifier()) };

    return conflict.getChild (static_cast<int> (conflict.getProperty (Id::selectedIndex.toJuceIdentifier(), 0)));
}

void ConflictView::valueTreePropertyChanged (juce::ValueTree& tree, const juce::Identifier& property)
{
    jam::MatrixComponent::valueTreePropertyChanged (tree, property);

    if (tree == state and jam::Identifier { property } == Id::focusedPane)
    {
        const auto focusedUuid { getFocusedChild() };

        if (focusedUuid != jam::UUID::none())
        {
            const auto nextPane { focusedUuid == filesUuid          ? static_cast<int> (map::ConflictPane::files)
                                : focusedUuid == versionUuids.at (0) ? static_cast<int> (map::ConflictPane::base)
                                : focusedUuid == versionUuids.at (1) ? static_cast<int> (map::ConflictPane::ours)
                                                                     : static_cast<int> (map::ConflictPane::theirs) };

            if (static_cast<int> (model.state.getProperty (Id::focusedPane.toJuceIdentifier(), static_cast<int> (map::ConflictPane::files))) != nextPane)
                model.state.setProperty (Id::focusedPane.toJuceIdentifier(), nextPane, nullptr);
        }
    }
    else if (jam::Identifier { property } == Id::focusedPane and static_cast<int> (model.state.getProperty (Id::mode.toJuceIdentifier())) == map::EditorMode::conflictResolve)
    {
        setFocus();
    }
}

void ConflictView::setFocus()
{
    if (isShowing() and filesUuid != jam::UUID::none() and versionUuids.at (0) != jam::UUID::none())
    {
        const auto pane { static_cast<int> (model.state.getProperty (Id::focusedPane.toJuceIdentifier(), static_cast<int> (map::ConflictPane::files))) };
        const auto targetUuid { pane == map::ConflictPane::files
                                    ? filesUuid
                                    : versionUuids.at (static_cast<size_t> (juce::jlimit (0, numVersions - 1, pane - map::ConflictPane::base))) };

        setFocusedChild (targetUuid);
        MatrixComponent::get (targetUuid).grabKeyboardFocus();
    }
}
