#include "FilesPane.h"
#include "TITStyle.h"

FilesPane::FilesPane (jam::Model& modelToUse, juce::ValueTree parentState, jam::UUID uuid)
    : jam::PaneComponent (modelToUse, parentState, jam::Format::toType (Id::history), uuid)
{
    initialise();
}

FilesPane::FilesPane (jam::Model& modelToUse, juce::ValueTree existingState)
    : jam::PaneComponent (modelToUse, existingState)
{
    initialise();
}

void FilesPane::initialise()
{
    setWantsKeyboardFocus (true);

    fileTree.onItemSelected = [] (const juce::ValueTree& fileTreeRow)
    {
        auto parent { fileTreeRow.getParent() };

        if (parent.isValid())
            parent.setProperty (Id::selectedIndex, parent.indexOf (fileTreeRow), nullptr);
    };

    fileTree.onItemActivated = [this] (const juce::ValueTree& fileTreeRow)
    {
        auto parent { fileTreeRow.getParent() };

        if (parent.isValid())
            parent.setProperty (Id::selectedIndex, parent.indexOf (fileTreeRow), nullptr);

        model.state.setProperty (Id::historyState, static_cast<int> (map::HistoryState::inspect), nullptr);
        model.state.setProperty (Id::focusedPane, static_cast<int> (map::Pane::text), nullptr);
    };

    addAndMakeVisible (fileTree);
    registerEvents();
    model.state.addListener (this);
    setTree();
}

FilesPane::~FilesPane()
{
    model.state.removeListener (this);
}

void FilesPane::paint (juce::Graphics& g)
{
    jam::PaneComponent::paint (g);

    const auto& style { static_cast<const jam::StyleCustom&> (getLookAndFeel()) };
    auto inner { getContentBounds() };
    const auto headerRows { getHeaderRows() };
    const auto commit { TITModel::getActiveCommit (model.state) };

    if (headerRows > 0 and commit.isValid() and inner.getHeight() > headerRows + 1)
    {
        auto titleRow { inner.removeFromTop (1) };
        const auto sha { commit.getProperty (Id::shortHash).toString() };
        const auto subject { commit.getProperty (Id::subject).toString() };
        const auto author { commit.getProperty (Id::author).toString() };
        const auto relDate { commit.getProperty (Id::relativeDate).toString() };
        const auto meta { author.isNotEmpty() ? " (" + author + ", " + relDate + ")" : juce::String {} };

        if (sha.isNotEmpty())
        {
            const auto shaArea { titleRow.removeFromLeft (juce::jmin (sha.length() + 1, titleRow.getWidth())) };

            g.setFont (juce::Font { style.getMonoBoldFont() });
            g.setColour (findColour (map::ColourId::consoleHashColourId));
            g.drawText (sha, shaArea, juce::Justification::centredLeft, false);
        }

        g.setFont (juce::Font { style.getMonoFont() });
        g.setColour (findColour (map::ColourId::popupMenuTextColourId));
        g.drawText (subject + meta, titleRow, juce::Justification::centredLeft, true);

        if (headerRows > 1)
        {
            const auto& titStyle { static_cast<const TITStyle&> (getLookAndFeel()) };
            titStyle.drawBracketedShortcut (g, inner.removeFromTop (1), text::Reading::fullMessageHint,
                                            findColour (map::ColourId::paneComponentOutlineColourId),
                                            findColour (map::ColourId::footerViewTextColourId));
        }
    }

    if (inner.getHeight() >= 1)
    {
        const auto isAll { static_cast<bool> (model.state.getProperty (Id::isAllFilesMode, false)) };
        const auto& titStyle { static_cast<const TITStyle&> (getLookAndFeel()) };
        const auto dimColour { findColour (map::ColourId::paneComponentOutlineColourId) };

        titStyle.drawBracketedShortcut (g, inner.removeFromBottom (1),
                                        isAll ? text::Reading::changedFilesToggle : text::Reading::allFilesToggle,
                                        dimColour, dimColour);
    }
}
void FilesPane::resized()
{
    jam::PaneComponent::resized();

    const auto& style { static_cast<const jam::StyleCustom&> (getLookAndFeel()) };

    fileTree.setIndentSize (style.getMetric (Id::treeIndent));

    auto inner { getContentBounds() };
    const auto headerRows { getHeaderRows() };

    if (headerRows > 0 and inner.getHeight() > headerRows + 1)
        inner.removeFromTop (headerRows);

    if (inner.getHeight() > 1)
        inner.removeFromBottom (1);

    fileTree.setBounds (inner);
}

