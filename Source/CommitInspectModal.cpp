#include "CommitInspectModal.h"

CommitInspectModal::CommitInspectModal (juce::ValueTree stateToUse)
    : jam::Model::Component<CommitInspectModal> (stateToUse)
{
    setWantsKeyboardFocus (true);
    reader.setDefaultMode (map::EditorMode::reader);
    reader.setMode (map::EditorMode::reader);
    addAndMakeVisible (reader);
    state.addListener (this);
}

CommitInspectModal::~CommitInspectModal()
{
    state.removeListener (this);
}

void CommitInspectModal::paint (juce::Graphics& g)
{
    g.fillAll (findColour (map::ColourId::headerViewBackgroundColourId));

    const auto box { getModalBounds() };

    g.setColour (findColour (map::ColourId::alertWindowBackgroundColourId));
    g.fillRect (box);
    g.setColour (findColour (map::ColourId::paneComponentFocusedOutlineColourId));
    g.drawRect (box, 1);

    const auto titleArea { juce::Rectangle<int> { box.getX() + 2, box.getY(), juce::jmax (0, box.getWidth() - 4), 1 } };

    g.drawText (text::Reading::commitDetailsTitle, titleArea, juce::Justification::centred, true);
}

void CommitInspectModal::resized()
{
    reader.setBounds (getModalBounds().reduced (2, 1));
}

void CommitInspectModal::focusGained (juce::Component::FocusChangeType)
{
    reader.grabKeyboardFocus();
}

bool CommitInspectModal::keyPressed (const juce::KeyPress& key)
{
    const auto ch { key.getTextCharacter() };
    const auto code { key.getKeyCode() };

    if (code == juce::KeyPress::escapeKey or ch == Chars::lowerQ or ch == Chars::upperK)
    {
        state.setProperty (Id::activeModal.toJuceIdentifier(), static_cast<int> (map::HistoryModal::none), nullptr);
        return true;
    }

    if (const auto commit { TITModel::getActiveCommit (state) }; commit.isValid())
    {
        if (ch == Chars::lowerY)
        {
            state.setProperty (Id::clipboardText.toJuceIdentifier(), commit.getProperty (Id::shortHash.toJuceIdentifier()).toString(), nullptr);
            return true;
        }

        if (ch == Chars::upperY)
        {
            state.setProperty (Id::clipboardText.toJuceIdentifier(), commit.getProperty (Id::id.toJuceIdentifier()).toString(), nullptr);
            return true;
        }
    }

    return false;
}
void CommitInspectModal::valueTreePropertyChanged (juce::ValueTree&, const juce::Identifier& property)
{
    if (jam::Identifier { property } == Id::activeModal and static_cast<int> (state.getProperty (Id::activeModal.toJuceIdentifier(), 0)) == map::HistoryModal::commitInspect)
        setContent();
}

void CommitInspectModal::setContent()
{
    const auto commit { TITModel::getActiveCommit (state) };
    jam::Strings lines;
    const jam::String hash { commit.getProperty (Id::id.toJuceIdentifier()).toString() };
    const jam::String parents { commit.getProperty (Id::parents.toJuceIdentifier()).toString() };
    const jam::String author { commit.getProperty (Id::author.toJuceIdentifier()).toString() };
    const jam::String email { commit.getProperty (Id::email.toJuceIdentifier()).toString() };
    const jam::String isoDate { commit.getProperty (Id::isoDate.toJuceIdentifier()).toString() };
    const jam::String relDate { commit.getProperty (Id::relativeDate.toJuceIdentifier()).toString() };
    const jam::String refs { commit.getProperty (Id::refs.toJuceIdentifier()).toString() };
    const jam::String subject { commit.getProperty (Id::subject.toJuceIdentifier()).toString() };
    const jam::String body { commit.getProperty (Id::body.toJuceIdentifier()).toString() };
    const auto filesChanged { static_cast<int> (commit.getProperty (Id::filesChanged.toJuceIdentifier(), 0)) };
    const auto insertions { static_cast<int> (commit.getProperty (Id::insertions.toJuceIdentifier(), 0)) };
    const auto deletions { static_cast<int> (commit.getProperty (Id::deletions.toJuceIdentifier(), 0)) };

    lines.add (jam::String { "Commit:  " } + (hash.isNotEmpty() ? hash + "  [y: Copy]" : jam::String { text::Reading::unsavedBadge }));

    if (parents.isNotEmpty()) lines.add (jam::String { "Parent:  " } + parents);
    if (author.isNotEmpty())  lines.add (jam::String { "Author:  " } + author + (email.isNotEmpty() ? jam::String { " <" } + email + ">" : jam::String {}));
    if (isoDate.isNotEmpty()) lines.add (jam::String { "Date:    " } + isoDate + (relDate.isNotEmpty() ? jam::String { " (" } + relDate + ")" : jam::String {}));
    if (refs.isNotEmpty())    lines.add (jam::String { "Refs:    " } + refs);
    const auto separatorLength { jam::StyleManager::getInstance()->getMetrics<int> (jam::CssDocument::getSheetType (files::styleSheet), Id::modalSeparatorLength) };

    jam::String separatorLine;

    for (int count { 0 }; count < separatorLength; ++count)
        separatorLine += text::Header::separator;

    lines.add (separatorLine);
    lines.add (subject);

    if (body.isNotEmpty())
    {
        lines.add ({});
        lines.add (body);
    }

    lines.add (separatorLine);
    lines.add (jam::String { filesChanged } + " files changed, +" + jam::String { insertions } + " -" + jam::String { deletions });

    const auto text { lines.joinIntoString (jam::String::charToString (Chars::newline)) + static_cast<char> (Chars::newline) };
    auto document { std::make_unique<jam::AnsiDocument>() };

    document->addLines (text.data(), text.length());
    jam::Array<std::unique_ptr<jam::Document>> documents;
    documents.add (std::move (document));
    reader.setDocuments (std::move (documents));
    reader.setDefaultMode (map::EditorMode::reader);
    reader.setMode (map::EditorMode::reader);
    repaint();
}
juce::Rectangle<int> CommitInspectModal::getModalBounds() const
{
    const auto& style { static_cast<const jam::StyleCustom&> (getLookAndFeel()) };
    const auto margin { style.getMetric<int> (Id::modalMargin) };
    const auto width { juce::jmin (style.getMetric<int> (Id::modalMaxWidth), juce::jmax (1, getWidth() - 2 * margin)) };
    const auto height { juce::jmin (style.getMetric<int> (Id::modalMaxHeight), juce::jmax (1, getHeight() - 2 * margin)) };

    return getLocalBounds().withSizeKeepingCentre (width, height);
}
