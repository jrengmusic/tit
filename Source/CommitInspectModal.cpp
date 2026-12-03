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
        state.setProperty (Id::activeModal, static_cast<int> (map::HistoryModal::none), nullptr);
        return true;
    }

    if (const auto commit { TITModel::getActiveCommit (state) }; commit.isValid())
    {
        if (ch == Chars::lowerY)
        {
            state.setProperty (Id::clipboardText, commit.getProperty (Id::shortHash).toString(), nullptr);
            return true;
        }

        if (ch == Chars::upperY)
        {
            state.setProperty (Id::clipboardText, commit.getProperty (Id::id).toString(), nullptr);
            return true;
        }
    }

    return false;
}
void CommitInspectModal::valueTreePropertyChanged (juce::ValueTree&, const juce::Identifier& property)
{
    if (property == Id::activeModal and static_cast<int> (state.getProperty (Id::activeModal, 0)) == map::HistoryModal::commitInspect)
        setContent();
}

void CommitInspectModal::setContent()
{
    const auto commit { TITModel::getActiveCommit (state) };
    juce::StringArray lines;
    const auto hash { commit.getProperty (Id::id).toString() };
    const auto parents { commit.getProperty (Id::parents).toString() };
    const auto author { commit.getProperty (Id::author).toString() };
    const auto email { commit.getProperty (Id::email).toString() };
    const auto isoDate { commit.getProperty (Id::isoDate).toString() };
    const auto relDate { commit.getProperty (Id::relativeDate).toString() };
    const auto refs { commit.getProperty (Id::refs).toString() };
    const auto subject { commit.getProperty (Id::subject).toString() };
    const auto body { commit.getProperty (Id::body).toString() };
    const auto filesChanged { static_cast<int> (commit.getProperty (Id::filesChanged, 0)) };
    const auto insertions { static_cast<int> (commit.getProperty (Id::insertions, 0)) };
    const auto deletions { static_cast<int> (commit.getProperty (Id::deletions, 0)) };

    lines.add ("Commit:  " + (hash.isNotEmpty() ? hash + "  [y: Copy]" : juce::String { text::Reading::unsavedBadge }));

    if (parents.isNotEmpty()) lines.add ("Parent:  " + parents);
    if (author.isNotEmpty())  lines.add ("Author:  " + author + (email.isNotEmpty() ? " <" + email + ">" : juce::String {}));
    if (isoDate.isNotEmpty()) lines.add ("Date:    " + isoDate + (relDate.isNotEmpty() ? " (" + relDate + ")" : juce::String {}));
    if (refs.isNotEmpty())    lines.add ("Refs:    " + refs);
    const auto separatorLength { jam::StyleManager::getInstance()->getMetrics<int> (jam::CssDocument::getSheetType (files::styleSheet), Id::modalSeparatorLength) };

    lines.add (juce::String::repeatedString (text::Header::separator, separatorLength));
    lines.add (subject);

    if (body.isNotEmpty())
    {
        lines.add ({});
        lines.add (body);
    }

    lines.add (juce::String::repeatedString (text::Header::separator, separatorLength));
    lines.add (juce::String { filesChanged } + " files changed, +" + juce::String { insertions } + " -" + juce::String { deletions });

    const auto text { (lines.joinIntoString ("\n") + "\n").toStdString() };
    auto document { std::make_unique<jam::AnsiDocument>() };

    document->addLines (text.data(), static_cast<int> (text.size()));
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
    const auto margin { style.getMetric (Id::modalMargin) };
    const auto width { juce::jmin (style.getMetric (Id::modalMaxWidth), juce::jmax (1, getWidth() - 2 * margin)) };
    const auto height { juce::jmin (style.getMetric (Id::modalMaxHeight), juce::jmax (1, getHeight() - 2 * margin)) };

    return getLocalBounds().withSizeKeepingCentre (width, height);
}
