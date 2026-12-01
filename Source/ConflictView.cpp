#include "ConflictView.h"

ConflictView::ConflictView (juce::ValueTree stateToUse, std::array<jam::RunProcessor, TITGitProcessor::numVersions>& chains)
    : jam::Model::Component<ConflictView> (stateToUse)
    , versions { { { stateToUse.getChildWithName (jam::Format::toType (Id::base)), chains.at (0).userInterfaceGetters, chains.at (0).chainEvents },
                   { stateToUse.getChildWithName (jam::Format::toType (Id::ours)), chains.at (1).userInterfaceGetters, chains.at (1).chainEvents },
                   { stateToUse.getChildWithName (jam::Format::toType (Id::theirs)), chains.at (2).userInterfaceGetters, chains.at (2).chainEvents } } }
{
    setOpaque (false);
    setInterceptsMouseClicks (false, false);
    state.addListener (this);
    setWantsKeyboardFocus (true);

    for (auto& label : labels)
        addAndMakeVisible (label);

    for (auto& version : versions)
    {
        addAndMakeVisible (version);
        version.setMode (map::EditorMode::reader);
    }
}

ConflictView::~ConflictView()
{
    state.removeListener (this);
}
void ConflictView::resized()
{
    auto content { getLocalBounds() };

    for (size_t index { 0 }; index < versions.size(); ++index)
    {
        auto column { content.removeFromLeft (content.getWidth() / static_cast<int> (versions.size() - index)) };

        labels.at (index).setBounds (column.removeFromTop (labelRows));
        versions.at (index).setBounds (column);
    }
}

void ConflictView::focusGained (juce::Component::FocusChangeType)
{
    setFocus();
}

void ConflictView::setFocus()
{
    const auto pane { static_cast<int> (state.getProperty (Id::focusedPane)) };

    if (pane == map::ConflictPane::files)
        grabKeyboardFocus();
    else
        versions.at (static_cast<size_t> (pane - map::ConflictPane::base)).grabKeyboardFocus();
}

juce::ValueTree ConflictView::getFile() const
{
    const auto conflict { state.getChildWithName (jam::Format::toType (Id::conflict)) };

    return conflict.getChild (static_cast<int> (conflict.getProperty (Id::selectedIndex)));
}

void ConflictView::setLabels()
{
    const auto file { getFile() };

    for (size_t index { 0 }; index < labels.size(); ++index)
        labels.at (index).setText (file.getChild (static_cast<int> (index)).getProperty (Id::value).toString(), juce::dontSendNotification);
}

void ConflictView::valueTreePropertyChanged (juce::ValueTree&, const juce::Identifier& property)
{
    const auto isShown { static_cast<int> (state.getProperty (Id::mode)) == map::EditorMode::conflictResolve };

    if (isShown and (property == Id::selectedIndex or property == Id::mode))
        setLabels();

    if (property == Id::focusedPane and hasKeyboardFocus (true))
        setFocus();
}
