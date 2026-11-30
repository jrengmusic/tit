#include "FilesPane.h"

class FilesPane::FileTreeItem : public juce::TreeViewItem
{
public:
    FileTreeItem (FilesPane& ownerToUse, juce::String labelToUse, juce::ValueTree fileTreeToUse,
                  bool isFolderToUse, juce::String statTextToUse)
        : owner (ownerToUse)
        , label (std::move (labelToUse))
        , fileTree (std::move (fileTreeToUse))
        , folder (isFolderToUse)
        , statText (std::move (statTextToUse))
    {
    }

    bool mightContainSubItems() override { return folder; }
    int getItemHeight() const override { return rowHeight; }
    bool isFolder() const noexcept { return folder; }
    juce::ValueTree getFileTree() const { return fileTree; }

    void paintItem (juce::Graphics& g, int width, int height) override
    {
        if (isSelected())
        {
            g.setColour (owner.findColour (map::ColourId::popupMenuHighlightedBackgroundColourId));
            g.fillRect (0, 0, width, height);
        }

        auto area { juce::Rectangle<int> { 0, 0, width, height } };

        if (statText.isNotEmpty() and area.getWidth() > statText.length() + 4)
        {
            const auto rightArea { area.removeFromRight (statText.length() + 1) };

            g.setColour (owner.findColour (isSelected() ? map::ColourId::popupMenuHighlightedTextColourId
                                                        : map::ColourId::paneComponentOutlineColourId));
            g.drawText (statText, rightArea, juce::Justification::centredRight, false);
        }

        if (not folder)
        {
            const auto status { fileTree.getProperty (Id::status).toString() };
            const auto colourId { getStatusColourId (status) };

            if (status.isNotEmpty())
            {
                const auto badgeArea { area.removeFromLeft (juce::jmin (4, area.getWidth())) };

                g.setColour (owner.findColour (isSelected() ? map::ColourId::popupMenuHighlightedTextColourId : colourId));
                g.drawText ("[" + status + "]", badgeArea, juce::Justification::centredLeft, false);
            }

            g.setColour (owner.findColour (isSelected() ? map::ColourId::popupMenuHighlightedTextColourId : colourId));
            g.drawText (label, area, juce::Justification::centredLeft, true);
        }
        else
        {
            g.setColour (owner.findColour (isSelected() ? map::ColourId::popupMenuHighlightedTextColourId
                                                        : map::ColourId::paneComponentFocusedOutlineColourId));
            g.drawText (label, area, juce::Justification::centredLeft, true);
        }
    }

    void itemSelectionChanged (bool isNowSelected) override
    {
        if (isNowSelected and not folder)
        {
            auto parent { fileTree.getParent() };

            if (parent.isValid())
                parent.setProperty (Id::selectedIndex, parent.indexOf (fileTree), nullptr);
        }
    }

    void itemDoubleClicked (const juce::MouseEvent&) override
    {
        if (folder)
        {
            setOpen (not isOpen());
        }
        else
        {
            auto parent { fileTree.getParent() };

            if (parent.isValid())
                parent.setProperty (Id::selectedIndex, parent.indexOf (fileTree), nullptr);

            owner.state.setProperty (Id::historyState, static_cast<int> (map::HistoryState::inspect), nullptr);
            owner.state.setProperty (Id::focusedPane, static_cast<int> (map::Pane::text), nullptr);
        }
    }

private:
    static int getStatusColourId (const juce::String& status) noexcept
    {
        static const jam::HashMap<char, int> statusColours {
            { text::Git::statusAdded[0], map::ColourId::ansiColour2ColourId },
            { text::Git::statusModified[0], map::ColourId::markdownTableHeaderColourId },
            { text::Git::statusDeleted[0], map::ColourId::ansiColour1ColourId },
            { text::Git::statusRenamed[0], map::ColourId::ansiColour6ColourId },
        };

        const auto key { status.isNotEmpty() ? static_cast<char> (status[0]) : '\0' };

        return statusColours.contains (key) ? statusColours.at (key) : static_cast<int> (map::ColourId::popupMenuTextColourId);
    }

