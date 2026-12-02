#include "FilesPane.h"
#include "ListNavigation.h"
#include "TITStyle.h"

FilesPane::FilesPane (jam::Model& modelToUse, juce::ValueTree parentState, jam::UUID uuid)
    : jam::PaneComponent (modelToUse, parentState, jam::Format::toType (Id::history), uuid)
    , fileTree (modelToUse.state.getOrCreateChildWithName (jam::Format::toType (Id::fileTree), nullptr))
{
    initialise();
}

FilesPane::FilesPane (jam::Model& modelToUse, juce::ValueTree existingState)
    : jam::PaneComponent (modelToUse, existingState)
    , fileTree (modelToUse.state.getOrCreateChildWithName (jam::Format::toType (Id::fileTree), nullptr))
{
    initialise();
}

void FilesPane::initialise()
{
    setWantsKeyboardFocus (true);

    auto selectSourceRow = [this] (const juce::ValueTree& itemState)
    {
        const auto path { itemState.getProperty (Id::id).toString() };
        const auto isAll { static_cast<bool> (model.state.getProperty (Id::isAllFilesMode, false)) };
        auto source { isAll ? model.state.getChildWithName (jam::Format::toType (Id::allFiles))
                            : TITModel::getActiveCommit (model.state) };

        if (source.isValid() and path.isNotEmpty())
        {
            const auto row { source.getChildWithProperty (Id::id, path) };

            if (row.isValid())
                source.setProperty (Id::selectedIndex, source.indexOf (row), nullptr);
        }
    };

    fileTree.onItemSelected = selectSourceRow;
    fileTree.onItemActivated = [this, selectSourceRow] (const juce::ValueTree& itemState)
    {
        selectSourceRow (itemState);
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

    const auto& titStyle { static_cast<const TITStyle&> (getLookAndFeel()) };
    auto inner { getContentBounds() };
    const auto headerRows { getHeaderRows() };
    const auto commit { TITModel::getActiveCommit (model.state) };

    if (headerRows > 0 and commit.isValid() and inner.getHeight() > headerRows)
    {
        const auto sha { commit.getProperty (Id::shortHash).toString() };
        const auto subject { commit.getProperty (Id::subject).toString() };
        const auto author { commit.getProperty (Id::author).toString() };
        const auto relDate { commit.getProperty (Id::relativeDate).toString() };
        const auto meta { author.isNotEmpty() ? " (" + author + ", " + relDate + ")" : juce::String {} };

        titStyle.drawCommitHeader (g, inner.removeFromTop (1), sha, subject + meta);

        if (headerRows > 1)
            titStyle.drawBracketedShortcut (g, inner.removeFromTop (1), text::Reading::fullMessageHint,
                                            findColour (map::ColourId::paneComponentOutlineColourId),
                                            findColour (map::ColourId::footerViewTextColourId));
    }
}

void FilesPane::resized()
{
    jam::PaneComponent::resized();

    const auto& style { static_cast<const jam::StyleCustom&> (getLookAndFeel()) };

    fileTree.setIndentSize (style.getMetric (Id::treeIndent));

    auto inner { getContentBounds() };
    const auto headerRows { getHeaderRows() };

    if (headerRows > 0 and inner.getHeight() > headerRows)
        inner.removeFromTop (headerRows);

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
    if (const auto delta { ListNavigation::getRowDelta (key) }; delta != 0)
    {
        fileTree.moveSelectedRow (delta);
        return true;
    }

    if (not key.getModifiers().isAnyModifierKeyDown())
    {
        if (key.getTextCharacter() == Chars::lowerH or key.getKeyCode() == juce::KeyPress::leftKey)
            return fileTree.collapseOrSelectParent();

        if (key.getKeyCode() == juce::KeyPress::returnKey)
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

    auto onRebuild = [this] (const juce::Identifier&, juce::ValueTree&) { setTree(); };

    for (const auto& property : { Id::isAllFilesMode, Id::isLoaded, Id::filterText, Id::historyState, Id::source, Id::mode })
        events.add (property, onRebuild);

    events.add (Id::selectedIndex, [this] (const juce::Identifier&, juce::ValueTree& changedTree)
    {
        const auto activeSource { model.state.getProperty (Id::source).toString() };

        if (changedTree.hasType (activeSource))
            setTree();
    });

    events.add (Id::navigationSeq, [this] (const juce::Identifier&, juce::ValueTree&)
    {
        if (static_cast<int> (model.state.getProperty (Id::focusedPane, 0)) == map::Pane::files)
        {
            const auto cmd { static_cast<int> (model.state.getProperty (Id::navigationCommand, 0)) };

            if (navigation.contains (cmd))
                navigation.get (cmd);
        }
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
    const auto slash { juce::String::charToString (Chars::slash) };
    const auto dirType { jam::Format::toType (Id::directory) };
    const auto fileType { jam::Format::toType (Id::file) };

    setBottomLeftLabel (isAll ? text::Reading::changedFilesToggle : text::Reading::allFilesToggle);

    jam::HashMap<juce::String, juce::ValueTree> changedByPath;

    if (isAll and commit.isValid())
    {
        for (int index { 0 }; index < commit.getNumChildren(); ++index)
        {
            const auto child { commit.getChild (index) };
            changedByPath.addOrReplace (child.getProperty (Id::id).toString(), child);
        }
    }

    juce::ValueTree builtRoot { jam::Format::toType (Id::fileTree) };

    for (int index { 0 }; index < source.getNumChildren(); ++index)
    {
        auto file { source.getChild (index) };
        const auto fullPath { file.getProperty (Id::id).toString() };

        if (isAll and changedByPath.contains (fullPath))
            file = changedByPath.at (fullPath);

        if (queryStd.empty() or pattern.match (fullPath.toStdString(), fuzzySlab).isMatch())
        {
            const auto [statusIconId, statusColourId] { getStatusPresentation (file.getProperty (Id::status).toString()) };
            const auto oldPath { file.getProperty (Id::oldPath).toString() };
            const auto isBinary { static_cast<int> (file.getProperty (Id::isBinary, 0)) != 0 };
            const auto parts (juce::StringArray::fromTokens (fullPath, slash, {}));
            auto cursor { builtRoot };

            for (int partIndex { 0 }; partIndex < parts.size() - 1; ++partIndex)
            {
                const auto part { parts[partIndex] };
                auto dir { cursor.getChildWithProperty (Id::name, part) };

                if (not dir.isValid() or not dir.hasType (dirType))
                {
                    dir = juce::ValueTree { dirType };
                    dir.setProperty (Id::name, part, nullptr);
                    cursor.addChild (dir, -1, nullptr);
                }
                if (statusIconId == map::IconId::gitAdded or statusIconId == map::IconId::gitUntracked)
                    dir.setProperty (Id::added, static_cast<int> (dir.getProperty (Id::added, 0)) + 1, nullptr);
                else if (statusIconId == map::IconId::gitDeleted)
                    dir.setProperty (Id::deleted, static_cast<int> (dir.getProperty (Id::deleted, 0)) + 1, nullptr);
                else if (statusIconId != map::IconId::noneIconId)
                    dir.setProperty (Id::modifiedCount, static_cast<int> (dir.getProperty (Id::modifiedCount, 0)) + 1, nullptr);

                cursor = dir;
            }

            const auto leafName { fullPath.containsChar (Chars::slash) ? fullPath.fromLastOccurrenceOf (slash, false, false) : fullPath };
            juce::ValueTree fileRow { fileType };
            fileRow.setProperty (Id::id, fullPath, nullptr);
            fileRow.setProperty (Id::name, leafName, nullptr);
            fileRow.setProperty (Id::displayPrefix, oldPath.isNotEmpty() ? oldPath + text::Reading::renamedArrow : juce::String {}, nullptr);
            fileRow.setProperty (Id::statusIcon, statusIconId, nullptr);
            fileRow.setProperty (Id::colour, statusColourId, nullptr);
            fileRow.setProperty (Id::added, file.getProperty (Id::added).toString().getIntValue(), nullptr);
            fileRow.setProperty (Id::deleted, file.getProperty (Id::deleted).toString().getIntValue(), nullptr);
            fileRow.setProperty (Id::isBinary, isBinary, nullptr);
            fileRow.setProperty (Id::badge, isBinary ? juce::String { text::Reading::binaryFileBadge } : juce::String {}, nullptr);
            cursor.addChild (fileRow, -1, nullptr);
        }
    }

    compactSingleChildDirectories (builtRoot);

    auto target { model.state.getOrCreateChildWithName (jam::Format::toType (Id::fileTree), nullptr) };
    target.copyPropertiesAndChildrenFrom (builtRoot, nullptr);
    resized();
    repaint();
}

void FilesPane::compactSingleChildDirectories (juce::ValueTree& directoryTree)
{
    const auto slash { juce::String::charToString (Chars::slash) };
    const auto dirType { jam::Format::toType (Id::directory) };

    for (int index { 0 }; index < directoryTree.getNumChildren(); ++index)
    {
        auto child { directoryTree.getChild (index) };

        if (child.hasType (dirType))
        {
            while (child.getNumChildren() == 1 and child.getChild (0).hasType (dirType))
            {
                auto nested { child.getChild (0) };
                child.setProperty (Id::name, child.getProperty (Id::name).toString() + slash + nested.getProperty (Id::name).toString(), nullptr);
                child.removeChild (nested, nullptr);

                while (nested.getNumChildren() > 0)
                {
                    auto grandChild { nested.getChild (0) };
                    nested.removeChild (0, nullptr);
                    child.addChild (grandChild, -1, nullptr);
                }
            }

            compactSingleChildDirectories (child);
        }
    }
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
        { text::Git::statusAdded[0],           { map::IconId::gitAdded,      map::ColourId::textEditorAddedColourId    } },
        { text::Git::statusModified[0],        { map::IconId::gitModified,   map::ColourId::textEditorModifiedColourId } },
        { text::Git::statusDeleted[0],         { map::IconId::gitDeleted,    map::ColourId::textEditorRemovedColourId  } },
        { text::Git::statusRenamed[0],         { map::IconId::gitRenamed,    map::ColourId::ansiColour6ColourId        } },
        { static_cast<char> (Chars::question), { map::IconId::gitUntracked,  map::ColourId::textEditorAddedColourId    } },
        { static_cast<char> (Chars::upperU),   { map::IconId::gitConflicted, map::ColourId::textEditorRemovedColourId  } },
    };

    const auto key { status.isNotEmpty() ? static_cast<char> (status[0]) : '\0' };

    return presentations.contains (key) ? presentations.at (key)
                                        : std::pair<int, int> { map::IconId::noneIconId, 0 };
}
