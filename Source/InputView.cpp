#include "InputView.h"

InputView::InputView()
{
    setWantsKeyboardFocus (true);
    addAndMakeVisible (editor);
}

void InputView::paint (juce::Graphics& g)
{
    jassert (dynamic_cast<jam::StyleCustom*> (&getLookAndFeel()) != nullptr);

    auto& style { static_cast<jam::StyleCustom&> (getLookAndFeel()) };
    style.drawPaneBackground (g, *this);
    style.drawPaneOutline (g, *this);
}

void InputView::resized()
{
    static constexpr int borderCells { 1 };
    editor.setBounds (getLocalBounds().reduced (borderCells));
}

void InputView::focusGained (FocusChangeType)
{
    editor.grabKeyboardFocus();
}
void InputView::focusOfChildComponentChanged (FocusChangeType)
{
    repaint();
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
