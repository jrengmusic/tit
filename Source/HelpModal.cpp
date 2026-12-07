#include "HelpModal.h"

HelpModal::HelpModal (juce::ValueTree stateToUse)
    : jam::Model::Component<HelpModal> (stateToUse)
{
    setWantsKeyboardFocus (true);

    static constexpr std::string_view helpText {
        "NAVIGATION\n"
        "  j / k / Up / Down       Move selection or scroll\n"
        "  gg / G                  Jump to top / bottom\n"
        "  Ctrl-d / Ctrl-u         Half-page down / up\n"
        "  Enter / l               Inspect Files (State 1) or Viewer (State 2)\n"
        "  h / Esc                 Collapse folder / unwind state stack\n\n"
        "PANES & ZOOM\n"
        "  Tab / Ctrl-w w          Cycle focus between visible panes\n"
        "  Ctrl-w h / l            Focus left / right pane\n"
        "  Ctrl-w < / >            Resize divider left / right (4 cols)\n"
        "  Ctrl-w =                Reset divider to 50/50\n"
        "  z / Ctrl-w z            Toggle 100% pane zoom\n\n"
        "FILES, DIFF & HISTORY\n"
        "  t                       Toggle Changed Files / All Files\n"
        "  v                       Toggle Diff / Full File in Viewer\n"
        "  s                       Toggle Split / Inline Diff (width >= 100)\n"
        "  w                       Toggle ignore whitespace (-w)\n"
        "  c                       Toggle Compare-With-Current (Unsaved/HEAD)\n"
        "  H                       Filter Timeline to selected file (--follow)\n"
        "  /                       Fuzzy filter active pane (Enter locks)\n\n"
        "YANK & MODALS\n"
        "  y                       Copy Short SHA (Timeline) or Path (Files/Viewer)\n"
        "  Y                       Copy Full SHA (Timeline) or sha:path (Files/Viewer)\n"
        "  yc                      Copy Commit Message\n"
        "  K / Right-Click         Open Commit Details Modal\n"
        "  ?                       Toggle this Help Modal\n"
    };

    auto document { std::make_unique<jam::AnsiDocument>() };

    document->addLines (helpText.data(), static_cast<int> (helpText.size()));
    jam::Array<std::unique_ptr<jam::Document>> documents;
    documents.add (std::move (document));
    reader.setDocuments (std::move (documents));
    reader.setDefaultMode (map::EditorMode::reader);
    reader.setMode (map::EditorMode::reader);
    addAndMakeVisible (reader);
}

void HelpModal::paint (juce::Graphics& g)
{
    g.fillAll (findColour (map::ColourId::headerViewBackgroundColourId));

    const auto box { getModalBounds() };

    g.setColour (findColour (map::ColourId::alertWindowBackgroundColourId));
    g.fillRect (box);
    g.setColour (findColour (map::ColourId::paneComponentFocusedOutlineColourId));
    g.drawRect (box, 1);

    const auto titleArea { juce::Rectangle<int> { box.getX() + 2, box.getY(), juce::jmax (0, box.getWidth() - 4), 1 } };

    g.drawText (text::Reading::helpModalTitle, titleArea, juce::Justification::centred, true);
}

void HelpModal::resized()
{
    reader.setBounds (getModalBounds().reduced (2, 1));
}

void HelpModal::focusGained (juce::Component::FocusChangeType)
{
    reader.grabKeyboardFocus();
}

bool HelpModal::keyPressed (const juce::KeyPress& key)
{
    const auto ch { key.getTextCharacter() };
    const auto code { key.getKeyCode() };

    if (code == juce::KeyPress::escapeKey or ch == Chars::lowerQ or ch == Chars::question)
    {
        state.setProperty (Id::activeModal.toJuceIdentifier(), static_cast<int> (map::HistoryModal::none), nullptr);
        return true;
    }

    return false;
}

juce::Rectangle<int> HelpModal::getModalBounds() const
{
    const auto& style { static_cast<const jam::StyleCustom&> (getLookAndFeel()) };
    const auto margin { style.getMetric<int> (Id::modalMargin) };
    const auto width { juce::jmin (style.getMetric<int> (Id::modalMaxWidth), juce::jmax (1, getWidth() - 2 * margin)) };
    const auto height { juce::jmin (style.getMetric<int> (Id::modalMaxHeight), juce::jmax (1, getHeight() - 2 * margin)) };

    return getLocalBounds().withSizeKeepingCentre (width, height);
}
