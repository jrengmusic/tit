#include "InputView.h"

InputView::InputView (jam::Properties properties, jam::Identifier textPropertyId)
    : jam::PaneComponent (properties, jam::Identifier::toType (Id::terminalInput), jam::UUID {})
    , propertyId (textPropertyId)
{
    setWantsKeyboardFocus (true);
    addAndMakeVisible (editor);
    registerPromptMode (editor);
    editor.getProperties().addListener (this);
}

void InputView::registerPromptMode (jam::TextEditor& targetEditor)
{
    targetEditor.registerMode (map::EditorMode::prompt,
                               [] (jam::TextEditor& target, const jam::KeyPress& key)
                               {
                                   const auto code { key.getKeyCode() };
                                   const bool isNavKey { code == jam::KeyPress::tabKey
                                                         or code == jam::KeyPress::upKey
                                                         or code == jam::KeyPress::downKey };
                                   return isNavKey ? false : target.setInsertKey (key);
                               },
                               [] (const jam::TextEditor& target) { return target.getBarCaret(); },
                               false,
                               true);
}

InputView::~InputView()
{
    editor.getProperties().removeListener (this);
}

void InputView::resized()
{
    jam::PaneComponent::resized();
    editor.setBounds (getContentBounds());
}

void InputView::focusGained (jam::Component::FocusChangeType cause)
{
    jam::PaneComponent::focusGained (cause);
    editor.grabKeyboardFocus();
}

void InputView::setDocument (std::string_view initialText, int editorMode)
{
    editor.setText (initialText, editorMode, editorMode == map::EditorMode::prompt ? map::EditorMode::prompt : map::EditorMode::normal);

    if (not initialText.empty())
    {
        const auto lastLine { jam::findMaximum (0, editor.getNumLines() - 1) };
        editor.setCursor (lastLine, editor.getCells (lastLine).size());
    }

    auto root { getProperties().getRoot() };

    if (jam::PropertyConvert::toString (root.getProperty (propertyId)).compare (initialText) != 0)
        root.setProperty (propertyId, jam::String { initialText });
}

jam::String InputView::getText() const
{
    return jam::String { editor.getTextInRange ({ 0, editor.getTotalNumChars() }).trim() };
}

void InputView::propertyChanged (jam::Properties&, const jam::Identifier& property)
{
    if (property == Id::text)
    {
        const auto next { jam::PropertyConvert::toString (editor.getProperties().getProperty (Id::text)) };
        auto root { getProperties().getRoot() };

        if (jam::PropertyConvert::toString (root.getProperty (propertyId)).compare (next) != 0)
            root.setProperty (propertyId, next);
    }
}
