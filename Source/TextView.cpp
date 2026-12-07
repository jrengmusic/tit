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

void TextView::setText (std::string_view text)
{
    const auto bytes { jam::String { text } + static_cast<char> (Chars::newline) };
    auto document { std::make_unique<jam::AnsiDocument>() };

    document->addLines (bytes.data(), bytes.length());
    jam::Array<std::unique_ptr<jam::Document>> documents;
    documents.add (std::move (document));
    editor.setDocuments (std::move (documents));
}
