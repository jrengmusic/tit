#include "CommitInspectModal.h"
#include "TITModel.h"
#include "TITStyle.h"

CommitInspectModal::CommitInspectModal (jam::Properties propertiesToUse)
{
    setProperties (propertiesToUse);
    setWantsKeyboardFocus (true);
    reader.setDefaultMode (map::EditorMode::reader);
    reader.setMode (map::EditorMode::reader);
    addAndMakeVisible (reader);
    getProperties().addListener (this);
}

CommitInspectModal::~CommitInspectModal()
{
    getProperties().removeListener (this);
}

void CommitInspectModal::paint (jam::Graphics& g)
{
    g.fillAll (findColour (map::ColourId::headerViewBackgroundColourId));

    TITStyle::drawModal (getStyle(), g, getLocalBounds(), text::Reading::commitDetailsTitle);
}

void CommitInspectModal::resized()
{
    const auto& style { getStyle() };

    reader.setBounds (TITStyle::getModalBounds (style, getLocalBounds())
                          .reduced (style.getMetric<int> (Id::modalPaddingHorizontal), style.getMetric<int> (Id::modalPaddingVertical)));
}

void CommitInspectModal::focusGained (jam::Component::FocusChangeType)
{
    reader.grabKeyboardFocus();
}

bool CommitInspectModal::keyPressed (const jam::KeyPress& key)
{
    const auto ch { key.getTextCharacter() };
    const auto code { key.getKeyCode() };
    auto root { getProperties() };

    if (code == jam::KeyPress::escapeKey or ch == Chars::lowerQ or ch == Chars::upperK)
    {
        root.setProperty (Id::activeModal, static_cast<int> (map::HistoryModal::none));
        return true;
    }

    if (const auto commit { TITModel::getActiveCommit (root) }; commit.isValid())
    {
        if (ch == Chars::lowerY)
        {
            root.setProperty (Id::clipboardText, jam::PropertyConvert::toString (commit.getProperty (Id::shortHash)));
            return true;
        }

        if (ch == Chars::upperY)
        {
            root.setProperty (Id::clipboardText, jam::PropertyConvert::toString (commit.getProperty (Id::id)));
            return true;
        }
    }

    return false;
}

void CommitInspectModal::propertyChanged (jam::Properties& tree, const jam::Identifier& property)
{
    if (property == Id::activeModal and jam::PropertyConvert::toInt (tree.getProperty (Id::activeModal, 0)) == map::HistoryModal::commitInspect)
        setContent();
}

void CommitInspectModal::setContent()
{
    const auto commit { TITModel::getActiveCommit (getProperties()) };
    jam::Strings lines;
    const auto hash { jam::PropertyConvert::toString (commit.getProperty (Id::id)) };
    const auto parents { jam::PropertyConvert::toString (commit.getProperty (Id::parents)) };
    const auto author { jam::PropertyConvert::toString (commit.getProperty (Id::author)) };
    const auto email { jam::PropertyConvert::toString (commit.getProperty (Id::email)) };
    const auto isoDate { jam::PropertyConvert::toString (commit.getProperty (Id::isoDate)) };
    const auto relDate { jam::PropertyConvert::toString (commit.getProperty (Id::relativeDate)) };
    const auto refs { jam::PropertyConvert::toString (commit.getProperty (Id::refs)) };
    const auto subject { jam::PropertyConvert::toString (commit.getProperty (Id::subject)) };
    const auto body { jam::PropertyConvert::toString (commit.getProperty (Id::body)) };
    const auto filesChanged { jam::PropertyConvert::toInt (commit.getProperty (Id::filesChanged, 0)) };
    const auto insertions { jam::PropertyConvert::toInt (commit.getProperty (Id::insertions, 0)) };
    const auto deletions { jam::PropertyConvert::toInt (commit.getProperty (Id::deletions, 0)) };

    lines.add (jam::String { text::Reading::commitFieldPrefix } + (hash.isNotEmpty() ? hash + text::Reading::copyHintSuffix : jam::String { text::Reading::unsavedBadge }));

    if (parents.isNotEmpty()) lines.add (jam::String { text::Reading::parentFieldPrefix } + parents);
    if (author.isNotEmpty())  lines.add (jam::String { text::Reading::authorFieldPrefix } + author + (email.isNotEmpty() ? jam::String::charToString (Chars::space) + static_cast<char> (Chars::lessThan) + email + static_cast<char> (Chars::greaterThan) : jam::String {}));
    if (isoDate.isNotEmpty()) lines.add (jam::String { text::Reading::dateFieldPrefix } + isoDate + (relDate.isNotEmpty() ? jam::String::charToString (Chars::space) + static_cast<char> (Chars::openParen) + relDate + static_cast<char> (Chars::closeParen) : jam::String {}));
    if (refs.isNotEmpty())    lines.add (jam::String { text::Reading::refsFieldPrefix } + refs);
    const auto separatorLength { getStyle().getMetric<int> (Id::modalSeparatorLength) };

    jam::String separatorLine;

    for (int index { 0 }; index < separatorLength; ++index)
        separatorLine += text::Header::separator;

    lines.add (separatorLine);
    lines.add (subject);

    if (body.isNotEmpty())
    {
        lines.add ({});
        lines.add (body);
    }

    lines.add (separatorLine);
    lines.add (jam::String { filesChanged } + text::Reading::filesChangedPrefix + jam::String { insertions } + text::Reading::deletionsSeparator + jam::String { deletions });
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
