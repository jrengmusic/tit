#include "TITModel.h"

TITModel* TITModel::getInstance() noexcept
{
    return jam::SharedInstance<TITModel>::getInstance();
}

TITModel::TITModel()
    : jam::Model (jam::Format::toType (Id::tit))
{
    jam::ModelLayout::addParameters (*this, *jam::MarkdownDocument::getOrCreate (juce::Identifier { files::parameters }));
    state.setProperty (Id::mode, static_cast<int> (map::EditorMode::startup), nullptr);
    state.setProperty (Id::isQuitConfirmActive, false, nullptr);
    state.setProperty (Id::isClearConfirmActive, false, nullptr);
    state.setProperty (Id::commandLines, juce::String {}, nullptr);
    state.setProperty (Id::source, jam::Format::toType (Id::history).toString(), nullptr);
    state.setProperty (Id::focusedPane, static_cast<int> (map::Pane::records), nullptr);
    state.setProperty (Id::historyState, static_cast<int> (map::HistoryState::browse), nullptr);
    state.setProperty (Id::isZoomed, false, nullptr);
    state.setProperty (Id::isCompareMode, false, nullptr);
    state.setProperty (Id::compareTarget, juce::String {}, nullptr);
    state.setProperty (Id::isAllFilesMode, false, nullptr);
    state.setProperty (Id::isFullFileMode, false, nullptr);
    state.setProperty (Id::isSplitDiff, false, nullptr);
    state.setProperty (Id::isIgnoreWhitespace, false, nullptr);
    state.setProperty (Id::fileHistoryPath, juce::String {}, nullptr);
    state.setProperty (Id::activeModal, static_cast<int> (map::HistoryModal::none), nullptr);
    state.setProperty (Id::filterText, juce::String {}, nullptr);
    state.setProperty (Id::isFilterLocked, false, nullptr);
    state.setProperty (Id::toastMessage, juce::String {}, nullptr);
    state.setProperty (Id::lastActivity, juce::int64 { 0 }, nullptr);
    state.setProperty (Id::setupStep, static_cast<int> (map::SetupStep::welcome), nullptr);
    state.setProperty (Id::clonePath, juce::String {}, nullptr);
    auto gitRow { getOrCreateChildWithName (jam::Format::toType (Id::git)) };

    createAndAddParameter<jam::Parameter<int>> (gitRow, Id::gitEnvironment, static_cast<int> (map::GitEnvironment::ready));
    createAndAddParameter<jam::Parameter<int>> (gitRow, Id::operation, static_cast<int> (map::Operation::notRepo));

    for (const auto& [id, value] : getDefaultGitValues())
        createAndAddParameter<jam::Parameter<int>> (gitRow, id, value);

    for (const auto& id : getGitTexts())
        createAndAddParameter<jam::ParameterText> (gitRow, id, juce::String {});

    for (const auto& type : { Id::console, Id::patch, Id::base, Id::ours, Id::theirs })
    {
        auto chainRow { getOrCreateChildWithName (jam::Format::toType (type)) };

        createAndAddParameter<jam::Parameter<int>> (chainRow, Id::shellExited, 1);
        createAndAddParameter<jam::Parameter<int>> (chainRow, Id::numShellExits, 0);
        createAndAddParameter<jam::Parameter<int64_t>> (chainRow, Id::winsize, int64_t { 0 });
    }

    auto historyRow { getOrCreateChildWithName (jam::Format::toType (Id::history)) };

    historyRow.setProperty (Id::selectedIndex, 0, nullptr);
    createAndAddParameter<jam::Parameter<int>> (historyRow, Id::numCommits, 0);
    state.appendChild (juce::ValueTree { jam::Format::toType (Id::reading), { { Id::selectedIndex, 0 }, { Id::commandLines, {} }, { Id::argumentPrefix, {} }, { Id::argumentSuffix, {} }, { Id::path, {} } } }, nullptr);
    state.appendChild (juce::ValueTree { jam::Format::toType (Id::conflict), { { Id::selectedIndex, 0 } } }, nullptr);
    state.appendChild (juce::ValueTree { jam::Format::toType (Id::branches), { { Id::selectedIndex, 0 } } }, nullptr);
    state.appendChild (juce::ValueTree { jam::Format::toType (Id::rebase), { { Id::selectedIndex, 0 } } }, nullptr);
    state.appendChild (juce::ValueTree { jam::Format::toType (Id::allFiles), { { Id::selectedIndex, 0 } } }, nullptr);
    state.appendChild (juce::ValueTree { jam::Format::toType (Id::metadataStub), { { Id::isActive, false }, { Id::badge, {} }, { Id::path, {} }, { Id::fileType, {} }, { Id::sizeInfo, {} } } }, nullptr);
    state.appendChild (getDefaultPreferences(), nullptr);
}

