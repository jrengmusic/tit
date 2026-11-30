#include "InputView.h"

InputView::InputView (juce::ValueTree stateToUse)
    : jam::Model::Component<InputView> (stateToUse)
{
    setWantsKeyboardFocus (true);
    addAndMakeVisible (editor);
    registerPromptMode (editor);
    editor.state.addListener (this);
}

void InputView::registerPromptMode (jam::TextEditor& targetEditor)
{
    targetEditor.registerMode (map::EditorMode::prompt,
                               [] (jam::TextEditor& target, const juce::KeyPress& key) { return target.setInsertKey (key); },
                               [] (const jam::TextEditor& target) { return target.getBarCaret(); },
                               false,
                               true);
}

InputView::~InputView()
{
    editor.state.removeListener (this);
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
    jassert (dynamic_cast<jam::StyleCustom*> (&getLookAndFeel()) != nullptr);

    const auto borderCells { static_cast<jam::StyleCustom&> (getLookAndFeel()).getMetric (Id::paneBorderCells) };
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

void InputView::setDocument (const juce::String& initialText, int editorMode)
{
    editor.setText (initialText, editorMode, editorMode == map::EditorMode::prompt ? map::EditorMode::prompt : map::EditorMode::normal);

    if (state.getProperty (Id::text).toString().compare (initialText) != 0)
        state.setProperty (Id::text, initialText, nullptr);
}

juce::String InputView::getText() const
{
    return editor.getTextInRange ({ 0, editor.getTotalNumChars() }).trim();
}

void InputView::valueTreePropertyChanged (juce::ValueTree&, const juce::Identifier& property)
{
    if (property == Id::text)
    {
        const auto next { editor.state.getProperty (Id::text).toString() };

        if (state.getProperty (Id::text).toString().compare (next) != 0)
            state.setProperty (Id::text, next, nullptr);
    }
}
