#include "TextView.h"

TextView::TextView()
{
    setWantsKeyboardFocus (true);
    addAndMakeVisible (editor);
}

void TextView::resized()
{
    editor.setBounds (getLocalBounds());
}

void TextView::focusGained (juce::Component::FocusChangeType)
{
    editor.grabKeyboardFocus();
}

void TextView::setText (const juce::String& text)
{
    const auto bytes { (text + juce::String::charToString (Chars::newline)).toStdString() };
    auto document { std::make_unique<jam::AnsiDocument>() };

    document->addLines (bytes.data(), static_cast<int> (bytes.size()));
    jam::Array<std::unique_ptr<jam::Document>> documents;
    documents.add (std::move (document));
    editor.setDocuments (std::move (documents));
}