const std::array<std::pair<juce::Identifier, int>, 15>& TITModel::getDefaultGitValues()
{
    static const std::array<std::pair<juce::Identifier, int>, 15> values { {
        { Id::workingTree, static_cast<int> (map::WorkingTree::clean) },
        { Id::timeline, static_cast<int> (map::Timeline::none) },
        { Id::remote, static_cast<int> (map::Remote::noRemote) },
        { Id::modifiedCount, 0 },
        { Id::commitsAhead, 0 },
        { Id::commitsBehind, 0 },
        { Id::hasUpstream, 0 },
        { Id::isDetached, 0 },
        { Id::isTitTimeTravel, 0 },
        { Id::isUsingLfs, 0 },
        { Id::isLfsReady, 0 },
        { Id::isMerging, 0 },
        { Id::isRebasing, 0 },
        { Id::hasOriginalStash, 0 },
        { Id::isLfsBinaryAvailable, 0 },
    } };

    return values;
}

const std::array<juce::Identifier, 11>& TITModel::getGitTexts()
{
    static const std::array<juce::Identifier, 11> texts { {
        Id::currentBranch,
        Id::currentHash,
        Id::remoteUrl,
        Id::titStash,
        Id::originalBranch,
        Id::originalHead,
        Id::pinOriginalHead,
        Id::headHash,
        Id::mergeName,
        Id::commitDate,
        Id::remoteHead,
    } };

    return texts;
}

juce::ValueTree TITModel::getDefaultPreferences()
{
    return getConfigTable (*jam::ConfigDocument::getOrCreate (juce::Identifier { files::titSettings }), Id::preferences);
}

juce::File TITModel::getConfigFile (const juce::String& fileName)
{
    return juce::File::getSpecialLocation (juce::File::userHomeDirectory).getChildFile (files::configDirectory).getChildFile (fileName);
}

juce::var TITModel::getPreference (const juce::Identifier& key) const
{
    return state.getChildWithName (jam::Format::toType (Id::preferences)).getProperty (jam::Format::toType (key));
}

std::pair<juce::ValueTree, juce::String> TITModel::getOrCreateConfigTree (const juce::File& file,
                                                                          const jam::ConfigDocument& defaultDocument,
                                                                          const std::function<juce::String()>& getDefaultText,
                                                                          const std::function<juce::ValueTree (const jam::ConfigDocument&)>& getTree,
                                                                          juce::ValueTree defaultTree)
{
    const auto fileDocument { jam::ConfigDocument::getOrCreateFileDocument (file, defaultDocument, getDefaultText) };
    jam::Document::Validator::Rules rules {};

    jam::ConfigValidator::addRules (rules, defaultDocument);
    jam::ConfigValidator::addTableRules (rules, defaultDocument);

    const auto result { fileDocument != nullptr ? jam::Document::Validator::isValid (rules, *fileDocument)
                                                : jam::ConfigDocument::isValid (file.loadFileAsString(), file.getFullPathName()) };

    if (result.wasOk()) return { getTree (*fileDocument), {} };
    return { defaultTree, result.getErrorMessage() };
}

juce::ValueTree TITModel::getConfigTable (const jam::ConfigDocument& document, const juce::Identifier& tableId)
{
    auto tables { document.getValueTree (jam::Format::toType (Id::config)) };
    auto table { tables.getChildWithName (jam::Format::toType (tableId)) };

    tables.removeChild (table, nullptr);
    return table;
}

