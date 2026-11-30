#include "SearchBar.h"

SearchBar::SearchBar (juce::ValueTree stateToUse)
    : jam::Model::Component<SearchBar> (stateToUse)
    , filterValue (state.getPropertyAsValue (Id::filterText, nullptr))
{
    setWantsKeyboardFocus (true);
    editor.setMultiLine (false);
    editor.setReturnKeyStartsNewLine (false);
    editor.addListener (this);
    filterValue.addListener (this);
    editor.setText (filterValue.toString(), false);
    addAndMakeVisible (editor);
}

SearchBar::~SearchBar()
{
    filterValue.removeListener (this);
    editor.removeListener (this);
}

void SearchBar::resized()
{
    editor.setBounds (getLocalBounds());
}

void SearchBar::focusGained (FocusChangeType)
{
    editor.grabKeyboardFocus();
}

void SearchBar::textEditorTextChanged (juce::TextEditor& textEditor)
{
    filterValue.setValue (textEditor.getText());
}

void SearchBar::textEditorReturnKeyPressed (juce::TextEditor& textEditor)
{
    const auto text { textEditor.getText() };

    filterValue.setValue (text);
    state.setProperty (Id::isFilterLocked, text.isNotEmpty(), nullptr);
    state.setProperty (Id::mode, static_cast<int> (map::EditorMode::history), nullptr);
}

void SearchBar::textEditorEscapeKeyPressed (juce::TextEditor&)
{
    state.setProperty (Id::mode, static_cast<int> (map::EditorMode::history), nullptr);
}

void SearchBar::valueChanged (juce::Value& value)
{
    const auto next { value.toString() };

    if (editor.getText().compare (next) != 0)
        editor.setText (next, false);
}
