#include "FilesPane.h"
#include "TITModel.h"
#include "ListNavigation.h"
#include "TITStyle.h"

FilesPane::FilesPane (jam::Properties parentState, jam::UUID uuid)
    : jam::PaneComponent (parentState, jam::Identifier::toType (Id::history), uuid)
    , fileTree (parentState.getRoot().getOrCreateChildWithName (jam::Identifier::toType (Id::fileTree)))
{
    initialise();
}

FilesPane::FilesPane (jam::Properties existingState)
    : jam::PaneComponent (existingState)
    , fileTree (existingState.getRoot().getOrCreateChildWithName (jam::Identifier::toType (Id::fileTree)))
{
    initialise();
}

void FilesPane::initialise()
{
    setWantsKeyboardFocus (true);

    auto selectSourceRow = [this] (const jam::Properties& itemState)
    {
        const auto root { getProperties().getRoot() };
        const auto path { jam::PropertyConvert::toString (itemState.getProperty (Id::id)) };
        const auto isAll { jam::PropertyConvert::toBool (root.getProperty (Id::isAllFilesMode, false)) };
        auto source { isAll ? root.getChildWithName (jam::Identifier::toType (Id::allFiles))
                            : TITModel::getActiveCommit (root) };

        if (source.isValid() and path.isNotEmpty())
        {
            const auto row { source.getChildWithProperty (Id::id, path) };

            if (row.isValid())
                source.setProperty (Id::selectedIndex, source.indexOf (row));
        }
    };

    fileTree.onItemSelected = selectSourceRow;
    fileTree.onItemActivated = [this, selectSourceRow] (const jam::Properties& itemState)
    {
        selectSourceRow (itemState);
        auto root { getProperties().getRoot() };
        root.setProperty (Id::historyState, static_cast<int> (map::HistoryState::inspect));
        root.setProperty (Id::focusedPane, static_cast<int> (map::Pane::text));
    };

    addAndMakeVisible (fileTree);
    registerEvents();
    getProperties().getRoot().addListener (this);
    setTree();
}

FilesPane::~FilesPane()
{
    getProperties().getRoot().removeListener (this);
}

void FilesPane::paint (jam::Graphics& g)
{
    jam::PaneComponent::paint (g);

    const auto& style { getStyle() };
    auto inner { getContentBounds() };
    const auto headerRows { getHeaderRows() };
    const auto commit { TITModel::getActiveCommit (getProperties().getRoot()) };

    if (headerRows > 0 and commit.isValid() and inner.getHeight() > headerRows)
    {
        const auto sha { jam::PropertyConvert::toString (commit.getProperty (Id::shortHash)) };
        const auto subject { jam::PropertyConvert::toString (commit.getProperty (Id::subject)) };
        const auto author { jam::PropertyConvert::toString (commit.getProperty (Id::author)) };
        const auto relDate { jam::PropertyConvert::toString (commit.getProperty (Id::relativeDate)) };
        const jam::String meta { author.isNotEmpty() ? jam::String { " (" } + author + ", " + relDate + ")" : jam::String {} };

        TITStyle::drawCommitHeader (style, g, inner.removeFromTop (1), sha, subject + meta);

        if (headerRows > 1)
            TITStyle::drawBracketedShortcut (style, g, inner.removeFromTop (1), text::Reading::fullMessageHint,
                                            findColour (map::ColourId::paneComponentOutlineColourId),
                                            findColour (map::ColourId::footerViewTextColourId));
    }
}

void FilesPane::resized()
{
    jam::PaneComponent::resized();

    const auto& style { getStyle() };

    fileTree.setIndentSize (style.getMetric<int> (Id::treeIndent));

    auto inner { getContentBounds() };
    const auto headerRows { getHeaderRows() };

    if (headerRows > 0 and inner.getHeight() > headerRows)
        inner.removeFromTop (headerRows);

    fileTree.setBounds (inner);
}

void FilesPane::focusGained (jam::Component::FocusChangeType cause)
{
    jam::PaneComponent::focusGained (cause);

    auto root { getProperties().getRoot() };

    if (jam::PropertyConvert::toInt (root.getProperty (Id::focusedPane)) != map::Pane::files)
        root.setProperty (Id::focusedPane, static_cast<int> (map::Pane::files));

    fileTree.repaint();
}

void FilesPane::focusLost (jam::Component::FocusChangeType cause)
{
    jam::PaneComponent::focusLost (cause);
    fileTree.repaint();
}