void FilesPane::focusGained (juce::Component::FocusChangeType cause)
{
    jam::PaneComponent::focusGained (cause);
    if (static_cast<int> (model.state.getProperty (Id::focusedPane)) != map::Pane::files)
        model.state.setProperty (Id::focusedPane, static_cast<int> (map::Pane::files), nullptr);
    fileTree.repaint();
}

void FilesPane::focusLost (juce::Component::FocusChangeType cause)
{
    jam::PaneComponent::focusLost (cause);
    fileTree.repaint();
}

bool FilesPane::keyPressed (const juce::KeyPress& key)
{
    if (not key.getModifiers().isAnyModifierKeyDown())
    {
        const auto ch { key.getTextCharacter() };
        const auto code { key.getKeyCode() };

        if (ch == 'j' or code == juce::KeyPress::downKey)
        {
            fileTree.moveSelectedRow (1);
            return true;
        }

        if (ch == 'k' or code == juce::KeyPress::upKey)
        {
            fileTree.moveSelectedRow (-1);
            return true;
        }

        if (ch == 'h' or code == juce::KeyPress::leftKey)
        {
            if (fileTree.collapseOrSelectParent())
                return true;

            if (static_cast<int> (model.state.getProperty (Id::historyState, static_cast<int> (map::HistoryState::browse))) == map::HistoryState::browse)
            {
                model.state.setProperty (Id::focusedPane, static_cast<int> (map::Pane::records), nullptr);
                return true;
            }
        }

        if (ch == 'l' or code == juce::KeyPress::rightKey or code == juce::KeyPress::returnKey)
            return fileTree.toggleOrActivateSelected();
    }

    return false;
}

void FilesPane::registerEvents()
{
    navigation.add (map::CommandId::historyTop, [this] (int) { fileTree.selectFirstRow(); });
    navigation.add (map::CommandId::historyBottom, [this] (int) { fileTree.selectLastRow(); });
    navigation.add (map::CommandId::historyHalfPageDown, [this] (int) { fileTree.moveHalfPage (1); });
    navigation.add (map::CommandId::historyHalfPageUp, [this] (int) { fileTree.moveHalfPage (-1); });

    events.add (Id::historyState, [this] (const juce::Identifier&, juce::ValueTree&)
    {
        resized();
        repaint();
    });

    events.add (Id::isAllFilesMode, [this] (const juce::Identifier&, juce::ValueTree&) { setTree(); });
    events.add (Id::source, [this] (const juce::Identifier&, juce::ValueTree&) { setTree(); });

    events.add (Id::filterText, [this] (const juce::Identifier&, juce::ValueTree&)
    {
        if (static_cast<int> (model.state.getProperty (Id::focusedPane)) == map::Pane::files)
            setTree();
    });

    events.add (Id::navigationSeq, [this] (const juce::Identifier&, juce::ValueTree&)
    {
        if (static_cast<int> (model.state.getProperty (Id::focusedPane)) == map::Pane::files)
        {
            const auto cmd { static_cast<int> (model.state.getProperty (Id::navigationCommand, 0)) };

            if (navigation.contains (cmd))
                navigation.get (cmd);
        }
    });

    events.add (Id::selectedIndex, [this] (const juce::Identifier&, juce::ValueTree& changedTree)
    {
        if (changedTree.hasType (jam::Format::toType (Id::allFiles))
            or changedTree.getType() == juce::Identifier { model.state.getProperty (Id::source).toString() })
            setTree();
    });
}

void FilesPane::valueTreePropertyChanged (juce::ValueTree& changedTree, const juce::Identifier& property)
{
    if (events.contains (property))
        events.get (property, changedTree);
}