juce::ValueTree TITModel::getActiveCommit (const juce::ValueTree& stateTree)
{
    const auto source { stateTree.getChildWithName (juce::Identifier { stateTree.getProperty (Id::source).toString() }) };

    return source.getChild (static_cast<int> (source.getProperty (Id::selectedIndex, 0)));
}

juce::ValueTree TITModel::getActiveFile (const juce::ValueTree& stateTree)
{
    const auto isAll { static_cast<bool> (stateTree.getProperty (Id::isAllFilesMode, false)) };
    const auto parent { isAll ? stateTree.getChildWithName (jam::Format::toType (Id::allFiles))
                              : getActiveCommit (stateTree) };

    return parent.getChild (static_cast<int> (parent.getProperty (Id::selectedIndex, 0)));
}

static constexpr const char* cancelModesText { "console input terminal history search conflictResolve branchPicker branchName rebaseList rebaseReword menuConfig menuPreferences menuInitializeLocation menuCloneLocation setupWizard email initialBranchName repositoryName repositoryUrl remoteUrl" };
juce::Identifier TITModel::toKeyType (std::string_view name)
{
    std::string tag { name };

    std::transform (tag.begin(), tag.end(), tag.begin(), [] (unsigned char ch)
    {
        return static_cast<char> (ch == Chars::space ? Chars::underscore : std::toupper (ch));
    });

    return juce::Identifier { jam::Strings::fromView (tag) };
}

