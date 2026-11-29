#include "InputView.h"

InputView::InputView()
{
    setWantsKeyboardFocus (true);
    addAndMakeVisible (editor);
}

void InputView::resized()
{
    editor.setBounds (getLocalBounds());
}

void InputView::focusGained (FocusChangeType)
{
    editor.grabKeyboardFocus();
}

void InputView::setDocument (const juce::String& initialText)
{
    const std::string text { (initialText + juce::String::charToString (Chars::newline)).toStdString() };
    auto document { std::make_unique<jam::AnsiDocument>() };

    document->addLines (text.data(), static_cast<int> (text.size()));
    editor.setLiveBlock (std::move (document));
    editor.setDefaultMode (map::EditorMode::normal);
    editor.setMode (map::EditorMode::insert);
}

juce::String InputView::getText() const
{
    return editor.getTextInRange ({ 0, editor.getTotalNumChars() }).trim();
}
