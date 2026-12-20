#include "HelpModal.h"
#include "TITStyle.h"

HelpModal::HelpModal (jam::Properties propertiesToUse)
{
    setProperties (propertiesToUse);
    setWantsKeyboardFocus (true);

    const std::string_view helpText { text::Reading::helpModalText };

    auto document { std::make_unique<jam::AnsiDocument>() };

    document->addLines (helpText.data(), static_cast<int> (helpText.size()));
    jam::Array<std::unique_ptr<jam::Document>> documents;
    documents.add (std::move (document));
    reader.setDocuments (std::move (documents));
    reader.setDefaultMode (map::EditorMode::reader);
    reader.setMode (map::EditorMode::reader);
    addAndMakeVisible (reader);
}

void HelpModal::paint (jam::Graphics& g)
{
    g.fillAll (findColour (map::ColourId::headerViewBackgroundColourId));

    TITStyle::drawModal (getStyle(), g, getLocalBounds(), text::Reading::helpModalTitle);
}

void HelpModal::resized()
{
    const auto& style { getStyle() };

    reader.setBounds (TITStyle::getModalBounds (style, getLocalBounds())
                          .reduced (style.getMetric<int> (Id::modalPaddingHorizontal), style.getMetric<int> (Id::modalPaddingVertical)));
}

void HelpModal::focusGained (jam::Component::FocusChangeType)
{
    reader.grabKeyboardFocus();
}

bool HelpModal::keyPressed (const jam::KeyPress& key)
{
    const auto ch { key.getTextCharacter() };
    const auto code { key.getKeyCode() };

    if (code == jam::KeyPress::escapeKey or ch == Chars::lowerQ or ch == Chars::question)
    {
        getProperties().setProperty (Id::activeModal, static_cast<int> (map::HistoryModal::none));
        return true;
    }

    return false;
}