static constexpr std::pair<std::string_view, const char*> commandModes[] {
    { "quit", "menuNotRepo menuNormal menuMerging menuRebasing menuTimeTraveling menuDirtyOperation menuPinned startup menuConfig menuPreferences menuInitializeLocation menuCloneLocation setupWizard" },
    { "config", "menuNotRepo menuNormal menuMerging menuRebasing menuTimeTraveling menuDirtyOperation menuPinned" },
    { "init", "menuNotRepo" },
    { "clone", "menuNotRepo" },
    { "init here", "menuInitializeLocation" },
    { "init subdir", "menuInitializeLocation" },
    { "clone here", "menuCloneLocation" },
    { "clone subdir", "menuCloneLocation" },
    { "switch remote", "menuConfig" },
    { "branch picker", "menuConfig" },
    { "preferences", "menuConfig" },
    { "preferences increment", "menuPreferences" },
    { "preferences decrement", "menuPreferences" },
    { "preferences increment ten", "menuPreferences" },
    { "preferences decrement ten", "menuPreferences" },
    { "push", "menuNormal" },
    { "finalize merge", "menuMerging" },
    { "abort merge", "menuMerging" },
    { "rebase continue", "menuRebasing" },
    { "rebase abort", "menuRebasing" },
    { "commit", "menuNormal" },
    { "commit push", "menuNormal" },
    { "reset discard changes", "menuNormal menuPinned" },
    { "force push", "menuNormal" },
    { "replace local", "menuNormal" },
    { "pull merge", "menuNormal" },
    { "dirty pull merge", "menuNormal" },
    { "add remote", "menuNormal menuConfig" },
    { "unpin", "menuPinned" },
    { "view changes", "menuNormal" },
    { "incoming outgoing", "menuNormal" },
    { "history", "menuNormal menuTimeTraveling menuPinned" },
    { "time travel return", "menuTimeTraveling" },
    { "dirty continue", "menuDirtyOperation" },
    { "dirty abort", "menuDirtyOperation" },
    { "history tab", "history conflictResolve branchPicker" },
    { "copy hash", "history" },
    { "copy full hash", "history" },
    { "rewind", "history" },
    { "search history", "history" },
    { "function history", "history" },
    { "time travel", "history" },
    { "pin", "history" },
    { "rebase interactive", "history" },
    { "pane left", "history branchPicker conflictResolve" },
    { "pane right", "history branchPicker conflictResolve" },
    { "history focus next", "history" },
    { "history shrink left", "history" },
    { "history grow left", "history" },
    { "history reset split", "history" },
    { "history zoom", "history" },
    { "history toggle all files", "history" },
    { "history toggle full file", "history" },
    { "history toggle split diff", "history" },
    { "history toggle whitespace", "history" },
    { "history toggle compare", "history" },
    { "history file history", "history" },
    { "history commit details", "history" },
    { "history help", "history" },
    { "history copy commit", "history" },
    { "history next hunk", "history" },
    { "history prev hunk", "history" },
    { "history next match", "history" },
    { "history prev match", "history" },
    { "history top", "history" },
    { "history bottom", "history" },
    { "history half page down", "history" },
    { "history half page up", "history" },
    { "search submit", "search" },
    { "conflict space", "conflictResolve" },
    { "conflict enter", "conflictResolve" },
    { "branch picker enter", "branchPicker" },
    { "branch picker add", "branchPicker" },
    { "branch picker merge", "branchPicker" },
    { "branch picker delete", "branchPicker" },
    { "branch picker rebase", "branchPicker" },
    { "new branch name submit", "branchName" },
    { "rebase squash", "rebaseList" },
    { "rebase fixup", "rebaseList" },
    { "rebase reword", "rebaseList" },
    { "rebase drop", "rebaseList" },
    { "rebase move down", "rebaseList" },
    { "rebase move up", "rebaseList" },
    { "rebase apply", "rebaseList" },
    { "reword submit", "rebaseReword" },
    { "initial branch name submit", "initialBranchName" },
    { "repository name submit", "repositoryName" },
    { "repository url submit", "repositoryUrl" },
    { "remote url submit", "remoteUrl" },
    { "email submit", "email" },
    { "setup wizard enter", "setupWizard" },
    { "cancel", cancelModesText },
    { "input submit", "input" },
    { "split line", "insert" },
    { "default mode", "visual open" },
    { "insert before", "normal" },
    { "insert after", "normal" },
    { "insert line start", "normal" },
    { "insert line end", "normal" },
    { "open line below", "normal" },
    { "open line above", "normal" },
    { "delete action", "normal visual" },
    { "change", "normal visual" },
    { "delete character", "normal visual" },
    { "paste after", "normal visual" },
    { "paste before", "normal visual" },
    { "undo", "normal" },
    { "redo", "normal" },
};
juce::ValueTree TITModel::getKeysTree (const jam::ConfigDocument& document)
{
    const auto table { getConfigTable (document, Id::keys) };
    const auto defaultTable { getConfigTable (*jam::ConfigDocument::getOrCreate (juce::Identifier { files::titSettings }), Id::keys) };
    jam::HashMap<juce::Identifier, bool> overridden;

    for (const auto& [name, modes] : commandModes)
    {
        const auto keyType { toKeyType (name) };

        if (table.hasProperty (keyType) or defaultTable.hasProperty (keyType))
            overridden.addOrReplace (keyType, true);
    }

    juce::ValueTree keys { jam::Format::toType (Id::keys) };

    for (const auto& child : jam::TextEditor::getDefaultKeys())
        if (not overridden.contains (jam::Format::toType (child.getType())))
            keys.appendChild (child.createCopy(), nullptr);

    static const std::array<std::pair<juce::Identifier, const char*>, 3> promptKeys {{
        { Id::left,           "\"cursor left\""  },
        { Id::right,          "\"cursor right\"" },
        { Id::deleteBackward, "backspace"        }
    }};

    for (const auto& [name, key] : promptKeys)
        keys.appendChild (juce::ValueTree { jam::Format::toType (name), { { Id::value, key }, { Id::mode, Id::prompt.toString() }, { Id::layer, "" } } }, nullptr);
    keys.appendChild (juce::ValueTree { jam::Format::toType (juce::Identifier { "quit" }), { { Id::value, "ctrl+c" } } }, nullptr);

    for (const auto& [name, modes] : commandModes)
    {
        const auto keyType { toKeyType (name) };

        if (table.hasProperty (keyType))
            keys.appendChild (juce::ValueTree { keyType, { { Id::value, table.getProperty (keyType) }, { Id::mode, modes } } }, nullptr);
        else if (defaultTable.hasProperty (keyType))
            keys.appendChild (juce::ValueTree { keyType, { { Id::value, defaultTable.getProperty (keyType) }, { Id::mode, modes } } }, nullptr);
    }

    return keys;
}

