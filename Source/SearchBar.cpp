#include "SearchBar.h"
#include "InputView.h"

SearchBar::SearchBar (juce::ValueTree stateToUse)
    : jam::Model::Component<SearchBar> (stateToUse)
    , filterValue (state.getPropertyAsValue (Id::filterText, nullptr))
{
    setWantsKeyboardFocus (true);
    addAndMakeVisible (editor);
    InputView::registerPromptMode (editor);
    setDocument (filterValue.toString());
    editor.state.addListener (this);
    filterValue.addListener (this);
}

SearchBar::~SearchBar()
{
    filterValue.removeListener (this);
    editor.state.removeListener (this);
}

void SearchBar::resized()
{
    editor.setBounds (getLocalBounds());
}

void SearchBar::focusGained (FocusChangeType)
{
    editor.grabKeyboardFocus();
}

void SearchBar::setDocument (const juce::String& initialText)
{
    editor.setText (initialText, map::EditorMode::prompt, map::EditorMode::prompt);
}

void SearchBar::valueTreePropertyChanged (juce::ValueTree&, const juce::Identifier& property)
{
    if (property == Id::text)
    {
        const auto next { editor.state.getProperty (Id::text).toString() };

        if (filterValue.toString().compare (next) != 0)
            filterValue.setValue (next);
    }
}

void SearchBar::valueChanged (juce::Value& value)
{
    const auto next { value.toString() };

    if (editor.state.getProperty (Id::text).toString().compare (next) != 0)
        setDocument (next);
}
