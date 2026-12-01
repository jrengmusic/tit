#include "ConsoleView.h"

ConsoleView::ConsoleView (juce::ValueTree stateToUse, jam::Registry::Getters& getters, jam::Registry::Events& events)
    : jam::Model::Component<ConsoleView> (stateToUse)
{
    setWantsKeyboardFocus (true);
    addAndMakeVisible (editor);
    editor.bindToProcessor (getters, Id::textEditor, jam::Format::toType (Id::winsize));
    editor.bindToEvents (events[Id::terminalInput]);
}

void ConsoleView::resized()
{
    editor.setBounds (getLocalBounds());
    state.setProperty (Id::winsize, static_cast<juce::int64> (jam::TerminalWinsize { getWidth(), getHeight(), 0, 0 }.pack()), nullptr);
}

void ConsoleView::focusGained (juce::Component::FocusChangeType)
{
    editor.grabKeyboardFocus();
}

void ConsoleView::setMode (int mode)
{
    editor.setDefaultMode (mode);
    editor.setMode (mode);
}