static void setStyleTree (juce::ValueTree& target, const juce::ValueTree& source)
{
    for (int index { 0 }; index < source.getNumProperties(); ++index)
    {
        const auto name { source.getPropertyName (index) };
        target.setProperty (name, source.getProperty (name), nullptr);
    }

    for (const auto& child : source)
    {
        if (auto existing { target.getChildWithName (child.getType()) }; existing.isValid())
            setStyleTree (existing, child);
        else
            target.appendChild (child.createCopy(), nullptr);
    }
}

juce::ValueTree TITModel::getStyleTree (const jam::ConfigDocument& document)
{
    auto merged { getDefaultStyleTree() };
    setStyleTree (merged, jam::CssDocument::parse (jam::CssWriter {}.getText (document))->getValueTree (jam::Format::toType (Id::config), jam::CssDocument::getSheetType (files::styleSheet)));
    return merged;
}

juce::ValueTree TITModel::getDefaultStyleTree()
{
    return jam::CssDocument::getOrCreate (juce::Identifier { files::styleSheet })->getValueTree (jam::Format::toType (Id::config), jam::CssDocument::getSheetType (files::styleSheet));
}

const juce::String& TITModel::getOrCreateDefaultThemeText()
{
    static const juce::String defaultText { BinaryData::getString (files::theme) + juce::String::charToString (Chars::newline)
                                            + jam::MarkdownWriter {}.getText (jam::ConfigDocument::toDocument (*jam::CssDocument::getOrCreate (juce::Identifier { files::styleSheet }))) };

    return defaultText;
}

void TITModel::loadFromPath()
{
    const auto& userDocument { *jam::ConfigDocument::getOrCreate (juce::Identifier { files::titSettings }) };
    const auto& themeDocument { *jam::ConfigDocument::getOrCreate (juce::Identifier { files::theme }, getOrCreateDefaultThemeText()) };
    const auto getUserTree { [] (const jam::ConfigDocument& document)
    {
        juce::ValueTree tree { jam::Format::toType (Id::tit) };

        tree.appendChild (getConfigTable (document, Id::preferences), nullptr);
        tree.appendChild (getKeysTree (document), nullptr);
        return tree;
    } };
    auto [userTree, userError] { getOrCreateConfigTree (getConfigFile (files::titSettings), userDocument,
                                                        [] { return BinaryData::getString (files::titSettings); },
                                                        getUserTree, getUserTree (userDocument)) };
    auto keys { userTree.getChildWithName (jam::Format::toType (Id::keys)) };
    userTree.removeChild (keys, nullptr);
    setValuesFrom (userTree);

    const auto themeFile { getConfigFile (files::theme) };
    auto [theme, themeError] { getOrCreateConfigTree (themeFile, themeDocument, getOrCreateDefaultThemeText, getStyleTree, getDefaultStyleTree()) };
    juce::StringArray errors { userError, themeError };

    setChild (keys);
    setChild (theme);
    errors.removeEmptyStrings();

    state.setProperty (Id::message, errors.joinIntoString (juce::String::charToString (Chars::newline)), nullptr);
}

void TITModel::setChild (juce::ValueTree child)
{
    state.removeChild (state.getChildWithName (child.getType()), nullptr);
    state.appendChild (child, nullptr);
}

void TITModel::setPreference (const juce::Identifier& key, const juce::String& text)
{
    const auto file { getConfigFile (files::titSettings) };
    const auto document { jam::ConfigDocument::parse (file.loadFileAsString(), file.getFullPathName()) };

    if (document != nullptr)
    {
        if (const auto* row { document->getConfigRow (Id::preferences, key) }; row != nullptr)
        {
            file.replaceWithText (jam::MarkdownWriter { jam::MarkdownWriter::defaultLineWrap, {}, { { row->getChildByID (Id::value), text } } }.getText (*document));
            loadFromPath();
        }
    }
}

void TITModel::setInterval (int delta)
{
    static constexpr int minUpdateInterval { 1 };
    static constexpr int maxUpdateInterval { 60 };

    setPreference (Id::updateInterval,
                   juce::String { juce::jlimit (minUpdateInterval, maxUpdateInterval, static_cast<int> (getPreference (Id::updateInterval)) + delta) });
}