    FilesPane& owner;
    juce::String label;
    juce::ValueTree fileTree;
    bool folder { false };
    juce::String statText;
};

FilesPane::FilesPane (juce::ValueTree stateToUse)
    : jam::Model::Component<FilesPane> (stateToUse)
{
    setWantsKeyboardFocus (true);
    tree.setRootItemVisible (false);
    tree.setDefaultOpenness (true);
    tree.setWantsKeyboardFocus (false);
    tree.setColour (juce::TreeView::backgroundColourId, juce::Colours::transparentBlack);
    addAndMakeVisible (tree);
    registerEvents();
    state.addListener (this);
    setTree();
}

FilesPane::~FilesPane()
{
    state.removeListener (this);
    tree.setRootItem (nullptr);
}

void FilesPane::paint (juce::Graphics& g)
{
    auto inner { getLocalBounds() };
    const auto headerRows { getHeaderRows() };
    const auto commit { TITModel::getActiveCommit (state) };

    if (headerRows > 0 and commit.isValid() and inner.getHeight() > headerRows + 1)
    {
        const auto sha { commit.getProperty (Id::shortHash).toString() };
        const auto subject { commit.getProperty (Id::subject).toString() };
        const auto author { commit.getProperty (Id::author).toString() };
        const auto relDate { commit.getProperty (Id::relativeDate).toString() };
        const auto meta { author.isNotEmpty() ? " (" + author + ", " + relDate + ")" : juce::String {} };

        g.setColour (findColour (map::ColourId::popupMenuTextColourId));
        g.drawText (sha + " " + subject + meta, inner.removeFromTop (1), juce::Justification::centredLeft, true);

        if (headerRows > 1)
        {
            g.setColour (findColour (map::ColourId::paneComponentFocusedOutlineColourId));
            g.drawText (text::Reading::fullMessageHint, inner.removeFromTop (1), juce::Justification::centredLeft, true);
        }
    }

    if (inner.getHeight() >= 1)
    {
        const auto footerArea { inner.removeFromBottom (1) };
        const auto isAll { static_cast<bool> (state.getProperty (Id::isAllFilesMode, false)) };

        g.setColour (findColour (map::ColourId::paneComponentOutlineColourId));
        g.drawText (isAll ? text::Reading::changedFilesToggle : text::Reading::allFilesToggle,
                    footerArea, juce::Justification::centredLeft, true);
    }
}

void FilesPane::resized()
{
    const auto& style { static_cast<const jam::StyleCustom&> (getLookAndFeel()) };

    tree.setIndentSize (style.getMetric (Id::treeIndent));

    auto inner { getLocalBounds() };
    const auto headerRows { getHeaderRows() };

    if (headerRows > 0 and inner.getHeight() > headerRows + 1)
        inner.removeFromTop (headerRows);

    if (inner.getHeight() > 1)
        inner.removeFromBottom (1);

    tree.setBounds (inner);
}

bool FilesPane::keyPressed (const juce::KeyPress& key)
{
    if (not key.getModifiers().isAnyModifierKeyDown())
    {
        const auto ch { key.getTextCharacter() };
        const auto code { key.getKeyCode() };

        if (ch == 'j' or code == juce::KeyPress::downKey)  { tree.moveSelectedRow (1); return true; }
        if (ch == 'k' or code == juce::KeyPress::upKey)    { tree.moveSelectedRow (-1); return true; }

        if (ch == 'h' or code == juce::KeyPress::leftKey)
        {
            if (auto* item { dynamic_cast<FileTreeItem*> (tree.getSelectedItem (0)) }; item != nullptr)
            {
                if (item->isFolder() and item->isOpen())
                {
                    item->setOpen (false);
                    return true;
                }

                if (auto* parent { item->getParentItem() }; parent != nullptr and parent != rootItem.get())
                {
                    parent->setSelected (true, true);
                    return true;
                }
            }

            if (static_cast<int> (state.getProperty (Id::historyState, static_cast<int> (map::HistoryState::browse))) == map::HistoryState::browse)
            {
                state.setProperty (Id::focusedPane, static_cast<int> (map::Pane::records), nullptr);
                return true;
            }
        }

        if (ch == 'l' or code == juce::KeyPress::rightKey or code == juce::KeyPress::returnKey)
        {
            if (auto* item { dynamic_cast<FileTreeItem*> (tree.getSelectedItem (0)) }; item != nullptr)
            {
                if (item->isFolder())
                {
                    item->setOpen (not item->isOpen());
                }
                else
                {
                    state.setProperty (Id::historyState, static_cast<int> (map::HistoryState::inspect), nullptr);
                    state.setProperty (Id::focusedPane, static_cast<int> (map::Pane::text), nullptr);
                }

                return true;
            }
        }
    }

    return false;
}