bool FilesPane::keyPressed (const jam::KeyPress& key)
{
    if (const auto delta { ListNavigation::getRowDelta (key) }; delta != 0)
    {
        fileTree.moveSelectedRow (delta);
        return true;
    }

    if (not key.getModifiers().isAnyModifierKeyDown())
    {
        if (key.getTextCharacter() == Chars::lowerH or key.getKeyCode() == jam::KeyPress::leftKey)
            return fileTree.collapseOrSelectParent();

        if (key.getKeyCode() == jam::KeyPress::returnKey)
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

    auto onRebuild = [this] (const jam::Identifier&, jam::Properties&) { setTree(); };

    for (const auto& property : { Id::isAllFilesMode, Id::isLoaded, Id::filterText, Id::historyState, Id::source, Id::mode })
        events.add (property, onRebuild);

    events.add (Id::selectedIndex, [this] (const jam::Identifier&, jam::Properties& changedTree)
    {
        const auto activeSource { jam::Identifier { jam::PropertyConvert::toString (getProperties().getRoot().getProperty (Id::source)) } };

        if (changedTree.hasType (activeSource))
            setTree();
    });

    events.add (Id::navigationSeq, [this] (const jam::Identifier&, jam::Properties&)
    {
        const auto root { getProperties().getRoot() };

        if (jam::PropertyConvert::toInt (root.getProperty (Id::focusedPane, 0)) == map::Pane::files)
        {
            const auto cmd { jam::PropertyConvert::toInt (root.getProperty (Id::navigationCommand, 0)) };

            if (navigation.contains (cmd))
                navigation.get (cmd);
        }
    });
}

void FilesPane::propertyChanged (jam::Properties& changedTree, const jam::Identifier& property)
{
    if (events.contains (property))
        events.get (property, changedTree);
}

void FilesPane::setTree()
{
    auto root { getProperties().getRoot() };
    const auto commit { TITModel::getActiveCommit (root) };
    const auto isAll { jam::PropertyConvert::toBool (root.getProperty (Id::isAllFilesMode, false)) };
    const auto source { isAll ? root.getChildWithName (jam::Identifier::toType (Id::allFiles)) : commit };
    const auto query { jam::PropertyConvert::toString (root.getProperty (Id::filterText)).trim() };
    const auto pattern { query.isEmpty() ? jam::Fuzzy::Pattern {}
                                         : jam::Fuzzy::Pattern::parse (query, jam::Fuzzy::CaseMode::smart, true, jam::Fuzzy::Scheme::path) };
    const auto slash { jam::String::charToString (Chars::slash) };
    const auto dirType { jam::Identifier::toType (Id::directory) };
    const auto fileType { jam::Identifier::toType (Id::file) };

    setBottomLeftLabel (isAll ? text::Reading::changedFilesToggle : text::Reading::allFilesToggle);

    jam::HashMap<jam::String, jam::Properties> changedByPath;

    if (isAll and commit.isValid())
    {
        for (int index { 0 }; index < commit.getNumChildren(); ++index)
        {
            const auto child { commit.getChild (index) };
            changedByPath.set (jam::PropertyConvert::toString (child.getProperty (Id::id)), child);
        }
    }

    jam::Properties builtRoot { jam::Identifier::toType (Id::fileTree) };

    for (int index { 0 }; index < source.getNumChildren(); ++index)
    {
        auto file { source.getChild (index) };
        const auto fullPath { jam::PropertyConvert::toString (file.getProperty (Id::id)) };

        if (isAll and changedByPath.contains (fullPath))
            file = changedByPath.at (fullPath);

        if (query.isEmpty() or pattern.match (fullPath, fuzzySlab).isMatch())
        {
            const auto [statusIconId, statusColourId] { getStatusPresentation (jam::PropertyConvert::toString (file.getProperty (Id::status))) };
            const auto oldPath { jam::PropertyConvert::toString (file.getProperty (Id::oldPath)) };
            const auto isBinary { jam::PropertyConvert::toInt (file.getProperty (Id::isBinary, 0)) != 0 };
            const auto parts (jam::Strings::fromTokens (fullPath, slash, {}));
            auto cursor { builtRoot };

            for (int partIndex { 0 }; partIndex < parts.size() - 1; ++partIndex)
            {
                const auto part { parts.at (partIndex) };
                auto dir { cursor.getChildWithProperty (Id::name, part) };

                if (not dir.isValid() or not dir.hasType (dirType))
                {
                    dir = jam::Properties { dirType };
                    dir.setProperty (Id::name, part);
                    cursor.appendChild (dir);
                }
                if (statusIconId == map::IconId::gitAdded or statusIconId == map::IconId::gitUntracked)
                    dir.setProperty (Id::added, jam::PropertyConvert::toInt (dir.getProperty (Id::added, 0)) + 1);
                else if (statusIconId == map::IconId::gitDeleted)
                    dir.setProperty (Id::deleted, jam::PropertyConvert::toInt (dir.getProperty (Id::deleted, 0)) + 1);
                else if (statusIconId != map::IconId::noneIconId)
                    dir.setProperty (Id::modifiedCount, jam::PropertyConvert::toInt (dir.getProperty (Id::modifiedCount, 0)) + 1);

                cursor = dir;
            }

            const auto leafName { fullPath.contains (slash) ? fullPath.fromLast (slash, false) : fullPath };
            jam::Properties fileRow { fileType };
            fileRow.setProperty (Id::id, fullPath);
            fileRow.setProperty (Id::name, leafName);
            fileRow.setProperty (Id::displayPrefix, oldPath.isNotEmpty() ? oldPath + text::Reading::renamedArrow : jam::String {});
            fileRow.setProperty (Id::statusIcon, statusIconId);
            fileRow.setProperty (Id::colour, statusColourId);
            fileRow.setProperty (Id::added, jam::PropertyConvert::toString (file.getProperty (Id::added)).getIntValue());
            fileRow.setProperty (Id::deleted, jam::PropertyConvert::toString (file.getProperty (Id::deleted)).getIntValue());
            fileRow.setProperty (Id::isBinary, isBinary);
            fileRow.setProperty (Id::badge, isBinary ? jam::String { text::Reading::binaryFileBadge } : jam::String {});
            cursor.appendChild (fileRow);
        }
    }

    compactSingleChildDirectories (builtRoot);

    auto target { root.getOrCreateChildWithName (jam::Identifier::toType (Id::fileTree)) };
    target.copyPropertiesAndChildrenFrom (builtRoot);
    resized();
    repaint();
}

void FilesPane::compactSingleChildDirectories (jam::Properties& directoryTree)
{
    const auto slash { jam::String::charToString (Chars::slash) };
    const auto dirType { jam::Identifier::toType (Id::directory) };

    for (int index { 0 }; index < directoryTree.getNumChildren(); ++index)
    {
        auto child { directoryTree.getChild (index) };

        if (child.hasType (dirType))
        {
            while (child.getNumChildren() == 1 and child.getChild (0).hasType (dirType))
            {
                auto nested { child.getChild (0) };
                child.setProperty (Id::name, jam::PropertyConvert::toString (child.getProperty (Id::name)) + slash + jam::PropertyConvert::toString (nested.getProperty (Id::name)));
                child.removeChild (nested);

                while (nested.getNumChildren() > 0)
                {
                    auto grandChild { nested.getChild (0) };
                    nested.removeChild (0);
                    child.appendChild (grandChild);
                }
            }

            compactSingleChildDirectories (child);
        }
    }
}

int FilesPane::getHeaderRows() const noexcept
{
    const auto root { getProperties().getRoot() };

    if (jam::PropertyConvert::toInt (root.getProperty (Id::historyState, static_cast<int> (map::HistoryState::browse))) != map::HistoryState::browse)
        return 0;

    const auto commit { TITModel::getActiveCommit (root) };

    if (not commit.isValid())
        return 0;

    return jam::PropertyConvert::toInt (commit.getProperty (Id::hasBody, 0)) != 0 ? 2 : 1;
}

std::pair<int, int> FilesPane::getStatusPresentation (std::string_view status) noexcept
{
    static const jam::HashMap<char, std::pair<int, int>> presentations {
        { text::Git::statusAdded[0],           { map::IconId::gitAdded,      map::ColourId::textEditorAddedColourId    } },
        { text::Git::statusModified[0],        { map::IconId::gitModified,   map::ColourId::textEditorModifiedColourId } },
        { text::Git::statusDeleted[0],         { map::IconId::gitDeleted,    map::ColourId::textEditorRemovedColourId  } },
        { text::Git::statusRenamed[0],         { map::IconId::gitRenamed,    map::ColourId::ansiColour6ColourId        } },
        { static_cast<char> (Chars::question), { map::IconId::gitUntracked,  map::ColourId::textEditorAddedColourId    } },
        { static_cast<char> (Chars::upperU),   { map::IconId::gitConflicted, map::ColourId::textEditorRemovedColourId  } },
    };

    const auto key { not status.empty() ? status.at (0) : '\0' };

    return presentations.contains (key) ? presentations.at (key)
                                        : std::pair<int, int> { map::IconId::noneIconId, 0 };
}
