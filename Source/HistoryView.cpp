#include "HistoryView.h"

HistoryView::HistoryView (juce::ValueTree stateToUse, jam::Registry::Getters& getters, jam::Registry::Events& eventsToUse)
    : jam::Model::Component<HistoryView> (stateToUse)
    , textPane (stateToUse.getChildWithName (jam::Format::toType (Id::patch)), getters, eventsToUse)
{
    setOpaque (false);
    setInterceptsMouseClicks (false, false);
    state.addListener (this);
    textPane.setMode (map::EditorMode::reader);
    setWantsKeyboardFocus (true);
    addAndMakeVisible (textPane);
    addChildComponent (searchInput);
    registerEvents();
}

void HistoryView::resized()
{
    auto content { getLocalBounds() };
    const auto isSearch { static_cast<int> (state.getProperty (Id::mode)) == map::EditorMode::search };

    searchInput.setVisible (isSearch);
    searchInput.setBounds (content.removeFromBottom (isSearch ? searchRows : 0));
    textPane.setBounds (content);
}

void HistoryView::focusGained (FocusChangeType)
{
    setFocus();
}

void HistoryView::setFocus()
{
    if (static_cast<int> (state.getProperty (Id::mode)) == map::EditorMode::search)
        searchInput.grabKeyboardFocus();
    else if (static_cast<int> (state.getProperty (Id::focusedPane)) == map::Pane::text)
        textPane.grabKeyboardFocus();
    else
        grabKeyboardFocus();
}

bool HistoryView::isHistoryMode (int mode)
{
    return mode == map::EditorMode::history or mode == map::EditorMode::search;
}

juce::ValueTree HistoryView::getSource() const
{
    return state.getChildWithName (juce::Identifier { state.getProperty (Id::source).toString() });
}

juce::ValueTree HistoryView::getCommit() const
{
    const auto source { getSource() };

    return source.getChild (static_cast<int> (source.getProperty (Id::selectedIndex)));
}

juce::ValueTree HistoryView::getFile() const
{
    const auto commit { getCommit() };

    return commit.getChild (static_cast<int> (commit.getProperty (Id::selectedIndex)));
}

void HistoryView::setSearchDocument()
{
    searchInput.setDocument();
}

juce::String HistoryView::getSearchText() const
{
    return searchInput.getText();
}

void HistoryView::registerEvents()
{
    events.add (Id::mode, [this] (const juce::Identifier&, juce::ValueTree&) { resized(); });

    events.add (Id::selectedIndex, [this] (const juce::Identifier&, juce::ValueTree& tree)
    {
        const auto isEmptyFeed { tree.hasType (jam::Format::toType (Id::reading)) and tree.getNumChildren() == 0 and getSource() == tree };

        if (isEmptyFeed and isHistoryMode (static_cast<int> (state.getProperty (Id::mode))))
        {
            state.setProperty (Id::message, text::Reading::noCommitMatches, nullptr);
            state.setProperty (Id::source, jam::Format::toType (Id::history).toString(), nullptr);
        }
    });

    events.add (Id::focusedPane, [this] (const juce::Identifier&, juce::ValueTree&)
    {
        if (hasKeyboardFocus (true))
            setFocus();
    });
}

void HistoryView::valueTreePropertyChanged (juce::ValueTree& tree, const juce::Identifier& property)
{
    if (events.contains (property))
        events.get (property, tree);
}