void FilesPane::registerEvents()
{
    navigation.add (map::CommandId::historyTop, [this] (int)
    {
        if (auto* item { tree.getItemOnRow (0) }; item != nullptr)
            item->setSelected (true, true);
    });

    navigation.add (map::CommandId::historyBottom, [this] (int)
    {
        if (const auto count { tree.getNumRowsInTree() }; count > 0)
            if (auto* item { tree.getItemOnRow (count - 1) }; item != nullptr)
                item->setSelected (true, true);
    });

    navigation.add (map::CommandId::historyHalfPageDown, [this] (int) { tree.moveSelectedRow (juce::jmax (1, tree.getHeight() / 2)); });
    navigation.add (map::CommandId::historyHalfPageUp, [this] (int) { tree.moveSelectedRow (-juce::jmax (1, tree.getHeight() / 2)); });

    events.add (Id::historyState, [this] (const juce::Identifier&, juce::ValueTree&) { resized(); repaint(); });
    events.add (Id::isAllFilesMode, [this] (const juce::Identifier&, juce::ValueTree&) { setTree(); });
    events.add (Id::source, [this] (const juce::Identifier&, juce::ValueTree&) { setTree(); });

    events.add (Id::filterText, [this] (const juce::Identifier&, juce::ValueTree&)
    {
        if (static_cast<int> (state.getProperty (Id::focusedPane)) == map::Pane::files)
            setTree();
    });

    events.add (Id::navigationSeq, [this] (const juce::Identifier&, juce::ValueTree&)
    {
        if (static_cast<int> (state.getProperty (Id::focusedPane)) == map::Pane::files)
        {
            const auto cmd { static_cast<int> (state.getProperty (Id::navigationCommand, 0)) };

            if (navigation.contains (cmd))
                navigation.get (cmd);
        }
    });

    events.add (Id::selectedIndex, [this] (const juce::Identifier&, juce::ValueTree& changedTree)
    {
        if (changedTree.hasType (jam::Format::toType (Id::allFiles))
            or changedTree.getType() == juce::Identifier { state.getProperty (Id::source).toString() })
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
    tree.setRootItem (nullptr);
    rootItem = std::make_unique<FileTreeItem> (*this, juce::String {}, juce::ValueTree {}, true, juce::String {});

    const auto commit { TITModel::getActiveCommit (state) };
    const auto isAll { static_cast<bool> (state.getProperty (Id::isAllFilesMode, false)) };
    const auto source { isAll ? state.getChildWithName (jam::Format::toType (Id::allFiles)) : commit };
    const auto queryStd { state.getProperty (Id::filterText).toString().trim().toStdString() };
    const auto pattern { queryStd.empty() ? jam::Fuzzy::Pattern {}
                                          : jam::Fuzzy::Pattern::parse (queryStd, jam::Fuzzy::CaseMode::smart, true, jam::Fuzzy::Scheme::path) };

    std::unordered_map<std::string, juce::ValueTree> changedByPath;

    if (isAll and commit.isValid())
    {
        for (int i { 0 }; i < commit.getNumChildren(); ++i)
        {
            const auto child { commit.getChild (i) };

            changedByPath[child.getProperty (Id::id).toString().toStdString()] = child;
        }
    }

    FolderEntry rootFolder;

    for (int i { 0 }; i < source.getNumChildren(); ++i)
    {
        auto file { source.getChild (i) };
        const auto fullPath { file.getProperty (Id::id).toString() };

        if (isAll)
        {
            if (const auto changedEntry { changedByPath.find (fullPath.toStdString()) }; changedEntry != changedByPath.end())
            {
                const auto& [matchedPath, matchedFile] { *changedEntry };
                file = matchedFile;
            }
        }

        if (queryStd.empty() or pattern.match (fullPath.toStdString(), fuzzySlab).isMatch())
        {
            const auto parts { juce::StringArray::fromTokens (fullPath, "/", {}) };
            auto* cursor { &rootFolder };
            const auto status { file.getProperty (Id::status).toString() };

            for (int p { 0 }; p < parts.size() - 1; ++p)
            {
                auto& sub { cursor->folders[parts[p]] };

                if (sub == nullptr)
                {
                    sub = std::make_unique<FolderEntry>();
                    sub->name = parts[p];
                }

                if (status.compare (text::Git::statusAdded) == 0)         ++sub->addedCount;
                else if (status.compare (text::Git::statusDeleted) == 0)  ++sub->deletedCount;
                else if (status.isNotEmpty())                 ++sub->modifiedCount;

                cursor = sub.get();
            }

            cursor->files.push_back (file);
        }
    }

    compactSingleChildFolders (rootFolder);
    populateFolder (rootFolder, *rootItem);
    tree.setRootItem (rootItem.get());

    if (auto* first { tree.getItemOnRow (0) }; first != nullptr)
        first->setSelected (true, true);

    resized();
    repaint();
}

void FilesPane::compactSingleChildFolders (FolderEntry& folder)
{
    for (auto& [key, child] : folder.folders)
    {
        while (child->files.empty() and child->folders.size() == 1)
        {
            auto& [childKey, childNode] { *child->folders.begin() };
            auto next { std::move (childNode) };

            next->name = child->name + "/" + next->name;
            child = std::move (next);
        }

        compactSingleChildFolders (*child);
    }
}

void FilesPane::populateFolder (FolderEntry& folder, juce::TreeViewItem& parentItem)
{
    for (auto& [key, child] : folder.folders)
    {
        juce::StringArray stats;

        if (child->addedCount > 0)    stats.add ("+" + juce::String { child->addedCount });
        if (child->modifiedCount > 0) stats.add ("~" + juce::String { child->modifiedCount });
        if (child->deletedCount > 0)  stats.add ("-" + juce::String { child->deletedCount });

        auto* folderItem { new FileTreeItem (*this, child->name + "/", juce::ValueTree {}, true, stats.joinIntoString (" ")) };

        populateFolder (*child, *folderItem);
        parentItem.addSubItem (folderItem);
    }

    for (const auto& file : folder.files)
    {
        const auto fullPath { file.getProperty (Id::id).toString() };
        const auto leafName { fullPath.containsChar ('/') ? fullPath.fromLastOccurrenceOf ("/", false, false) : fullPath };
        const auto oldPath { file.getProperty (Id::oldPath).toString() };
        const auto displayName { oldPath.isNotEmpty() ? oldPath + text::Reading::renamedArrow + leafName : leafName };

        parentItem.addSubItem (new FileTreeItem (*this, displayName, file, false, file.getProperty (Id::attribute).toString()));
    }
}
int FilesPane::getHeaderRows() const noexcept
{
    if (static_cast<int> (state.getProperty (Id::historyState, static_cast<int> (map::HistoryState::browse))) != map::HistoryState::browse)
        return 0;

    const auto commit { TITModel::getActiveCommit (state) };

    if (not commit.isValid())
        return 0;

    return static_cast<int> (commit.getProperty (Id::hasBody, 0)) != 0 ? 2 : 1;
}
