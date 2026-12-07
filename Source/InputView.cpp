#include "InputView.h"

InputView::InputView (TITModel& modelToUse, jam::Identifier textPropertyId)
    : jam::PaneComponent (modelToUse, modelToUse.state, jam::Identifier::toType (Id::terminalInput), jam::UUID {})
    , propertyId (textPropertyId)
{
    setWantsKeyboardFocus (true);
    addAndMakeVisible (editor);
    registerPromptMode (editor);
    editor.state.addListener (this);
}

void InputView::registerPromptMode (jam::TextEditor& targetEditor)
{
    targetEditor.registerMode (map::EditorMode::prompt,
                               [] (jam::TextEditor& target, const juce::KeyPress& key)
                               {
                                   const auto code { key.getKeyCode() };
                                   const bool isNavKey { code == juce::KeyPress::tabKey
                                                         or code == juce::KeyPress::upKey
                                                         or code == juce::KeyPress::downKey };
                                   return isNavKey ? false : target.setInsertKey (key);
                               },
                               [] (const jam::TextEditor& target) { return target.getBarCaret(); },
                               false,
                               true);
}
InputView::~InputView()
{
    editor.state.removeListener (this);
}

void InputView::resized()
{
    jam::PaneComponent::resized();
    editor.setBounds (getContentBounds());
}

void InputView::focusGained (juce::Component::FocusChangeType cause)
{
    jam::PaneComponent::focusGained (cause);
    editor.grabKeyboardFocus();
}

void InputView::setDocument (std::string_view initialText, int editorMode)
{
    editor.setText (initialText, editorMode, editorMode == map::EditorMode::prompt ? map::EditorMode::prompt : map::EditorMode::normal);

    if (jam::String { model.state.getProperty (propertyId.toJuceIdentifier()).toString() }.compare (initialText) != 0)
        model.state.setProperty (propertyId.toJuceIdentifier(), jam::String { initialText }.toJuceString(), nullptr);
}

jam::String InputView::getText() const
{
    return jam::String { editor.getTextInRange ({ 0, editor.getTotalNumChars() }).trim() };
}

void InputView::valueTreePropertyChanged (juce::ValueTree&, const juce::Identifier& property)
{
    if (jam::Identifier { property } == Id::text)
    {
        const auto next { editor.state.getProperty (Id::text.toJuceIdentifier()).toString() };

        if (model.state.getProperty (propertyId.toJuceIdentifier()).toString().compare (next) != 0)
            model.state.setProperty (propertyId.toJuceIdentifier(), next, nullptr);
    }
}