void FilesPane::setTree()
{
    const auto commit { TITModel::getActiveCommit (model.state) };
    const auto isAll { static_cast<bool> (model.state.getProperty (Id::isAllFilesMode, false)) };
    const auto source { isAll ? model.state.getChildWithName (jam::Format::toType (Id::allFiles)) : commit };
    const auto queryStd { model.state.getProperty (Id::filterText).toString().trim().toStdString() };
    const auto pattern { queryStd.empty() ? jam::Fuzzy::Pattern {}
                                          : jam::Fuzzy::Pattern::parse (queryStd, jam::Fuzzy::CaseMode::smart, true, jam::Fuzzy::Scheme::path) };

    jam::HashMap<juce::String, juce::ValueTree> changedByPath;

    if (isAll and commit.isValid())
    {
        for (int i { 0 }; i < commit.getNumChildren(); ++i)
        {
            const auto child { commit.getChild (i) };

            changedByPath.addOrReplace (child.getProperty (Id::id).toString(), child);
        }
    }

    std::vector<jam::FileTreeComponent::Entry> entries;
    entries.reserve (static_cast<size_t> (source.getNumChildren()));

    for (int i { 0 }; i < source.getNumChildren(); ++i)
    {
        auto file { source.getChild (i) };
        const auto fullPath { file.getProperty (Id::id).toString() };

        if (isAll and changedByPath.contains (fullPath))
            file = changedByPath.at (fullPath);

        if (queryStd.empty() or pattern.match (fullPath.toStdString(), fuzzySlab).isMatch())
        {
            const auto [statusIconId, statusColourId] { getStatusPresentation (file.getProperty (Id::status).toString()) };
            const auto oldPath { file.getProperty (Id::oldPath).toString() };
            const auto isBinary { static_cast<int> (file.getProperty (Id::isBinary, 0)) != 0 };

            jam::FileTreeComponent::Entry entry;
            entry.path = fullPath;
            entry.displayPrefix = oldPath.isNotEmpty() ? oldPath + text::Reading::renamedArrow : juce::String {};
            entry.source = file;
            entry.statusIconId = statusIconId;
            entry.statusColourId = statusColourId;
            entry.addedCount = file.getProperty (Id::added).toString().getIntValue();
            entry.deletedCount = file.getProperty (Id::deleted).toString().getIntValue();
            entry.isBinary = isBinary;
            entry.badgeText = isBinary ? juce::String { text::Reading::binaryFileBadge } : juce::String {};
            entries.push_back (std::move (entry));
        }
    }

    fileTree.setEntries (entries);
    resized();
    repaint();
}

int FilesPane::getHeaderRows() const noexcept
{
    if (static_cast<int> (model.state.getProperty (Id::historyState, static_cast<int> (map::HistoryState::browse))) != map::HistoryState::browse)
        return 0;

    const auto commit { TITModel::getActiveCommit (model.state) };

    if (not commit.isValid())
        return 0;

    return static_cast<int> (commit.getProperty (Id::hasBody, 0)) != 0 ? 2 : 1;
}

std::pair<int, int> FilesPane::getStatusPresentation (const juce::String& status) noexcept
{
    static const jam::HashMap<char, std::pair<int, int>> presentations {
        { text::Git::statusAdded[0],    { map::IconId::gitAdded,      map::ColourId::textEditorAddedColourId    } },
        { text::Git::statusModified[0], { map::IconId::gitModified,   map::ColourId::textEditorModifiedColourId } },
        { text::Git::statusDeleted[0],  { map::IconId::gitDeleted,    map::ColourId::textEditorRemovedColourId  } },
        { text::Git::statusRenamed[0],  { map::IconId::gitRenamed,    map::ColourId::ansiColour6ColourId        } },
        { '?',                          { map::IconId::gitUntracked,  map::ColourId::textEditorAddedColourId    } },
        { 'U',                          { map::IconId::gitConflicted, map::ColourId::textEditorRemovedColourId  } },
    };

    const auto key { status.isNotEmpty() ? static_cast<char> (status[0]) : '\0' };

    return presentations.contains (key) ? presentations.at (key)
                                        : std::pair<int, int> { map::IconId::noneIconId, 0 };
}
