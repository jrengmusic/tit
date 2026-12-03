#include "TITProcessor.h"
#include "TITView.h"

static juce::String getOperationText (const juce::ValueTree& git)
{
    static constexpr std::array texts {
        text::Header::notRepo, text::Header::ready, text::Header::merging, text::Header::conflicted,
        text::Header::rebasing, text::Header::timeTravel, text::Header::dirtyOperation, text::Header::ready, text::Header::pinnedAt
    };

    const auto operation { static_cast<int> (git.getProperty (Id::operation)) };

    if (operation == map::Operation::timeTraveling and static_cast<bool> (git.getProperty (Id::isDetached)) and not static_cast<bool> (git.getProperty (Id::isTitTimeTravel)))
        return juce::String::fromUTF8 (text::Header::detached);

    if (operation == map::Operation::pinned)
        return juce::String::fromUTF8 (texts.at (static_cast<size_t> (operation))) + juce::String::charToString (Chars::space) + git.getProperty (Id::currentHash).toString();

    return juce::String::fromUTF8 (texts.at (static_cast<size_t> (operation)));
}

static juce::String getBranchText (const juce::ValueTree& git)
{
    if (static_cast<bool> (git.getProperty (Id::isDetached)) and not static_cast<bool> (git.getProperty (Id::isTitTimeTravel)))
        return git.getProperty (Id::currentHash).toString();

    const auto branch { git.getProperty (Id::currentBranch).toString() };

    return juce::String::fromUTF8 (text::Header::branchMark) + juce::String::charToString (Chars::space)
           + (branch.isNotEmpty() ? branch : juce::String::fromUTF8 (text::Header::notAvailable));
}

static juce::String getRemoteText (const juce::ValueTree& git)
{
    const auto remoteUrl { git.getProperty (Id::remoteUrl).toString() };

    if (remoteUrl.isEmpty())
        return juce::String::fromUTF8 (text::Header::noRemote);

    return juce::String::fromUTF8 (text::Header::remoteMark) + juce::String::charToString (Chars::space) + remoteUrl;
}

static juce::String getWorkingTreeText (const juce::ValueTree& git)
{
    if (static_cast<int> (git.getProperty (Id::workingTree)) != map::WorkingTree::dirty)
        return juce::String::fromUTF8 (text::Header::clean);

    const auto count { static_cast<int> (git.getProperty (Id::modifiedCount)) };

    if (count > 0)
        return juce::String::fromUTF8 (text::Header::dirty) + juce::String::charToString (Chars::space)
               + juce::String::fromUTF8 (text::Header::modifiedMark) + juce::String::charToString (Chars::space) + juce::String { count };

    return juce::String::fromUTF8 (text::Header::dirty);
}

static juce::String getTimelineText (const juce::ValueTree& git)
{
    const auto space { juce::String::charToString (Chars::space) };

    if (static_cast<int> (git.getProperty (Id::operation)) == map::Operation::timeTraveling)
        return juce::String::fromUTF8 (text::Header::detachedAt) + space + git.getProperty (Id::currentHash).toString();

    const auto ahead { static_cast<int> (git.getProperty (Id::commitsAhead)) };
    const auto behind { static_cast<int> (git.getProperty (Id::commitsBehind)) };
    const auto aheadMark { juce::String::fromUTF8 (text::Header::aheadMark) };
    const auto behindMark { juce::String::fromUTF8 (text::Header::behindMark) };
    const std::array<juce::String, 5> texts {
        juce::String::fromUTF8 (text::Header::timelineNone),
        juce::String::fromUTF8 (text::Header::inSync),
        juce::String::fromUTF8 (text::Header::ahead) + (ahead > 0 ? space + aheadMark + juce::String { ahead } : juce::String {}),
        juce::String::fromUTF8 (text::Header::behind) + (behind > 0 ? space + behindMark + juce::String { behind } : juce::String {}),
        juce::String::fromUTF8 (text::Header::diverged) + (ahead > 0 ? space + aheadMark + juce::String { ahead } : juce::String {})
            + (behind > 0 ? space + behindMark + juce::String { behind } : juce::String {})
    };

    return texts.at (static_cast<size_t> (static_cast<int> (git.getProperty (Id::timeline))));
}

static juce::String getTimelineDescription (const juce::ValueTree& git)
{
    const auto space { juce::String::charToString (Chars::space) };

    if (static_cast<int> (git.getProperty (Id::operation)) == map::Operation::timeTraveling)
    {
        if (static_cast<bool> (git.getProperty (Id::isTitTimeTravel)))
            return juce::String::fromUTF8 (text::Header::viewingCommit) + space
                   + juce::Time::fromISO8601 (git.getProperty (Id::commitDate).toString()).formatted (text::Header::commitDateFormat);

        return juce::String::fromUTF8 (text::Header::notOnBranch);
    }

    const auto ahead { static_cast<int> (git.getProperty (Id::commitsAhead)) };
    const auto behind { static_cast<int> (git.getProperty (Id::commitsBehind)) };
    const auto hasRemote { static_cast<int> (git.getProperty (Id::remote)) == map::Remote::hasRemote };
    const std::array<juce::String, 5> texts {
        juce::String::fromUTF8 (hasRemote ? text::Header::remoteNoCommits : text::Header::noRemoteDescription),
        juce::String::fromUTF8 (text::Header::inSyncDescription),
        juce::String { ahead } + space + juce::String::fromUTF8 (text::Header::aheadDescription),
        juce::String { behind } + space + juce::String::fromUTF8 (text::Header::behindDescription),
        juce::String { ahead } + juce::String::fromUTF8 (text::Header::divergedAheadMark) + space
            + juce::String { behind } + juce::String::fromUTF8 (text::Header::divergedBehindMark)
    };
    return texts.at (static_cast<size_t> (static_cast<int> (git.getProperty (Id::timeline))));
}

static juce::String getLfsText (const juce::ValueTree& git)
{
    if (not static_cast<bool> (git.getProperty (Id::isUsingLfs)))
        return {};

    return juce::String::fromUTF8 (static_cast<bool> (git.getProperty (Id::isLfsReady)) ? text::Header::lfs : text::Header::lfsNotReady);
}

static std::string_view getFooterHint (const juce::ValueTree& state)
{
    static const jam::HashMap<int, std::array<const char*, 2>> hints {
        { map::EditorMode::console, { text::Footer::consoleRunning, text::Footer::consoleComplete } },
        { map::EditorMode::history, { text::Reading::stateHistoryFooter, text::Reading::stateInspectFooter } },
        { map::EditorMode::conflictResolve, { text::Footer::conflictFiles, text::Footer::conflictVersion } },
        { map::EditorMode::branchPicker, { text::Footer::branchPickerOther, text::Footer::branchPickerCurrent } },
        { map::EditorMode::confirmation, { text::Footer::confirmation, text::Footer::confirmation } },
        { map::EditorMode::input, { text::Footer::input, text::Footer::input } },
        { map::EditorMode::branchName, { text::Footer::input, text::Footer::input } },
        { map::EditorMode::rebaseReword, { text::Footer::input, text::Footer::input } },
        { map::EditorMode::rebaseList, { text::Footer::rebaseList, text::Footer::rebaseList } },
        { map::EditorMode::menuPreferences, { text::Footer::preferences, text::Footer::preferences } },
        { map::EditorMode::email, { text::Footer::input, text::Footer::input } },
        { map::EditorMode::initialBranchName, { text::Footer::inputDual, text::Footer::invalidUrl } },
        { map::EditorMode::repositoryName, { text::Footer::input, text::Footer::input } },
        { map::EditorMode::repositoryUrl, { text::Footer::input, text::Footer::invalidUrl } },
        { map::EditorMode::remoteUrl, { text::Footer::input, text::Footer::invalidUrl } },
    };

    static const auto alternates ([]
    {
        jam::Function::Map<int, jam::Function::pointerCapacity, bool (const juce::ValueTree&)> map;
        map.add (map::EditorMode::console, [] (int, const juce::ValueTree& s) { return not static_cast<bool> (s.getProperty (Id::isRunning)); });
        map.add (map::EditorMode::history, [] (int, const juce::ValueTree& s) { return static_cast<int> (s.getProperty (Id::historyState, static_cast<int> (map::HistoryState::browse))) == map::HistoryState::inspect; });
        map.add (map::EditorMode::conflictResolve, [] (int, const juce::ValueTree& s) { return static_cast<int> (s.getProperty (Id::focusedPane)) != map::ConflictPane::files; });
        map.add (map::EditorMode::branchPicker, [] (int, const juce::ValueTree& s)
        {
            const auto branches { s.getChildWithName (jam::Format::toType (Id::branches)) };
            return static_cast<bool> (branches.getChild (static_cast<int> (branches.getProperty (Id::selectedIndex))).getProperty (Id::isCurrent));
        });
        auto isInvalidUrl = [] (int, const juce::ValueTree& s)
        {
            return not TITGitProcessor::isValidUrl (s.getProperty (Id::text).toString());
        };
        map.add (map::EditorMode::repositoryUrl, isInvalidUrl);
        map.add (map::EditorMode::remoteUrl, isInvalidUrl);
        map.add (map::EditorMode::initialBranchName, [] (int, const juce::ValueTree& s)
        {
            const auto remote { s.getProperty (Id::remoteUrl).toString().trim() };
            return remote.isNotEmpty() and not TITGitProcessor::isValidUrl (remote);
        });
        return map;
    }());

    const auto mode { static_cast<int> (state.getProperty (Id::mode)) };

    if (hints.contains (mode))
        return hints.at (mode).at (alternates.contains (mode) and alternates.get (mode, state) ? 1 : 0);

    return {};
}

static void setHeaderRow (juce::ValueTree& headerTree, const juce::Identifier& rowId,
                          const juce::String& left, const juce::String& right)
{
    if (auto row { headerTree.getChildWithName (jam::Format::toType (rowId)) }; row.isValid())
    {
        row.setProperty (Id::left, left, nullptr);
        row.setProperty (Id::right, right, nullptr);
    }
}

TITProcessor::TITProcessor()
{
    registerEvents();
    registerCommands();
    model->addListener (this);
}

TITProcessor::~TITProcessor()
{
    releaseResources();
}

void TITProcessor::prepare()
{
    const auto directory { TITGitProcessor::getRepositoryDirectory (juce::File::getCurrentWorkingDirectory()) };

    directory.getChildFile (files::gitDirectory).getChildFile (files::indexLock).deleteFile();
    config->loadFromPath();
    jam::TerminalAppProcessor::prepare();
    git.prepare();
    model->state.setProperty (Id::directory, directory.getFullPathName(), nullptr);
    lastAutoUpdateMs = juce::Time::currentTimeMillis();
    startTimer (autoUpdateTimerId, pollIntervalMs);
    git.update();
}

void TITProcessor::releaseResources()
{
    stopTimer (confirmTimerId);
    stopTimer (autoUpdateTimerId);
    cancelPendingUpdate();
    model->removeListener (this);
    jam::TerminalAppProcessor::releaseResources();
}

jam::Model& TITProcessor::getModel() noexcept
{
    return *model;
}

jam::Registry::Getters& TITProcessor::getConsoleGetters() noexcept
{
    return git.console.userInterfaceGetters;
}

jam::Registry::Events& TITProcessor::getConsoleEvents() noexcept
{
    return git.console.chainEvents;
}

juce::ValueTree TITProcessor::getGitTree() const
{
    return model->state.getChildWithName (jam::Format::toType (Id::git));
}

void TITProcessor::runGit (const juce::StringArray& commandLines, const juce::StringArray& fallbackCommandLines)
{
    model->state.setProperty (Id::mode, static_cast<int> (map::EditorMode::console), nullptr);
    git.run (commandLines, fallbackCommandLines);
}

static std::string_view getInputError (juce::CommandID commandId, const juce::String& value)
{
    static const jam::HashMap<juce::CommandID, const char*> emptyErrors {
        { map::CommandId::inputSubmit, text::Footer::commitMessageEmpty },
        { map::CommandId::rewordSubmit, text::Footer::commitMessageEmpty },
        { map::CommandId::newBranchNameSubmit, text::Footer::branchNameEmpty },
        { map::CommandId::initialBranchNameSubmit, text::Footer::branchNameEmpty },
        { map::CommandId::repositoryNameSubmit, text::Repository::directoryNameEmpty },
        { map::CommandId::repositoryUrlSubmit, text::Repository::urlEmpty },
        { map::CommandId::remoteUrlSubmit, text::Repository::remoteUrlEmpty },
        { map::CommandId::emailSubmit, text::Setup::emailInvalid },
    };

    if (value.isEmpty() and emptyErrors.contains (commandId)) return emptyErrors.at (commandId);

    static const auto formatErrors ([]
    {
        jam::Function::Map<juce::CommandID, jam::Function::pointerCapacity, std::string_view (const juce::String&)> map;
        auto urlError = [] (juce::CommandID, const juce::String& s) -> std::string_view { return TITGitProcessor::isValidUrl (s) ? std::string_view {} : text::Repository::urlInvalid; };
        auto branchError = [] (juce::CommandID, const juce::String& s) -> std::string_view { return TITGitProcessor::isValidBranchName (s) ? std::string_view {} : text::Repository::branchNameInvalid; };
        map.add (map::CommandId::remoteUrlSubmit, urlError);
        map.add (map::CommandId::repositoryUrlSubmit, urlError);
        map.add (map::CommandId::initialBranchNameSubmit, branchError);
        map.add (map::CommandId::newBranchNameSubmit, branchError);
        map.add (map::CommandId::emailSubmit, [] (juce::CommandID, const juce::String& s) -> std::string_view { return s.contains (text::Setup::emailMark) and s.contains (text::Setup::domainMark) ? std::string_view {} : text::Setup::emailInvalid; });
        return map;
    }());

    if (formatErrors.contains (commandId)) return formatErrors.get (commandId, value);
    return {};
}

void TITProcessor::performInput (juce::CommandID commandId, std::string_view text)
{
    if (inputCommands.contains (commandId))
    {
        const auto value { jam::Strings::fromView (text) };
        auto error { getInputError (commandId, value) };

        if (error.empty() and commandId == map::CommandId::initialBranchNameSubmit)
        {
            const auto remote { model->state.getProperty (Id::remoteUrl).toString().trim() };

            if (remote.isNotEmpty() and not TITGitProcessor::isValidUrl (remote))
                error = text::Repository::urlInvalid;
        }

        if (error.empty())
            inputCommands.get (commandId, value);
        else
            setAlert (text::Footer::invalidInput, error);
    }
}
static juce::String getShortcut (const juce::ValueTree& state, int commandId)
{
    if (commandId == map::CommandId::cancel) return {};

    static const jam::HashMap<int, int> aliases {
        { map::CommandId::pushAutoSync, map::CommandId::push },
        { map::CommandId::removeRemote, map::CommandId::addRemote },
        { map::CommandId::pullRebase, map::CommandId::addRemote },
    };
    const auto keyCommandId { aliases.contains (commandId) ? aliases.at (commandId) : commandId };
    const jam::SharedInstance<map::CommandId> commandIds { std::in_place };
    const auto keys { state.getChildWithName (jam::Format::toType (Id::keys)) };
    const auto entry { keys.getChildWithName (jam::Format::toType (commandIds->get (keyCommandId))) };

    return entry.getProperty (Id::value).toString();
}

static void addMenuItem (juce::ValueTree& menuTree, const jam::ConfigDocument& menuDoc,
                         const char* key, int commandId, bool isEnabled = true, std::string_view valueSuffix = {},
                         std::string_view labelOverride = {})
{
    static constexpr std::string_view emptyEmojiPadding { "  " };
    const auto& rows { menuDoc.getConfigRows (jam::Format::toScreamingSnakeCase (key)) };

    if (const auto* row { rows.isEmpty() ? nullptr : rows[0] }; row != nullptr)
    {
        const auto emoji { menuDoc.getTableValueView (*row, Id::emoji) };
        const auto baseLabel { not labelOverride.empty() ? labelOverride : menuDoc.getTableValueView (*row, Id::value) };

        std::string text;
        text.reserve (emoji.size() + baseLabel.size() + valueSuffix.size() + 8);

        if (not emoji.empty())
        {
            text.append (emoji);
            text.push_back (static_cast<char> (Chars::space));
        }
        else
        {
            text.append (emptyEmojiPadding);
        }

        text.append (baseLabel);

        if (not valueSuffix.empty())
        {
            text.append (jam::Strings::getView (Id::diagnosticSeparator));
            text.append (valueSuffix);
        }

        menuTree.appendChild (juce::ValueTree { jam::Format::toType (Id::item),
                                                { { Id::id, jam::Strings::fromView (key) },
                                                  { Id::command, commandId },
                                                  { Id::text, jam::Strings::fromView (text) },
                                                  { Id::isEnabled, isEnabled } } },
                              nullptr);
    }
}

static void addMenuSeparator (juce::ValueTree& menuTree)
{
    if (menuTree.getNumChildren() > 0)
        menuTree.appendChild (juce::ValueTree { jam::Format::toType (Id::separator) }, nullptr);
}

static void addNormalMenuItems (juce::ValueTree& menuTree, const jam::ConfigDocument& menuDoc, const juce::ValueTree& state)
{
    const auto git { state.getChildWithName (jam::Format::toType (Id::git)) };
    const auto isDirty { static_cast<int> (git.getProperty (Id::workingTree)) == map::WorkingTree::dirty };
    const auto hasRemote { static_cast<int> (git.getProperty (Id::remote)) == map::Remote::hasRemote };
    const auto timeline { static_cast<int> (git.getProperty (Id::timeline)) };
    const auto isCacheReady { static_cast<bool> (state.getProperty (Id::isCacheReady)) };

    if (isDirty)
    {
        addMenuItem (menuTree, menuDoc, "commit", map::CommandId::commit);

        if (hasRemote)
            addMenuItem (menuTree, menuDoc, "commit push", map::CommandId::commitPush);

        addMenuItem (menuTree, menuDoc, "view changes", map::CommandId::viewChanges);
        addMenuItem (menuTree, menuDoc, "reset discard changes", map::CommandId::resetDiscardChanges);
    }

    if (hasRemote)
    {
        if (timeline == map::Timeline::ahead)
        {
            if (not isDirty)
            {
                addMenuItem (menuTree, menuDoc, "push", map::CommandId::push);
                addMenuItem (menuTree, menuDoc, "force push", map::CommandId::forcePush);
            }

            addMenuItem (menuTree, menuDoc, "incoming outgoing", map::CommandId::incomingOutgoing);
        }
        else if (timeline == map::Timeline::behind)
        {
            if (not isDirty)
            {
                addMenuItem (menuTree, menuDoc, "pull merge", map::CommandId::pullMerge);
                addMenuItem (menuTree, menuDoc, "pull rebase", map::CommandId::pullRebase);
            }
            else
            {
                addMenuItem (menuTree, menuDoc, "dirty pull merge", map::CommandId::dirtyPullMerge);
            }

            addMenuItem (menuTree, menuDoc, "replace local", map::CommandId::replaceLocal);
            addMenuItem (menuTree, menuDoc, "incoming outgoing", map::CommandId::incomingOutgoing);
        }
        else if (timeline == map::Timeline::diverged)
        {
            if (not isDirty)
            {
                addMenuItem (menuTree, menuDoc, "push auto sync", map::CommandId::pushAutoSync);
                addMenuItem (menuTree, menuDoc, "pull merge diverged", map::CommandId::pullMerge);
                addMenuItem (menuTree, menuDoc, "pull rebase", map::CommandId::pullRebase);
            }
            else
            {
                addMenuItem (menuTree, menuDoc, "dirty pull merge", map::CommandId::dirtyPullMerge);
            }

            addMenuItem (menuTree, menuDoc, "force push", map::CommandId::forcePush);
            addMenuItem (menuTree, menuDoc, "replace local", map::CommandId::replaceLocal);
            addMenuItem (menuTree, menuDoc, "incoming outgoing", map::CommandId::incomingOutgoing);
        }
    }

    addMenuSeparator (menuTree);
    addMenuItem (menuTree, menuDoc, isCacheReady ? "history" : "history loading", map::CommandId::history, isCacheReady);

    if (not hasRemote)
    {
        addMenuSeparator (menuTree);
        addMenuItem (menuTree, menuDoc, "add remote", map::CommandId::addRemote);
    }
}

std::unique_ptr<juce::Component> TITProcessor::createView()
{
    auto view { std::make_unique<TITView> (*this) };
    setModeFromOperation();
    setHeader();
    setFooter();
    setMenu();
    return view;
}

bool TITProcessor::isCommandActive (juce::CommandID commandId) const
{
    static const jam::HashMap<juce::CommandID, bool> alwaysActive {
        { map::CommandId::config, true },
        { map::CommandId::cancel, true },
        { map::CommandId::preferencesIncrement, true },
        { map::CommandId::preferencesDecrement, true },
        { map::CommandId::preferencesIncrementTen, true },
        { map::CommandId::preferencesDecrementTen, true },
        { map::CommandId::inputSubmit, true },
        { map::CommandId::initialBranchNameSubmit, true },
        { map::CommandId::repositoryNameSubmit, true },
        { map::CommandId::newBranchNameSubmit, true },
        { map::CommandId::emailSubmit, true },
        { map::CommandId::rewordSubmit, true },
        { map::CommandId::remoteUrlSubmit, true },
        { map::CommandId::repositoryUrlSubmit, true },
    };

    if (alwaysActive.contains (commandId))
        return true;
    const auto mode { static_cast<int> (model->state.getProperty (Id::mode)) };

    if (mode == map::EditorMode::history or mode == map::EditorMode::search)
    {
        static const jam::HashMap<juce::CommandID, bool> historyCommands {
            { map::CommandId::historyTab, true },
            { map::CommandId::historyFocusNext, true },
            { map::CommandId::historyShrinkLeft, true },
            { map::CommandId::historyGrowLeft, true },
            { map::CommandId::historyResetSplit, true },
            { map::CommandId::historyZoom, true },
            { map::CommandId::historyToggleAllFiles, true },
            { map::CommandId::historyToggleFullFile, true },
            { map::CommandId::historyToggleSplitDiff, true },
            { map::CommandId::historyToggleWhitespace, true },
            { map::CommandId::historyToggleCompare, true },
            { map::CommandId::historyFileHistory, true },
            { map::CommandId::historyCommitDetails, true },
            { map::CommandId::historyHelp, true },
            { map::CommandId::historyCopyCommit, true },
            { map::CommandId::historyNextHunk, true },
            { map::CommandId::historyPrevHunk, true },
            { map::CommandId::historyNextMatch, true },
            { map::CommandId::historyPrevMatch, true },
            { map::CommandId::historyTop, true },
            { map::CommandId::historyBottom, true },
            { map::CommandId::historyHalfPageDown, true },
            { map::CommandId::historyHalfPageUp, true },
            { map::CommandId::searchHistory, true },
            { map::CommandId::searchSubmit, true },
            { map::CommandId::copyHash, true },
            { map::CommandId::copyFullHash, true },
            { map::CommandId::rebaseInteractive, true },
        };

        if (historyCommands.contains (commandId))
            return true;
    }

    if (mode == map::EditorMode::branchPicker)
    {
        const auto isCurrent { static_cast<int> (getSelectedBranch().getProperty (Id::isCurrent, 0)) != 0 };

        if (commandId == map::CommandId::branchPickerEnter
            or commandId == map::CommandId::branchPickerAdd
            or commandId == map::CommandId::historyTab)
            return true;

        if (not isCurrent
            and (commandId == map::CommandId::branchPickerMerge
                 or commandId == map::CommandId::branchPickerDelete
                 or commandId == map::CommandId::branchPickerRebase))
            return true;
    }

    if (mode == map::EditorMode::conflictResolve)
    {
        if (commandId == map::CommandId::conflictSpace
            or commandId == map::CommandId::conflictEnter
            or commandId == map::CommandId::historyTab)
            return true;
    }

    if (mode == map::EditorMode::rebaseList)
    {
        static const jam::HashMap<juce::CommandID, bool> rebaseCommands {
            { map::CommandId::rebaseSquash, true },
            { map::CommandId::rebaseFixup, true },
            { map::CommandId::rebaseReword, true },
            { map::CommandId::rebaseDrop, true },
            { map::CommandId::rebaseMoveDown, true },
            { map::CommandId::rebaseMoveUp, true },
            { map::CommandId::rebaseApply, true },
        };

        if (rebaseCommands.contains (commandId))
            return true;
    }

    if (mode == map::EditorMode::setupWizard and commandId == map::CommandId::setupWizardEnter)
        return true;

    const auto effectiveId { getCommandId (commandId) };
    const auto menuTree { model->state.getChildWithName (jam::Format::toType (Id::menu)) };

    return std::any_of (menuTree.begin(), menuTree.end(), [effectiveId] (const juce::ValueTree& item)
    {
        return static_cast<int> (item.getProperty (Id::command, 0)) == effectiveId
               and static_cast<bool> (item.getProperty (Id::isEnabled, true));
    });
}

juce::CommandID TITProcessor::getCommandId (juce::CommandID commandId) const
{
    const auto gitTree { model->state.getChildWithName (jam::Format::toType (Id::git)) };
    const auto mode { static_cast<int> (model->state.getProperty (Id::mode)) };
    const auto hasRemote { static_cast<int> (gitTree.getProperty (Id::remote)) == map::Remote::hasRemote };
    const auto isDirty { static_cast<int> (gitTree.getProperty (Id::workingTree)) == map::WorkingTree::dirty };

    if (commandId == map::CommandId::commitPush or commandId == map::CommandId::push)
        return isDirty ? map::CommandId::commitPush
                       : (static_cast<int> (gitTree.getProperty (Id::timeline)) == map::Timeline::diverged ? map::CommandId::pushAutoSync : map::CommandId::push);

    if (commandId == map::CommandId::addRemote and hasRemote)
        return mode == map::EditorMode::menuConfig ? map::CommandId::removeRemote : map::CommandId::pullRebase;

    return commandId;
}

static std::string formatText (std::string_view pattern, std::initializer_list<std::string_view> args)
{
    static constexpr std::string_view placeholder { "%s" };
    std::string result;
    result.reserve (pattern.size());
    size_t offset { 0 };

    for (const auto arg : args)
    {
        if (const auto pos { pattern.find (placeholder, offset) }; pos != std::string_view::npos)
        {
            result.append (pattern.substr (offset, pos - offset));
            result.append (arg);
            offset = pos + placeholder.size();
        }
    }

    result.append (pattern.substr (offset));
    return result;
}

void TITProcessor::setConfirmation (juce::CommandID commandId, int dialog,
                                    std::initializer_list<std::string_view> titleArgs,
                                    std::initializer_list<std::string_view> explanationArgs,
                                    bool hasCancel)
{
    const auto titleText { titleArgs.size() > 0 ? formatText (map::confirmationTitle[dialog], titleArgs) : std::string {} };
    const auto explanationText { explanationArgs.size() > 0 ? formatText (map::confirmationExplanation[dialog], explanationArgs) : std::string {} };
    const auto titleView { titleArgs.size() > 0 ? std::string_view { titleText } : std::string_view { map::confirmationTitle[dialog] } };
    const auto explanationView { explanationArgs.size() > 0 ? std::string_view { explanationText } : std::string_view { map::confirmationExplanation[dialog] } };

    juce::ValueTree confirmation { jam::Format::toType (Id::confirmation),
                                   { { Id::command, static_cast<int> (commandId) },
                                     { Id::mode, static_cast<int> (model->state.getProperty (Id::mode)) },
                                     { Id::title, jam::Strings::fromView (titleView) },
                                     { Id::description, jam::Strings::fromView (explanationView) },
                                     { Id::yes, jam::Strings::fromView (map::confirmationYes[dialog]) },
                                     { Id::no, jam::Strings::fromView (map::confirmationNo[dialog]) } } };

    if (hasCancel)
        confirmation.setProperty (Id::cancel, jam::Strings::fromView (text::Footer::cancel), nullptr);

    model->setChild (confirmation);
    model->state.setProperty (Id::mode, static_cast<int> (map::EditorMode::confirmation), nullptr);
}

void TITProcessor::setAlert (std::string_view title, std::string_view description)
{
    juce::ValueTree confirmation { jam::Format::toType (Id::confirmation),
                                   { { Id::command, 0 },
                                     { Id::mode, static_cast<int> (model->state.getProperty (Id::mode)) },
                                     { Id::title, jam::Strings::fromView (title) },
                                     { Id::description, jam::Strings::fromView (description) },
                                     { Id::yes, jam::Strings::fromView (text::Footer::ok) } } };

    model->setChild (confirmation);
    model->state.setProperty (Id::mode, static_cast<int> (map::EditorMode::confirmation), nullptr);
}

void TITProcessor::perform (juce::CommandID commandId)
{
    resetConfirmations();

    const auto effectiveId { getCommandId (commandId) };

    if (confirmations.contains (effectiveId))
        confirmations.get (effectiveId);
    else if (commands.contains (effectiveId))
        commands.get (effectiveId);
}

void TITProcessor::modalStateFinished (int returnValue)
{
    auto confirmation { model->state.getChildWithName (jam::Format::toType (Id::confirmation)) };

    if (confirmation.isValid())
    {
        const auto commandId { static_cast<juce::CommandID> (static_cast<int> (confirmation.getProperty (Id::command))) };
        const auto previousMode { static_cast<int> (confirmation.getProperty (Id::mode)) };

        model->state.removeChild (confirmation, nullptr);
        model->state.setProperty (Id::mode, previousMode, nullptr);

        if (confirmedCommands.contains (commandId))
            confirmedCommands.get (commandId, returnValue);
    }
}

void TITProcessor::systemRequestedQuit()
{
    if (static_cast<bool> (model->state.getProperty (Id::isRunning)))
    {
        model->state.setProperty (Id::message, jam::Strings::fromView (text::Footer::operationInProgress), nullptr);
    }
    else if (static_cast<bool> (model->state.getProperty (Id::isQuitConfirmActive)))
    {
        resetConfirmations();
        jam::TerminalAppProcessor::systemRequestedQuit();
    }
    else
    {
        model->state.setProperty (Id::isQuitConfirmActive, true, nullptr);
        startTimer (confirmTimerId, confirmTimeoutMs);
    }
}

void TITProcessor::resetConfirmations()
{
    stopTimer (confirmTimerId);
    model->state.setProperty (Id::isQuitConfirmActive, false, nullptr);
    model->state.setProperty (Id::isClearConfirmActive, false, nullptr);
    model->state.setProperty (Id::toastMessage, juce::String {}, nullptr);
}

void TITProcessor::timerCallback (int timerID)
{
    if (timerID == confirmTimerId)
        resetConfirmations();
    else if (timerID == autoUpdateTimerId)
        pollRemoteUpdate();
}

void TITProcessor::setPreferenceAutoUpdate()
{
    const auto isEnabled { static_cast<bool> (config->getPreference (Id::autoUpdate)) };
    config->setPreference (Id::autoUpdate, isEnabled ? Id::tokenFalse.toString() : Id::tokenTrue.toString());
}

void TITProcessor::setInterval (int delta)
{
    static constexpr int maxUpdateInterval { 60 };

    config->setPreference (Id::updateInterval,
                           juce::String { juce::jlimit (minUpdateInterval, maxUpdateInterval, static_cast<int> (config->getPreference (Id::updateInterval)) + delta) });
}

void TITProcessor::cancelMode()
{
    const auto mode { static_cast<int> (model->state.getProperty (Id::mode)) };

    static const auto modeCancels ([]
    {
        jam::Function::Map<int, jam::Function::pointerCapacity, void (TITProcessor&)> table;

        table.add (map::EditorMode::console, [] (int, TITProcessor& self)
        {
            if (static_cast<bool> (self.model->state.getProperty (Id::isRunning)))
            {
                self.git.cancel();
            }
            else
            {
                self.model->state.setProperty (Id::message, juce::String {}, nullptr);
                self.model->state.setProperty (Id::mode, static_cast<int> (map::EditorMode::startup), nullptr);
            }
        });

        auto cancelHistory = [] (int activeMode, TITProcessor& self)
        {
            const std::array<std::pair<bool, std::function<void()>>, 6> steps { {
                { static_cast<int> (self.model->state.getProperty (Id::activeModal, static_cast<int> (map::HistoryModal::none))) != map::HistoryModal::none,
                  [&self] { self.model->state.setProperty (Id::activeModal, static_cast<int> (map::HistoryModal::none), nullptr); } },
                { activeMode == map::EditorMode::search,
                  [&self] { self.model->state.setProperty (Id::mode, static_cast<int> (map::EditorMode::history), nullptr); } },
                { static_cast<bool> (self.model->state.getProperty (Id::isFilterLocked, false))
                      or self.model->state.getProperty (Id::fileHistoryPath).toString().isNotEmpty(),
                  [&self]
                  {
                      self.model->state.setProperty (Id::isFilterLocked, false, nullptr);
                      self.model->state.setProperty (Id::filterText, juce::String {}, nullptr);
                      self.model->state.setProperty (Id::fileHistoryPath, juce::String {}, nullptr);
                      self.model->state.setProperty (Id::source, jam::Format::toType (Id::history).toString(), nullptr);
                  } },
                { static_cast<bool> (self.model->state.getProperty (Id::isCompareMode, false)),
                  [&self]
                  {
                      self.model->state.setProperty (Id::isCompareMode, false, nullptr);
                      self.model->state.setProperty (Id::compareTarget, juce::String {}, nullptr);
                      self.model->state.setProperty (Id::source, jam::Format::toType (Id::history).toString(), nullptr);
                  } },
                { static_cast<bool> (self.model->state.getProperty (Id::isZoomed, false)),
                  [&self] { self.model->state.setProperty (Id::isZoomed, false, nullptr); } },
                { static_cast<int> (self.model->state.getProperty (Id::historyState, static_cast<int> (map::HistoryState::browse))) == map::HistoryState::inspect,
                  [&self]
                  {
                      self.model->state.setProperty (Id::historyState, static_cast<int> (map::HistoryState::browse), nullptr);
                      self.model->state.setProperty (Id::focusedPane, static_cast<int> (map::Pane::files), nullptr);
                  } },
            } };

            for (const auto& [isActive, action] : steps)
            {
                if (isActive)
                {
                    action();
                    return;
                }
            }

            self.model->state.setProperty (Id::message, juce::String {}, nullptr);
            self.model->state.setProperty (Id::mode, static_cast<int> (map::EditorMode::startup), nullptr);
        };

        table.add (map::EditorMode::history, cancelHistory);
        table.add (map::EditorMode::search, cancelHistory);

        table.add (map::EditorMode::conflictResolve, [] (int, TITProcessor& self)
        {
            self.runGit (TITGitProcessor::getConflictAbortLines (self.getGitTree()));
        });

        table.add (map::EditorMode::setupWizard, [] (int, TITProcessor& self)
        {
            self.model->state.setProperty (Id::message, juce::String {}, nullptr);

            if (static_cast<int> (self.model->state.getProperty (Id::setupStep, static_cast<int> (map::SetupStep::welcome))) == map::SetupStep::error)
            {
                self.model->state.setProperty (Id::setupStep, static_cast<int> (map::SetupStep::email), nullptr);
                self.model->state.setProperty (Id::mode, static_cast<int> (map::EditorMode::email), nullptr);
            }
        });

        return table;
    }());

    if (modeCancels.contains (mode))
    {
        modeCancels.get (mode, *this);
    }
    else
    {
        static const jam::HashMap<int, int> backModes {
            { map::EditorMode::menuPreferences, map::EditorMode::menuConfig },
            { map::EditorMode::menuConfig, map::EditorMode::startup },
            { map::EditorMode::menuInitializeLocation, map::EditorMode::startup },
            { map::EditorMode::menuCloneLocation, map::EditorMode::startup },
            { map::EditorMode::input, map::EditorMode::startup },
            { map::EditorMode::branchPicker, map::EditorMode::menuConfig },
            { map::EditorMode::branchName, map::EditorMode::branchPicker },
            { map::EditorMode::rebaseList, map::EditorMode::history },
            { map::EditorMode::rebaseReword, map::EditorMode::rebaseList },
            { map::EditorMode::email, map::EditorMode::setupWizard },
            { map::EditorMode::initialBranchName, map::EditorMode::startup },
            { map::EditorMode::repositoryName, map::EditorMode::startup },
            { map::EditorMode::repositoryUrl, map::EditorMode::startup },
            { map::EditorMode::remoteUrl, map::EditorMode::startup },
        };

        model->state.setProperty (Id::message, juce::String {}, nullptr);

        if (mode == map::EditorMode::email)
            model->state.setProperty (Id::setupStep, static_cast<int> (map::SetupStep::welcome), nullptr);

        if (mode == map::EditorMode::branchPicker and static_cast<bool> (getGitTree().getProperty (Id::isDetached)))
            model->state.setProperty (Id::mode, static_cast<int> (map::EditorMode::startup), nullptr);
        else if (backModes.contains (mode))
            model->state.setProperty (Id::mode, backModes.at (mode), nullptr);
    }
}
void TITProcessor::registerCommands()
{
    registerModeCommands();
    registerConfirmations();
    registerConfirmedCommands();
    registerHistoryCommands();
    registerBranchCommands();
    registerConflictCommands();
    registerRebaseCommands();
    registerSetupCommands();
}

void TITProcessor::registerModeCommands()
{
    static constexpr int intervalStep { 1 };
    static constexpr int intervalLargeStep { 10 };
    static const jam::HashMap<juce::CommandID, int> modeCommands {
        { map::CommandId::config, map::EditorMode::menuConfig },
        { map::CommandId::preferences, map::EditorMode::menuPreferences },
        { map::CommandId::init, map::EditorMode::menuInitializeLocation },
        { map::CommandId::clone, map::EditorMode::menuCloneLocation },
        { map::CommandId::commit, map::EditorMode::input },
        { map::CommandId::commitPush, map::EditorMode::input },
        { map::CommandId::history, map::EditorMode::history },
        { map::CommandId::addRemote, map::EditorMode::remoteUrl },
        { map::CommandId::switchRemote, map::EditorMode::remoteUrl },
        { map::CommandId::initHere, map::EditorMode::initialBranchName },
        { map::CommandId::initSubdir, map::EditorMode::repositoryName },
        { map::CommandId::cloneHere, map::EditorMode::repositoryUrl },
        { map::CommandId::cloneSubdir, map::EditorMode::repositoryName },
    };

    auto onMode = [this] (juce::CommandID id)
    {
        const auto targetMode { modeCommands.at (id) };

        model->state.setProperty (Id::command, static_cast<int> (id), nullptr);
        model->state.setProperty (Id::text,
                                  targetMode == map::EditorMode::initialBranchName ? juce::String { text::Repository::defaultBranch } : juce::String {},
                                  nullptr);
        model->state.setProperty (Id::remoteUrl, juce::String {}, nullptr);
        model->state.setProperty (Id::mode, targetMode, nullptr);
    };

    for (const auto& [id, targetMode] : modeCommands)
        commands.add (id, onMode);

    commands.add (map::CommandId::cancel, [this] (juce::CommandID) { cancelMode(); });
    commands.add (map::CommandId::preferencesAutoUpdate, [this] (juce::CommandID) { setPreferenceAutoUpdate(); });
    commands.add (map::CommandId::preferencesIncrement, [this] (juce::CommandID) { setInterval (intervalStep); });
    commands.add (map::CommandId::preferencesDecrement, [this] (juce::CommandID) { setInterval (-intervalStep); });
    commands.add (map::CommandId::preferencesIncrementTen, [this] (juce::CommandID) { setInterval (intervalLargeStep); });
    commands.add (map::CommandId::preferencesDecrementTen, [this] (juce::CommandID) { setInterval (-intervalLargeStep); });

    commands.add (map::CommandId::viewChanges, [this] (juce::CommandID)
    {
        git.readChanges();
        model->state.setProperty (Id::mode, static_cast<int> (map::EditorMode::history), nullptr);
    });

    commands.add (map::CommandId::incomingOutgoing, [this] (juce::CommandID)
    {
        git.readIncomingOutgoing (TITGitProcessor::getUpstream (getGitTree()));
        model->state.setProperty (Id::mode, static_cast<int> (map::EditorMode::history), nullptr);
    });

    commands.add (map::CommandId::branchPicker, [this] (juce::CommandID)
    {
        git.readBranches();
        model->state.setProperty (Id::mode, static_cast<int> (map::EditorMode::branchPicker), nullptr);
    });
    commands.add (map::CommandId::push, [this] (juce::CommandID) { runGit ({ TITGitProcessor::getPushLine (getGitTree()) }, {}); });
    commands.add (map::CommandId::pushAutoSync, [this] (juce::CommandID) { runGit ({ text::Git::pullMerge, TITGitProcessor::getPushLine (getGitTree()) }, {}); });
    commands.add (map::CommandId::finalizeMerge, [this] (juce::CommandID) { runGit ({ text::Git::commitNoEdit }, {}); });
    commands.add (map::CommandId::abortMerge, [this] (juce::CommandID) { runGit (TITGitProcessor::getMergeAbortLines (getGitTree()), {}); });
    commands.add (map::CommandId::rebaseContinue, [this] (juce::CommandID) { runGit ({ text::Git::rebaseContinue }, {}); });
    commands.add (map::CommandId::rebaseAbort, [this] (juce::CommandID) { runGit ({ text::Git::rebaseAbort }, {}); });
    commands.add (map::CommandId::dirtyContinue, [this] (juce::CommandID) { runGit (TITGitProcessor::getStashLines (getGitTree()), {}); });
    commands.add (map::CommandId::dirtyAbort, [this] (juce::CommandID) { runGit (TITGitProcessor::getDirtyAbortLines (getGitTree()), {}); });

    commands.add (map::CommandId::historyZoom, [this] (juce::CommandID)
    {
        model->state.setProperty (Id::isZoomed, not static_cast<bool> (model->state.getProperty (Id::isZoomed, false)), nullptr);
    });
    commands.add (map::CommandId::historyToggleFullFile, [this] (juce::CommandID)
    {
        model->state.setProperty (Id::isFullFileMode, not static_cast<bool> (model->state.getProperty (Id::isFullFileMode, false)), nullptr);
    });
    commands.add (map::CommandId::historyToggleSplitDiff, [this] (juce::CommandID)
    {
        model->state.setProperty (Id::isSplitDiff, not static_cast<bool> (model->state.getProperty (Id::isSplitDiff)), nullptr);
    });
    commands.add (map::CommandId::historyToggleWhitespace, [this] (juce::CommandID)
    {
        model->state.setProperty (Id::isIgnoreWhitespace, not static_cast<bool> (model->state.getProperty (Id::isIgnoreWhitespace, false)), nullptr);
    });
    commands.add (map::CommandId::historyCommitDetails, [this] (juce::CommandID)
    {
        const auto current { static_cast<int> (model->state.getProperty (Id::activeModal, static_cast<int> (map::HistoryModal::none))) };
        const auto next { current == map::HistoryModal::commitInspect ? map::HistoryModal::none : map::HistoryModal::commitInspect };

        model->state.setProperty (Id::activeModal, static_cast<int> (next), nullptr);
    });
    commands.add (map::CommandId::historyHelp, [this] (juce::CommandID)
    {
        const auto current { static_cast<int> (model->state.getProperty (Id::activeModal, static_cast<int> (map::HistoryModal::none))) };
        const auto next { current == map::HistoryModal::help ? map::HistoryModal::none : map::HistoryModal::help };

        model->state.setProperty (Id::activeModal, static_cast<int> (next), nullptr);
    });
}

void TITProcessor::registerConfirmations()
{
    static const jam::HashMap<juce::CommandID, int> staticConfirmations {
        { map::CommandId::forcePush, map::Confirmation::forcePush },
        { map::CommandId::replaceLocal, map::Confirmation::hardReset },
        { map::CommandId::pullRebase, map::Confirmation::pullRebase },
        { map::CommandId::removeRemote, map::Confirmation::removeRemote },
    };

    auto onStaticConfirmation = [this] (juce::CommandID id) { setConfirmation (id, staticConfirmations.at (id)); };

    for (const auto& [id, dialog] : staticConfirmations)
        confirmations.add (id, onStaticConfirmation);

    confirmations.add (map::CommandId::dirtyPullMerge, [this] (juce::CommandID id)
    {
        setConfirmation (id, map::Confirmation::dirtyPull, {}, {}, true);
    });

    confirmations.add (map::CommandId::pullMerge, [this] (juce::CommandID id)
    {
        const auto isDiverged { static_cast<int> (getGitTree().getProperty (Id::timeline)) == map::Timeline::diverged };
        setConfirmation (id, isDiverged ? map::Confirmation::pullMergeDiverged : map::Confirmation::pullMerge);
    });

    confirmations.add (map::CommandId::resetDiscardChanges, [this] (juce::CommandID id)
    {
        const auto gitTree { getGitTree() };
        const auto hasRemoteChoice { static_cast<int> (gitTree.getProperty (Id::operation)) == map::Operation::normal
                                     and static_cast<int> (gitTree.getProperty (Id::remote)) == map::Remote::hasRemote };

        setConfirmation (id, hasRemoteChoice ? map::Confirmation::discardChangesRemoteChoice : map::Confirmation::discardChangesLocal,
                         {}, {}, hasRemoteChoice);
    });

    confirmations.add (map::CommandId::timeTravelReturn, [this] (juce::CommandID id)
    {
        const auto gitTree { getGitTree() };
        const auto branch { gitTree.getProperty (Id::originalBranch).toString() };
        const auto isDirty { static_cast<int> (gitTree.getProperty (Id::workingTree)) == map::WorkingTree::dirty };
        const auto isTit { static_cast<bool> (gitTree.getProperty (Id::isTitTimeTravel)) };
        const auto dialog { isDirty ? (isTit ? map::Confirmation::timeTravelReturnDirty : map::Confirmation::timeTravelReturnDirtyStash)
                                    : map::Confirmation::timeTravelReturn };

        setConfirmation (id, dialog, { jam::Strings::getView (branch) }, {}, isDirty);
    });

    confirmations.add (map::CommandId::unpin, [this] (juce::CommandID id)
    {
        const auto gitTree { getGitTree() };
        const auto isDirty { static_cast<int> (gitTree.getProperty (Id::workingTree)) == map::WorkingTree::dirty };

        if (isDirty)
        {
            setConfirmation (id, map::Confirmation::unpinDirty, {}, {}, true);
        }
        else
        {
            const auto branch { gitTree.getProperty (Id::originalBranch).toString() };
            const auto hash { TITGitProcessor::getShortHash (gitTree.getProperty (Id::pinOriginalHead).toString()) };

            setConfirmation (id, map::Confirmation::unpin, {}, { jam::Strings::getView (branch), jam::Strings::getView (hash) });
        }
    });
}

void TITProcessor::registerConfirmedCommands()
{
    static constexpr int primaryResult { 1 };
    static constexpr int secondaryResult { 2 };

    confirmedCommands.add (map::CommandId::forcePush, [this] (juce::CommandID, int result)
    {
        if (result == primaryResult)
            runGit ({ TITGitProcessor::getForcePushLine (getGitTree()) }, {});
    });

    confirmedCommands.add (map::CommandId::replaceLocal, [this] (juce::CommandID, int result)
    {
        if (result == primaryResult)
            runGit (TITGitProcessor::getReplaceLocalLines (getGitTree()), {});
    });

    confirmedCommands.add (map::CommandId::pullMerge, [this] (juce::CommandID, int result)
    {
        if (result == primaryResult)
            runGit ({ text::Git::pullMerge }, {});
    });

    confirmedCommands.add (map::CommandId::pullRebase, [this] (juce::CommandID, int result)
    {
        if (result == primaryResult)
            runGit ({ text::Git::pullRebase }, {});
    });

    confirmedCommands.add (map::CommandId::dirtyPullMerge, [this] (juce::CommandID, int result)
    {
        const auto gitTree { getGitTree() };

        if (result == primaryResult)
        {
            runGit (TITGitProcessor::getDirtyLines ({ text::Git::pullMerge }), TITGitProcessor::getDirtyMarkerLines (gitTree));
        }
        else if (result == secondaryResult)
        {
            auto lines { TITGitProcessor::getDiscardLines (gitTree, {}) };
            lines.add (text::Git::pullMerge);
            runGit (lines, {});
        }
    });

    confirmedCommands.add (map::CommandId::resetDiscardChanges, [this] (juce::CommandID, int result)
    {
        const auto gitTree { getGitTree() };

        if (result == primaryResult)
            runGit (TITGitProcessor::getDiscardLines (gitTree, {}), {});
        else if (result == secondaryResult)
            runGit (TITGitProcessor::getReplaceLocalLines (gitTree), {});
    });

    confirmedCommands.add (map::CommandId::removeRemote, [this] (juce::CommandID, int result)
    {
        if (result == primaryResult)
            runGit ({ text::Git::removeOrigin }, {});
    });

    confirmedCommands.add (map::CommandId::timeTravelReturn, [this] (juce::CommandID, int result)
    {
        const auto gitTree { getGitTree() };
        const auto branch { gitTree.getProperty (Id::originalBranch).toString() };
        const auto isDirty { static_cast<int> (gitTree.getProperty (Id::workingTree)) == map::WorkingTree::dirty };
        const auto isTit { static_cast<bool> (gitTree.getProperty (Id::isTitTimeTravel)) };

        if (result == primaryResult)
        {
            runGit (isDirty and isTit ? TITGitProcessor::getReturnMergeLines (gitTree, branch)
                                       : TITGitProcessor::getReturnLines (gitTree, branch),
                     {});
        }
        else if (result == secondaryResult)
        {
            auto lines { TITGitProcessor::getDiscardLines (gitTree, {}) };
            lines.addArray (TITGitProcessor::getReturnLines (gitTree, branch));
            runGit (lines, {});
        }
    });

    confirmedCommands.add (map::CommandId::unpin, [this] (juce::CommandID, int result)
    {
        const auto gitTree { getGitTree() };
        const auto resetLines { TITGitProcessor::getResetLines (gitTree, TITGitProcessor::getLine ({ text::Git::resetHard, gitTree.getProperty (Id::pinOriginalHead).toString() })) };
        const auto isDirty { static_cast<int> (gitTree.getProperty (Id::workingTree)) == map::WorkingTree::dirty };

        if (result == primaryResult)
            runGit (isDirty ? TITGitProcessor::getDirtyLines (resetLines) : resetLines,
                     isDirty ? TITGitProcessor::getDirtyMarkerLines (gitTree) : juce::StringArray {});
        else if (result == secondaryResult)
            runGit (resetLines, {});
    });
}

void TITProcessor::registerEvents()
{
    events.add (Id::numShellExits, [this] (const juce::Identifier&, juce::ValueTree& tree)
    {
        if (tree.hasType (jam::Format::toType (Id::console)))
            git.setShellExit();
    });

    events.add (Id::numRecords, [this] (const juce::Identifier&, juce::ValueTree&) { git.setRecords(); });
    events.add (Id::directory, [this] (const juce::Identifier&, juce::ValueTree&) { setHeader(); });
    events.add (Id::isUpdating, [this] (const juce::Identifier&, juce::ValueTree&) { setHeader(); });
    events.add (Id::isCacheReady, [this] (const juce::Identifier&, juce::ValueTree&) { setMenu(); });

    auto onPreview = [this] (const juce::Identifier&, juce::ValueTree&)
    {
        const auto mode { static_cast<int> (model->state.getProperty (Id::mode)) };

        if ((mode == map::EditorMode::history or mode == map::EditorMode::search)
            and static_cast<int> (model->state.getProperty (Id::historyState, static_cast<int> (map::HistoryState::browse))) == map::HistoryState::inspect)
            requestFilePreview();
    };

    for (const auto& property : { Id::viewerWidth, Id::isFullFileMode, Id::isSplitDiff, Id::isIgnoreWhitespace, Id::isCompareMode })
        events.add (property, onPreview);

    events.add (Id::selectedIndex, [this] (const juce::Identifier&, juce::ValueTree& tree)
    {
        const auto mode { static_cast<int> (model->state.getProperty (Id::mode)) };

        if (mode == map::EditorMode::branchPicker)
            setFooter();

        if (mode == map::EditorMode::conflictResolve and tree.hasType (jam::Format::toType (Id::conflict)))
        {
            readSelectedConflictVersions();
            setFooter();
        }

        if (mode == map::EditorMode::history or mode == map::EditorMode::search)
        {
            if (tree.hasType (jam::Format::toType (Id::history)) or tree.hasType (jam::Format::toType (Id::reading)))
                readSelectedCommitFiles();

            if (static_cast<int> (model->state.getProperty (Id::historyState, static_cast<int> (map::HistoryState::browse))) == map::HistoryState::inspect
                and (tree.hasType (jam::Format::toType (Id::commit)) or tree.hasType (jam::Format::toType (Id::allFiles))))
                requestFilePreview();
        }
    });

    events.add (Id::clipboardText, [this] (const juce::Identifier&, juce::ValueTree&)
    {
        const auto text { model->state.getProperty (Id::clipboardText).toString() };

        if (text.isNotEmpty())
        {
            model->state.setProperty (Id::clipboardText, juce::String {}, nullptr);
            copyToClipboardWithToast (text);
        }
    });

    events.add (Id::mode, [this] (const juce::Identifier&, juce::ValueTree&)
    {
        const auto mode { static_cast<int> (model->state.getProperty (Id::mode)) };

        if (mode == map::EditorMode::startup)
            setModeFromOperation();

        if (mode == map::EditorMode::history)
            readSelectedCommitFiles();

        if (mode == map::EditorMode::conflictResolve)
            git.readConflicts (getConflictLabels());

        setFooter();
        setMenu();
    });

    events.add (Id::isRunning, [this] (const juce::Identifier&, juce::ValueTree&)
    {
        const auto isRunning { static_cast<bool> (model->state.getProperty (Id::isRunning)) };
        const auto mode { static_cast<int> (model->state.getProperty (Id::mode)) };
        const auto step { static_cast<int> (model->state.getProperty (Id::setupStep, static_cast<int> (map::SetupStep::welcome))) };

        if (not isRunning and mode == map::EditorMode::setupWizard and step == map::SetupStep::generate)
        {
            if (static_cast<int> (model->state.getProperty (Id::exitCode, 0)) == 0)
            {
                TITGitProcessor::addSshConfig();
                const auto publicKey { TITGitProcessor::getPublicKey() };
                model->state.setProperty (Id::publicKey, publicKey, nullptr);
                juce::SystemClipboard::copyTextToClipboard (publicKey);
                model->state.setProperty (Id::setupStep, static_cast<int> (map::SetupStep::displayKey), nullptr);
            }
            {
                model->state.setProperty (Id::setupStep, static_cast<int> (map::SetupStep::error), nullptr);
            }
        }

        setFooter();
    });

    auto onFooter = [this] (const juce::Identifier&, juce::ValueTree&) { setFooter(); };

    for (const auto& property : { Id::isQuitConfirmActive, Id::isClearConfirmActive, Id::message, Id::toastMessage,
                                  Id::focusedPane, Id::isRemoteReachable, Id::text, Id::remoteUrl })
        events.add (property, onFooter);
    events.add (Id::historyState, [this] (const juce::Identifier&, juce::ValueTree&)
    {
        setFooter();

        if (static_cast<int> (model->state.getProperty (Id::historyState, static_cast<int> (map::HistoryState::browse))) == map::HistoryState::inspect)
            requestFilePreview();
    });
}

void TITProcessor::setHeader()
{
    if (auto headerTree { model->state.getChildWithName (jam::Format::toType (Id::header)) }; headerTree.isValid())
    {
        const auto gitTree { model->state.getChildWithName (jam::Format::toType (Id::git)) };
        const auto isUpdating { static_cast<bool> (model->state.getProperty (Id::isUpdating)) };
        const auto isRepo { static_cast<int> (gitTree.getProperty (Id::operation)) != map::Operation::notRepo };
        const auto isDirty { static_cast<int> (gitTree.getProperty (Id::workingTree)) == map::WorkingTree::dirty };
        const auto space { juce::String::charToString (Chars::space) };
        const auto indentCells { jam::StyleManager::getInstance()->getMetrics<int> (jam::CssDocument::getSheetType (files::styleSheet), Id::descriptionIndent) };
        const auto indent { juce::String::repeatedString (space, indentCells) };
        setHeaderRow (headerTree, Id::directory,
                      juce::String::fromUTF8 (text::Header::directoryMark) + space + model->state.getProperty (Id::directory).toString(),
                      getOperationText (gitTree));
        setHeaderRow (headerTree, Id::remote, getRemoteText (gitTree), getBranchText (gitTree));

        if (isRepo)
        {
            const auto lfs { getLfsText (gitTree) };
            const auto rightVersion { (lfs.isNotEmpty() ? lfs + space + space : juce::String {}) + juce::String::fromUTF8 (ProjectInfo::versionString) };

            setHeaderRow (headerTree, Id::workingTree,
                          isUpdating ? juce::String::fromUTF8 (text::Header::syncing) : getWorkingTreeText (gitTree),
                          rightVersion);
            setHeaderRow (headerTree, Id::workingTreeDescription,
                          indent + juce::String::fromUTF8 (isUpdating ? text::Header::checkingLocalState : (isDirty ? text::Header::dirtyDescription : text::Header::cleanDescription)),
                          {});
            setHeaderRow (headerTree, Id::timeline,
                          isUpdating ? juce::String::fromUTF8 (text::Header::syncing) : getTimelineText (gitTree),
                          {});
            setHeaderRow (headerTree, Id::timelineDescription,
                          indent + (isUpdating ? juce::String::fromUTF8 (text::Header::fetchingRemoteUpdates) : getTimelineDescription (gitTree)),
                          {});
        }
        else
        {
            setHeaderRow (headerTree, Id::workingTree, {}, juce::String::fromUTF8 (ProjectInfo::versionString));
        }
    }
}

void TITProcessor::setFooter()
{
    const auto gitTree { getGitTree() };
    auto text { jam::Strings::fromView (getFooterHint (model->state)) };

    if (static_cast<bool> (gitTree.getProperty (Id::isUsingLfs)) and not static_cast<bool> (gitTree.getProperty (Id::isLfsBinaryAvailable)))
        text = jam::Strings::fromView (text::Footer::lfsMissing);

    if (not static_cast<bool> (model->state.getProperty (Id::isRemoteReachable)))
        text = jam::Strings::fromView (text::Footer::remoteUnreachable);

    if (const auto message { model->state.getProperty (Id::message).toString() }; message.isNotEmpty())
        text = message;

    if (const auto toast { model->state.getProperty (Id::toastMessage).toString() }; toast.isNotEmpty())
        text = toast;

    if (static_cast<bool> (model->state.getProperty (Id::isClearConfirmActive)))
        text = jam::Strings::fromView (text::Footer::clearConfirm);

    if (static_cast<bool> (model->state.getProperty (Id::isQuitConfirmActive)))
        text = jam::Strings::fromView (text::Footer::quitConfirm);

    if (model->state.getProperty (Id::footer).toString().compare (text) != 0)
        model->state.setProperty (Id::footer, text, nullptr);
}

void TITProcessor::setModeFromOperation()
{
    static constexpr std::array operationModes {
        map::EditorMode::menuNotRepo,
        map::EditorMode::menuNormal,
        map::EditorMode::menuMerging,
        map::EditorMode::conflictResolve,
        map::EditorMode::menuRebasing,
        map::EditorMode::menuTimeTraveling,
        map::EditorMode::menuDirtyOperation,
        map::EditorMode::menuNormal,
        map::EditorMode::menuPinned,
    };

    static const jam::HashMap<int, bool> operationMenus {
        { map::EditorMode::startup, true },
        { map::EditorMode::menuNotRepo, true },
        { map::EditorMode::menuNormal, true },
        { map::EditorMode::menuMerging, true },
        { map::EditorMode::menuRebasing, true },
        { map::EditorMode::menuTimeTraveling, true },
        { map::EditorMode::menuDirtyOperation, true },
        { map::EditorMode::menuPinned, true },
    };

    const auto mode { static_cast<int> (model->state.getProperty (Id::mode)) };
    const auto gitTree { getGitTree() };
    const auto gitEnv { static_cast<int> (gitTree.getProperty (Id::gitEnvironment, static_cast<int> (map::GitEnvironment::ready))) };

    if (gitEnv != map::GitEnvironment::ready and operationMenus.contains (mode))
    {
        const auto step { gitEnv == map::GitEnvironment::needsSetup ? map::SetupStep::welcome : map::SetupStep::prerequisites };
        model->state.setProperty (Id::setupStep, static_cast<int> (step), nullptr);
        model->state.setProperty (Id::mode, static_cast<int> (map::EditorMode::setupWizard), nullptr);
    }
    else if (operationMenus.contains (mode))
    {
        const auto operation { static_cast<int> (gitTree.getProperty (Id::operation)) };
        model->state.setProperty (Id::mode, static_cast<int> (operationModes.at (static_cast<size_t> (operation))), nullptr);
    }
}

void TITProcessor::setMenu()
{
    const auto& menuDoc { *jam::ConfigDocument::getOrCreate (juce::Identifier { files::titMenu }) };
    const auto mode { static_cast<int> (model->state.getProperty (Id::mode)) };

    static const auto modeMenus ([]
    {
        jam::Function::Map<int, jam::Function::pointerCapacity, void (juce::ValueTree&, const jam::ConfigDocument&, const juce::ValueTree&)> map;

        map.add (map::EditorMode::menuNotRepo, [] (int, juce::ValueTree& menuTree, const jam::ConfigDocument& doc, const juce::ValueTree&)
        {
            addMenuItem (menuTree, doc, "init", map::CommandId::init);
            addMenuItem (menuTree, doc, "clone", map::CommandId::clone);
        });

        map.add (map::EditorMode::menuNormal, [] (int, juce::ValueTree& menuTree, const jam::ConfigDocument& doc, const juce::ValueTree& state)
        {
            addNormalMenuItems (menuTree, doc, state);
        });

        map.add (map::EditorMode::menuMerging, [] (int, juce::ValueTree& menuTree, const jam::ConfigDocument& doc, const juce::ValueTree&)
        {
            addMenuItem (menuTree, doc, "finalize merge", map::CommandId::finalizeMerge);
            addMenuItem (menuTree, doc, "abort merge", map::CommandId::abortMerge);
        });

        map.add (map::EditorMode::menuRebasing, [] (int, juce::ValueTree& menuTree, const jam::ConfigDocument& doc, const juce::ValueTree&)
        {
            addMenuItem (menuTree, doc, "rebase continue", map::CommandId::rebaseContinue);
            addMenuItem (menuTree, doc, "rebase abort", map::CommandId::rebaseAbort);
        });

        map.add (map::EditorMode::menuTimeTraveling, [] (int, juce::ValueTree& menuTree, const jam::ConfigDocument& doc, const juce::ValueTree& state)
        {
            const auto gitTree { state.getChildWithName (jam::Format::toType (Id::git)) };
            const auto isCacheReady { static_cast<bool> (state.getProperty (Id::isCacheReady)) };
            const auto branch { gitTree.getProperty (Id::originalBranch).toString() };
            const auto returnLabel { branch.isNotEmpty() ? formatText (text::Branch::returnToBranch, { jam::Strings::getView (branch) })
                                                         : std::string { text::Branch::returnToBranchFallback } };

            addMenuItem (menuTree, doc, isCacheReady ? "time travel history" : "history loading", map::CommandId::history, isCacheReady);
            addMenuItem (menuTree, doc, "time travel return", map::CommandId::timeTravelReturn, true, {}, returnLabel);
        });

        map.add (map::EditorMode::menuDirtyOperation, [] (int, juce::ValueTree& menuTree, const jam::ConfigDocument& doc, const juce::ValueTree&)
        {
            addMenuItem (menuTree, doc, "dirty continue", map::CommandId::dirtyContinue);
            addMenuItem (menuTree, doc, "dirty abort", map::CommandId::dirtyAbort);
        });

        map.add (map::EditorMode::menuPinned, [] (int, juce::ValueTree& menuTree, const jam::ConfigDocument& doc, const juce::ValueTree& state)
        {
            const auto gitTree { state.getChildWithName (jam::Format::toType (Id::git)) };
            const auto isDirty { static_cast<int> (gitTree.getProperty (Id::workingTree)) == map::WorkingTree::dirty };
            const auto isCacheReady { static_cast<bool> (state.getProperty (Id::isCacheReady)) };

            addMenuItem (menuTree, doc, isCacheReady ? "history" : "history loading", map::CommandId::history, isCacheReady);

            if (isDirty)
                addMenuItem (menuTree, doc, "reset discard changes", map::CommandId::resetDiscardChanges);

            addMenuItem (menuTree, doc, "unpin", map::CommandId::unpin);
        });

        map.add (map::EditorMode::menuConfig, [] (int, juce::ValueTree& menuTree, const jam::ConfigDocument& doc, const juce::ValueTree& state)
        {
            const auto hasRemote { static_cast<int> (state.getChildWithName (jam::Format::toType (Id::git)).getProperty (Id::remote)) == map::Remote::hasRemote };

            if (hasRemote)
            {
                addMenuItem (menuTree, doc, "switch remote", map::CommandId::switchRemote);
                addMenuItem (menuTree, doc, "remove remote", map::CommandId::removeRemote);
            }
            else
            {
                addMenuItem (menuTree, doc, "config add remote", map::CommandId::addRemote);
            }

            addMenuSeparator (menuTree);
            addMenuItem (menuTree, doc, "branch picker", map::CommandId::branchPicker);
            addMenuItem (menuTree, doc, "preferences", map::CommandId::preferences);
            addMenuSeparator (menuTree);
            addMenuItem (menuTree, doc, "cancel", map::CommandId::cancel);
        });

        map.add (map::EditorMode::menuPreferences, [] (int, juce::ValueTree& menuTree, const jam::ConfigDocument& doc, const juce::ValueTree& state)
        {
            const auto preferences { state.getChildWithName (jam::Format::toType (Id::preferences)) };
            const auto autoUpdate { static_cast<bool> (preferences.getProperty (jam::Format::toType (Id::autoUpdate))) ? std::string_view { text::Preferences::on }
                                                                                                                        : std::string_view { text::Preferences::off } };
            const auto intervalValue { preferences.getProperty (jam::Format::toType (Id::updateInterval)).toString() };
            const auto interval { formatText (text::Preferences::minutes, { jam::Strings::getView (intervalValue) }) };

            addMenuItem (menuTree, doc, "preferences auto update", map::CommandId::preferencesAutoUpdate, true, autoUpdate);
            addMenuItem (menuTree, doc, "preferences interval", map::CommandId::preferencesInterval, true, interval);
        });

        map.add (map::EditorMode::menuInitializeLocation, [] (int, juce::ValueTree& menuTree, const jam::ConfigDocument& doc, const juce::ValueTree&)
        {
            addMenuItem (menuTree, doc, "init here", map::CommandId::initHere);
            addMenuItem (menuTree, doc, "init subdir", map::CommandId::initSubdir);
        });

        map.add (map::EditorMode::menuCloneLocation, [] (int, juce::ValueTree& menuTree, const jam::ConfigDocument& doc, const juce::ValueTree&)
        {
            addMenuItem (menuTree, doc, "clone here", map::CommandId::cloneHere);
            addMenuItem (menuTree, doc, "clone subdir", map::CommandId::cloneSubdir);
        });

        return map;
    }());

    juce::ValueTree menuTree { jam::Format::toType (Id::menu) };

    if (modeMenus.contains (mode))
        modeMenus.get (mode, menuTree, menuDoc, model->state);

    for (auto item : menuTree)
        if (item.hasType (jam::Format::toType (Id::item)))
            item.setProperty (Id::shortcut, getShortcut (model->state, static_cast<int> (item.getProperty (Id::command))), nullptr);

    const auto previousMenu { model->state.getChildWithName (jam::Format::toType (Id::menu)) };
    const auto previousIndex { static_cast<int> (previousMenu.getProperty (Id::selectedIndex, 0)) };
    const auto selectedIndex { mode == map::EditorMode::menuPreferences and menuTree.getNumChildren() > 0
                                   ? juce::jlimit (0, menuTree.getNumChildren() - 1, previousIndex)
                                   : 0 };

    menuTree.setProperty (Id::selectedIndex, selectedIndex, nullptr);
    model->setChild (menuTree);
}

void TITProcessor::handleAsyncUpdate()
{
    setModeFromOperation();
    setHeader();
    setFooter();
    setMenu();
}

void TITProcessor::valueTreePropertyChanged (juce::ValueTree& tree, const juce::Identifier& property)
{
    if (events.contains (property))
        events.get (property, tree);
    else if (tree.hasType (jam::Format::toType (Id::git)))
        triggerAsyncUpdate();
    else if (tree.hasType (jam::Format::toType (Id::preferences)))
        setMenu();
}

void TITProcessor::valueTreeChildAdded (juce::ValueTree& parent, juce::ValueTree&)
{
    if (parent.hasType (jam::Format::toType (Id::header)))
        setHeader();
    else if (parent.hasType (jam::Format::toType (Id::conflict))
             and static_cast<int> (model->state.getProperty (Id::mode)) == map::EditorMode::conflictResolve)
        readSelectedConflictVersions();
}

jam::Registry::Getters& TITProcessor::getPatchGetters() noexcept
{
    return git.patch.userInterfaceGetters;
}

jam::Registry::Events& TITProcessor::getPatchEvents() noexcept
{
    return git.patch.chainEvents;
}

void TITProcessor::readSelectedCommitFiles()
{
    const auto commit { TITModel::getActiveCommit (model->state) };

    if (commit.isValid()
        and static_cast<int> (commit.getProperty (Id::isUnsaved, 0)) == 0
        and static_cast<int> (commit.getProperty (Id::isLoaded, 0)) == 0
        and commit.getNumChildren() == 0)
        git.readCommitFiles (commit.getProperty (Id::id).toString());
}

void TITProcessor::requestFilePreview()
{
    git.readFilePreview (jam::StyleManager::getInstance()->getMetrics<int> (jam::CssDocument::getSheetType (files::styleSheet), Id::minSplitDiffWidth));
}

void TITProcessor::copyToClipboardWithToast (const juce::String& value)
{
    juce::SystemClipboard::copyTextToClipboard (value);

    const auto preview { value.length() > toastPreviewLength ? value.substring (0, toastPreviewLength) + "..." : value };
    const auto toast { juce::String { text::Reading::copiedToast }.replaceFirstOccurrenceOf (text::Reading::hashPlaceholder, preview) };

    model->state.setProperty (Id::toastMessage, toast, nullptr);
    startTimer (confirmTimerId, confirmTimeoutMs);
}

void TITProcessor::registerHistoryCommands()
{
    inputCommands.add (map::CommandId::inputSubmit, [this] (juce::CommandID, const juce::String& value)
    {
        git.setCommitMessage (value);
        juce::StringArray lines { text::Git::addAll, text::Git::commitFile };

        if (static_cast<juce::CommandID> (static_cast<int> (model->state.getProperty (Id::command))) == map::CommandId::commitPush)
            lines.add (TITGitProcessor::getPushLine (getGitTree()));

        runGit (lines);
    });

    inputCommands.add (map::CommandId::remoteUrlSubmit, [this] (juce::CommandID, const juce::String& value)
    {
        const auto gitTree { getGitTree() };
        const auto pending { static_cast<juce::CommandID> (static_cast<int> (model->state.getProperty (Id::command))) };
        const auto remoteLine { pending == map::CommandId::switchRemote ? text::Git::remoteSetUrl : text::Git::remoteAdd };
        const auto hasHead { gitTree.getProperty (Id::headHash).toString().isNotEmpty() };

        runGit (TITGitProcessor::getRemoteLines (gitTree, remoteLine, value),
                hasHead ? juce::StringArray { TITGitProcessor::getPushLine (gitTree) } : juce::StringArray {});
    });

    inputCommands.add (map::CommandId::initialBranchNameSubmit, [this] (juce::CommandID, const juce::String& value)
    {
        const auto remoteUrl { model->state.getProperty (Id::remoteUrl).toString().trim() };

        git.setGitIgnore();
        runGit (TITGitProcessor::getInitLines (value, remoteUrl));
    });

    inputCommands.add (map::CommandId::repositoryNameSubmit, [this] (juce::CommandID, const juce::String& value)
    {
        const auto pending { static_cast<juce::CommandID> (static_cast<int> (model->state.getProperty (Id::command))) };
        const auto nextMode { pending == map::CommandId::cloneSubdir ? map::EditorMode::repositoryUrl : map::EditorMode::initialBranchName };

        git.setRepositoryDirectory (value);
        model->state.setProperty (Id::text,
                                  nextMode == map::EditorMode::initialBranchName ? juce::String { text::Repository::defaultBranch } : juce::String {},
                                  nullptr);
        model->state.setProperty (Id::remoteUrl, juce::String {}, nullptr);
        model->state.setProperty (Id::mode, static_cast<int> (nextMode), nullptr);
    });

    inputCommands.add (map::CommandId::repositoryUrlSubmit, [this] (juce::CommandID, const juce::String& value)
    {
        git.setCloneDirectory (value);
        runGit (TITGitProcessor::getCloneLines (value));
    });

    auto onFocusNext = [this] (juce::CommandID)
    {
        const auto mode { static_cast<int> (model->state.getProperty (Id::mode)) };
        const auto focused { static_cast<int> (model->state.getProperty (Id::focusedPane, static_cast<int> (map::Pane::records))) };

        if (mode == map::EditorMode::branchPicker)
        {
            model->state.setProperty (Id::focusedPane, static_cast<int> (focused == map::Pane::records ? map::Pane::text : map::Pane::records), nullptr);
        }
        else if (mode == map::EditorMode::conflictResolve)
        {
            static constexpr int numPanes { static_cast<int> (map::ConflictPane::theirs) + 1 };
            model->state.setProperty (Id::focusedPane, (focused + 1) % numPanes, nullptr);
        }
        else
        {
            const auto isInspect { static_cast<int> (model->state.getProperty (Id::historyState, static_cast<int> (map::HistoryState::browse))) == map::HistoryState::inspect };

            if (isInspect)
                model->state.setProperty (Id::focusedPane, static_cast<int> (focused == map::Pane::files ? map::Pane::text : map::Pane::files), nullptr);
            else
                model->state.setProperty (Id::focusedPane, static_cast<int> (focused == map::Pane::records ? map::Pane::files : map::Pane::records), nullptr);
        }
    };

    commands.add (map::CommandId::historyFocusNext, onFocusNext);
    commands.add (map::CommandId::historyTab, onFocusNext);
    commands.add (map::CommandId::searchHistory, [this] (juce::CommandID)
    {
        model->state.setProperty (Id::mode, static_cast<int> (map::EditorMode::search), nullptr);
    });

    commands.add (map::CommandId::searchSubmit, [this] (juce::CommandID)
    {
        const auto filterText { model->state.getProperty (Id::filterText).toString() };

        model->state.setProperty (Id::isFilterLocked, filterText.isNotEmpty(), nullptr);
        model->state.setProperty (Id::mode, static_cast<int> (map::EditorMode::history), nullptr);
    });
    commands.add (map::CommandId::historyToggleAllFiles, [this] (juce::CommandID)
    {
        const auto next { not static_cast<bool> (model->state.getProperty (Id::isAllFilesMode, false)) };

        model->state.setProperty (Id::isAllFilesMode, next, nullptr);

        if (next)
        {
            const auto commit { TITModel::getActiveCommit (model->state) };

            git.readAllFiles (commit.isValid() ? commit.getProperty (Id::id).toString() : juce::String {});
        }
    });

    commands.add (map::CommandId::historyToggleCompare, [this] (juce::CommandID)
    {
        const auto isCompare { static_cast<bool> (model->state.getProperty (Id::isCompareMode, false)) };
        const auto commit { TITModel::getActiveCommit (model->state) };

        if (isCompare)
        {
            model->state.setProperty (Id::isCompareMode, false, nullptr);
            model->state.setProperty (Id::compareTarget, juce::String {}, nullptr);
            model->state.setProperty (Id::source, jam::Format::toType (Id::history).toString(), nullptr);
        }
        else if (commit.isValid() and commit.getProperty (Id::id).toString().isNotEmpty())
        {
            const auto isDirty { static_cast<int> (getGitTree().getProperty (Id::workingTree)) == map::WorkingTree::dirty };
            const auto hash { commit.getProperty (Id::id).toString() };

            model->state.setProperty (Id::compareTarget, isDirty ? text::Reading::unsavedBadge : text::Git::headName, nullptr);
            model->state.setProperty (Id::isCompareMode, true, nullptr);
            model->state.setProperty (Id::source, jam::Format::toType (Id::reading).toString(), nullptr);
            git.readCompare (hash, isDirty);
        }
    });

    commands.add (map::CommandId::historyFileHistory, [this] (juce::CommandID)
    {
        const auto currentPath { model->state.getProperty (Id::fileHistoryPath).toString() };
        const auto file { TITModel::getActiveFile (model->state) };

        if (currentPath.isNotEmpty())
        {
            model->state.setProperty (Id::fileHistoryPath, juce::String {}, nullptr);
            model->state.setProperty (Id::source, jam::Format::toType (Id::history).toString(), nullptr);
        }
        else if (file.isValid() and file.getProperty (Id::id).toString().isNotEmpty())
        {
            const auto path { file.getProperty (Id::id).toString() };

            model->state.setProperty (Id::fileHistoryPath, path, nullptr);
            model->state.setProperty (Id::source, jam::Format::toType (Id::reading).toString(), nullptr);
            git.readFileHistory (path);
        }
    });

    commands.add (map::CommandId::copyHash, [this] (juce::CommandID)
    {
        const auto focused { static_cast<int> (model->state.getProperty (Id::focusedPane)) };
        const auto value { focused == map::Pane::records ? TITModel::getActiveCommit (model->state).getProperty (Id::shortHash).toString()
                                                         : TITModel::getActiveFile (model->state).getProperty (Id::id).toString() };

        if (value.isNotEmpty())
            copyToClipboardWithToast (value);
    });

    commands.add (map::CommandId::copyFullHash, [this] (juce::CommandID)
    {
        const auto focused { static_cast<int> (model->state.getProperty (Id::focusedPane)) };
        const auto commit { TITModel::getActiveCommit (model->state) };
        const auto value { focused == map::Pane::records ? commit.getProperty (Id::id).toString()
                                                         : commit.getProperty (Id::shortHash).toString() + ":" + TITModel::getActiveFile (model->state).getProperty (Id::id).toString() };

        if (value.isNotEmpty())
            copyToClipboardWithToast (value);
    });

    auto onNavigation = [this] (juce::CommandID id)
    {
        model->state.setProperty (Id::navigationCommand, static_cast<int> (id), nullptr);
        model->state.setProperty (Id::navigationSeq, static_cast<int> (model->state.getProperty (Id::navigationSeq, 0)) + 1, nullptr);
    };

    for (const auto id : { map::CommandId::historyShrinkLeft, map::CommandId::historyGrowLeft, map::CommandId::historyResetSplit,
                           map::CommandId::historyTop, map::CommandId::historyBottom,
                           map::CommandId::historyHalfPageDown, map::CommandId::historyHalfPageUp,
                           map::CommandId::historyNextHunk, map::CommandId::historyPrevHunk,
                           map::CommandId::historyNextMatch, map::CommandId::historyPrevMatch })
        commands.add (id, onNavigation);

    commands.add (map::CommandId::historyCopyCommit, [this] (juce::CommandID)
    {
        const auto commit { TITModel::getActiveCommit (model->state) };
        const auto subject { commit.getProperty (Id::subject).toString() };
        const auto body { commit.getProperty (Id::body).toString() };
        const auto fullMsg { body.isNotEmpty() ? subject + "\n\n" + body : subject };

        if (fullMsg.isNotEmpty())
            copyToClipboardWithToast (fullMsg);
    });
}
jam::Registry::Getters& TITProcessor::getVersionGetters (int index) noexcept
{
    return git.versions.at (static_cast<size_t> (juce::jlimit (0, TITGitProcessor::numVersions - 1, index))).userInterfaceGetters;
}

jam::Registry::Events& TITProcessor::getVersionEvents (int index) noexcept
{
    return git.versions.at (static_cast<size_t> (juce::jlimit (0, TITGitProcessor::numVersions - 1, index))).chainEvents;
}

juce::ValueTree TITProcessor::getSelectedBranch() const
{
    const auto branches { model->state.getChildWithName (jam::Format::toType (Id::branches)) };

    return branches.getChild (static_cast<int> (branches.getProperty (Id::selectedIndex, 0)));
}

juce::StringArray TITProcessor::getConflictLabels() const
{
    const auto gitTree { getGitTree() };
    const auto branch { gitTree.getProperty (Id::currentBranch).toString() };
    const auto mergeName { gitTree.getProperty (Id::mergeName).toString() };
    const auto isMerging { static_cast<bool> (gitTree.getProperty (Id::isMerging)) };
    const auto isRebasing { static_cast<bool> (gitTree.getProperty (Id::isRebasing)) };
    const auto hasStash { gitTree.getProperty (Id::titStash).toString().isNotEmpty() };

    if (isRebasing)
        return { text::Conflict::base, text::Conflict::ours, text::Conflict::theirs };

    if (hasStash)
        return { text::Conflict::base,
                 juce::String { text::Conflict::merged }.replaceFirstOccurrenceOf (text::Reading::hashPlaceholder, branch),
                 text::Conflict::stashed };

    const auto incoming { isMerging and mergeName.isNotEmpty() ? mergeName : branch };

    return { text::Conflict::base,
             juce::String { text::Conflict::current }.replaceFirstOccurrenceOf (text::Reading::hashPlaceholder, branch),
             juce::String { text::Conflict::incoming }.replaceFirstOccurrenceOf (text::Reading::hashPlaceholder, incoming) };
}

void TITProcessor::readSelectedConflictVersions()
{
    const auto conflict { model->state.getChildWithName (jam::Format::toType (Id::conflict)) };
    const auto file { conflict.getChild (static_cast<int> (conflict.getProperty (Id::selectedIndex, 0))) };

    if (file.isValid())
    {
        juce::StringArray patchLines;

        for (int index { 0 }; index < TITGitProcessor::numVersions; ++index)
            patchLines.add (file.getChild (index).getProperty (Id::patch).toString());

        git.readVersions (patchLines);
    }
}

void TITProcessor::registerBranchCommands()
{
    static constexpr int primaryResult { 1 };
    static constexpr int secondaryResult { 2 };

    commands.add (map::CommandId::branchPickerAdd, [this] (juce::CommandID)
    {
        model->state.setProperty (Id::text, juce::String {}, nullptr);
        model->state.setProperty (Id::mode, static_cast<int> (map::EditorMode::branchName), nullptr);
    });

    inputCommands.add (map::CommandId::newBranchNameSubmit, [this] (juce::CommandID, const juce::String& value)
    {
        const auto checkLine { TITGitProcessor::getLine ({ text::Git::checkBranchName, value.quoted() }) };
        const auto createLine { TITGitProcessor::getLine ({ text::Git::createBranch, value.quoted() }) };

        runGit ({ checkLine, createLine });
    });

    commands.add (map::CommandId::branchPickerEnter, [this] (juce::CommandID)
    {
        const auto branch { getSelectedBranch() };

        if (branch.isValid())
        {
            const auto name { branch.getProperty (Id::id).toString() };
            const auto gitTree { getGitTree() };

            if (static_cast<int> (branch.getProperty (Id::isCurrent, 0)) != 0)
            {
                model->state.setProperty (Id::mode, static_cast<int> (map::EditorMode::menuConfig), nullptr);
            }
            else if (static_cast<int> (gitTree.getProperty (Id::workingTree)) == map::WorkingTree::dirty)
            {
                setConfirmation (map::CommandId::branchPickerEnter, map::Confirmation::branchSwitchDirty,
                                 { jam::Strings::getView (name) }, {}, true);
            }
            else if (static_cast<bool> (gitTree.getProperty (Id::isDetached)))
            {
                runGit (TITGitProcessor::getReturnLines (gitTree, name));
            }
            else
            {
                runGit ({ TITGitProcessor::getLine ({ text::Git::switchBranch, name.quoted() }) });
            }
        }
    });

    confirmedCommands.add (map::CommandId::branchPickerEnter, [this] (juce::CommandID, int result)
    {
        const auto branch { getSelectedBranch() };

        if (branch.isValid())
        {
            const auto name { branch.getProperty (Id::id).toString() };
            const auto gitTree { getGitTree() };
            const auto switchLine { TITGitProcessor::getLine ({ text::Git::switchBranch, name.quoted() }) };

            if (result == primaryResult)
                runGit (TITGitProcessor::getDirtyLines ({ switchLine }), TITGitProcessor::getDirtyMarkerLines (gitTree));
            else if (result == secondaryResult)
                runGit (TITGitProcessor::getDiscardLines (gitTree, { switchLine }));
        }
    });

    commands.add (map::CommandId::branchPickerMerge, [this] (juce::CommandID)
    {
        const auto branch { getSelectedBranch() };

        if (branch.isValid() and static_cast<int> (branch.getProperty (Id::isCurrent, 0)) == 0)
        {
            const auto selected { branch.getProperty (Id::id).toString() };
            const auto gitTree { getGitTree() };
            const auto current { gitTree.getProperty (Id::currentBranch).toString() };
            const auto isDirty { static_cast<int> (gitTree.getProperty (Id::workingTree)) == map::WorkingTree::dirty };

            if (isDirty)
                setConfirmation (map::CommandId::branchPickerMerge, map::Confirmation::mergeBranchDirty, {}, {}, true);
            else
                setConfirmation (map::CommandId::branchPickerMerge, map::Confirmation::mergeBranch,
                                 {}, { jam::Strings::getView (selected), jam::Strings::getView (current) });
        }
    });

    confirmedCommands.add (map::CommandId::branchPickerMerge, [this] (juce::CommandID, int result)
    {
        const auto branch { getSelectedBranch() };

        if (branch.isValid())
        {
            const auto name { branch.getProperty (Id::id).toString() };
            const auto gitTree { getGitTree() };
            const auto mergeLine { TITGitProcessor::getLine ({ text::Git::merge, name.quoted() }) };
            const auto isDirty { static_cast<int> (gitTree.getProperty (Id::workingTree)) == map::WorkingTree::dirty };

            if (result == primaryResult)
                runGit (isDirty ? TITGitProcessor::getDirtyLines ({ mergeLine }) : juce::StringArray { mergeLine },
                        isDirty ? TITGitProcessor::getDirtyMarkerLines (gitTree) : juce::StringArray {});
            else if (result == secondaryResult and isDirty)
                runGit (TITGitProcessor::getDiscardLines (gitTree, { mergeLine }));
        }
    });

    commands.add (map::CommandId::branchPickerRebase, [this] (juce::CommandID)
    {
        const auto branch { getSelectedBranch() };

        if (branch.isValid() and static_cast<int> (branch.getProperty (Id::isCurrent, 0)) == 0)
        {
            if (static_cast<int> (branch.getProperty (Id::pushedCount, 0)) > 0)
            {
                model->state.setProperty (Id::message, jam::Strings::fromView (text::Footer::pushedCommits), nullptr);
            }
            else
            {
                const auto selected { branch.getProperty (Id::id).toString() };
                const auto gitTree { getGitTree() };
                const auto current { gitTree.getProperty (Id::currentBranch).toString() };
                const auto isDirty { static_cast<int> (gitTree.getProperty (Id::workingTree)) == map::WorkingTree::dirty };

                if (isDirty)
                    setConfirmation (map::CommandId::branchPickerRebase, map::Confirmation::rebaseBranchDirty, {}, {}, true);
                else
                    setConfirmation (map::CommandId::branchPickerRebase, map::Confirmation::rebaseBranch,
                                     {}, { jam::Strings::getView (current), jam::Strings::getView (selected) });
            }
        }
    });

    confirmedCommands.add (map::CommandId::branchPickerRebase, [this] (juce::CommandID, int result)
    {
        const auto branch { getSelectedBranch() };

        if (branch.isValid())
        {
            const auto name { branch.getProperty (Id::id).toString() };
            const auto gitTree { getGitTree() };
            const auto rebaseLine { TITGitProcessor::getLine ({ text::Git::rebase, name.quoted() }) };
            const auto isDirty { static_cast<int> (gitTree.getProperty (Id::workingTree)) == map::WorkingTree::dirty };

            if (result == primaryResult)
                runGit (isDirty ? TITGitProcessor::getDirtyLines ({ rebaseLine }) : juce::StringArray { rebaseLine },
                        isDirty ? TITGitProcessor::getDirtyMarkerLines (gitTree) : juce::StringArray {});
            else if (result == secondaryResult and isDirty)
                runGit (TITGitProcessor::getDiscardLines (gitTree, { rebaseLine }));
        }
    });

    commands.add (map::CommandId::branchPickerDelete, [this] (juce::CommandID)
    {
        const auto branch { getSelectedBranch() };

        if (branch.isValid() and static_cast<int> (branch.getProperty (Id::isCurrent, 0)) == 0)
        {
            const auto name { branch.getProperty (Id::id).toString() };
            setConfirmation (map::CommandId::branchPickerDelete, map::Confirmation::branchDelete,
                             { jam::Strings::getView (name) });
        }
    });

    confirmedCommands.add (map::CommandId::branchPickerDelete, [this] (juce::CommandID, int result)
    {
        const auto branch { getSelectedBranch() };

        if (result == primaryResult and branch.isValid())
        {
            const auto name { branch.getProperty (Id::id).toString() };
            runGit ({ TITGitProcessor::getLine ({ text::Git::deleteBranch, name.quoted() }) });
        }
    });
}

void TITProcessor::registerConflictCommands()
{
    commands.add (map::CommandId::conflictSpace, [this] (juce::CommandID)
    {
        const auto pane { static_cast<int> (model->state.getProperty (Id::focusedPane)) };

        if (pane != map::ConflictPane::files)
        {
            const auto conflict { model->state.getChildWithName (jam::Format::toType (Id::conflict)) };
            auto file { conflict.getChild (static_cast<int> (conflict.getProperty (Id::selectedIndex, 0))) };
            const auto versionIndex { juce::jlimit (0, TITGitProcessor::numVersions - 1, pane - map::ConflictPane::base) };

            if (file.isValid())
            {
                const auto label { file.getChild (versionIndex).getProperty (Id::value).toString().upToFirstOccurrenceOf (juce::String::charToString (Chars::newline), false, false) };
                const auto filePath { file.getProperty (Id::value).toString() };
                const auto toast { juce::String::fromUTF8 (text::Footer::marked)
                                       .replaceFirstOccurrenceOf (text::Reading::hashPlaceholder, filePath)
                                       .replaceFirstOccurrenceOf (text::Reading::hashPlaceholder, label) };

                file.setProperty (Id::selectedIndex, versionIndex, nullptr);
                file.setProperty (Id::attribute, label, nullptr);
                model->state.setProperty (Id::toastMessage, toast, nullptr);
                startTimer (confirmTimerId, confirmTimeoutMs);
            }
        }
    });

    commands.add (map::CommandId::conflictEnter, [this] (juce::CommandID)
    {
        const auto conflict { model->state.getChildWithName (jam::Format::toType (Id::conflict)) };
        const auto allMarked { conflict.getNumChildren() > 0
                               and std::all_of (conflict.begin(), conflict.end(), [] (const juce::ValueTree& file)
                               {
                                   return static_cast<int> (file.getProperty (Id::selectedIndex, TITGitProcessor::noVersion)) != TITGitProcessor::noVersion;
                               }) };

        if (not allMarked)
            model->state.setProperty (Id::message, juce::String::fromUTF8 (text::Footer::conflictMarkAll), nullptr);
        else
            runGit (TITGitProcessor::getConflictLines (getGitTree(), conflict));
    });
}

void TITProcessor::registerRebaseCommands()
{
    static constexpr int primaryResult { 1 };

    commands.add (map::CommandId::rebaseInteractive, [this] (juce::CommandID)
    {
        const auto gitTree { getGitTree() };
        const auto isPinned { static_cast<int> (gitTree.getProperty (Id::operation)) == map::Operation::pinned };
        const auto isDirty { static_cast<int> (gitTree.getProperty (Id::workingTree)) == map::WorkingTree::dirty };
        const auto hasUpstream { static_cast<bool> (gitTree.getProperty (Id::hasUpstream)) };
        const auto ahead { static_cast<int> (gitTree.getProperty (Id::commitsAhead, 0)) };

        if (not isPinned)
        {
            if (isDirty)
            {
                model->state.setProperty (Id::message, jam::Strings::fromView (text::Footer::commitFirst), nullptr);
            }
            else if (hasUpstream and ahead <= 0)
            {
                model->state.setProperty (Id::message, jam::Strings::fromView (text::Footer::noUnpushedCommits), nullptr);
            }
            else
            {
                git.readRebase (TITGitProcessor::getRebaseRange (gitTree));
                model->state.setProperty (Id::mode, static_cast<int> (map::EditorMode::rebaseList), nullptr);
            }
        }
    });

    commands.add (map::CommandId::rebaseSquash, [this] (juce::CommandID) { git.setRebaseAction (text::Rebase::squash); });
    commands.add (map::CommandId::rebaseFixup, [this] (juce::CommandID) { git.setRebaseAction (text::Rebase::fixup); });
    commands.add (map::CommandId::rebaseDrop, [this] (juce::CommandID) { git.setRebaseAction (text::Rebase::drop); });
    commands.add (map::CommandId::rebaseMoveDown, [this] (juce::CommandID) { git.moveRebaseCommit (1); });
    commands.add (map::CommandId::rebaseMoveUp, [this] (juce::CommandID) { git.moveRebaseCommit (-1); });

    commands.add (map::CommandId::rebaseReword, [this] (juce::CommandID)
    {
        const auto rebase { model->state.getChildWithName (jam::Format::toType (Id::rebase)) };

        if (rebase.getNumChildren() > 0)
        {
            const auto existingText { rebase.getChild (static_cast<int> (rebase.getProperty (Id::selectedIndex, 0))).getProperty (Id::text).toString() };
            model->state.setProperty (Id::text, existingText, nullptr);
            model->state.setProperty (Id::mode, static_cast<int> (map::EditorMode::rebaseReword), nullptr);
        }
    });

    inputCommands.add (map::CommandId::rewordSubmit, [this] (juce::CommandID, const juce::String& value)
    {
        git.setRebaseMessage (value);
        model->state.setProperty (Id::mode, static_cast<int> (map::EditorMode::rebaseList), nullptr);
    });

    commands.add (map::CommandId::rebaseApply, [this] (juce::CommandID)
    {
        const auto count { model->state.getChildWithName (jam::Format::toType (Id::rebase)).getNumChildren() };

        if (count > 0)
        {
            const auto countText { juce::String { count } };
            setConfirmation (map::CommandId::rebaseApply, map::Confirmation::rebaseInteractive,
                             {}, { jam::Strings::getView (countText) });
        }
    });

    confirmedCommands.add (map::CommandId::rebaseApply, [this] (juce::CommandID, int result)
    {
        if (result == primaryResult)
        {
            git.setRebaseFiles();
            runGit ({ TITGitProcessor::getRebaseLine (getGitTree()) });
        }
    });
}

void TITProcessor::registerSetupCommands()
{
    commands.add (map::CommandId::setupWizardEnter, [this] (juce::CommandID)
    {
        const auto step { static_cast<int> (model->state.getProperty (Id::setupStep, static_cast<int> (map::SetupStep::welcome))) };
        const auto env { static_cast<int> (getGitTree().getProperty (Id::gitEnvironment, static_cast<int> (map::GitEnvironment::ready))) };

        static const auto stepActions ([]
        {
            jam::Function::Map<int, jam::Function::pointerCapacity, void (TITProcessor&, int)> map;

            map.add (map::SetupStep::welcome, [] (int, TITProcessor& self, int gitEnv)
            {
                if (gitEnv == map::GitEnvironment::needsSetup)
                {
                    self.model->state.setProperty (Id::setupStep, static_cast<int> (map::SetupStep::email), nullptr);
                    self.model->state.setProperty (Id::mode, static_cast<int> (map::EditorMode::email), nullptr);
                }
                else
                {
                    self.model->state.setProperty (Id::setupStep, static_cast<int> (map::SetupStep::prerequisites), nullptr);
                }
            });

            map.add (map::SetupStep::prerequisites, [] (int, TITProcessor& self, int gitEnv)
            {
                if (gitEnv == map::GitEnvironment::needsSetup)
                {
                    self.model->state.setProperty (Id::setupStep, static_cast<int> (map::SetupStep::email), nullptr);
                    self.model->state.setProperty (Id::mode, static_cast<int> (map::EditorMode::email), nullptr);
                }
                else
                {
                    self.git.update();
                }
            });

            map.add (map::SetupStep::displayKey, [] (int, TITProcessor& self, int)
            {
                self.model->state.setProperty (Id::setupStep, static_cast<int> (map::SetupStep::complete), nullptr);
            });

            map.add (map::SetupStep::complete, [] (int, TITProcessor& self, int)
            {
                self.model->state.setProperty (Id::mode, static_cast<int> (map::EditorMode::startup), nullptr);
                self.git.update();
            });

            map.add (map::SetupStep::error, [] (int, TITProcessor& self, int)
            {
                self.model->state.setProperty (Id::message, juce::String {}, nullptr);
                self.model->state.setProperty (Id::setupStep, static_cast<int> (map::SetupStep::email), nullptr);
                self.model->state.setProperty (Id::text, juce::String {}, nullptr);
                self.model->state.setProperty (Id::mode, static_cast<int> (map::EditorMode::email), nullptr);
            });

            return map;
        }());

        if (stepActions.contains (step))
            stepActions.get (step, *this, env);
    });

    inputCommands.add (map::CommandId::emailSubmit, [this] (juce::CommandID, const juce::String& value)
    {
        model->state.setProperty (Id::message, juce::String {}, nullptr);
        model->state.setProperty (Id::setupStep, static_cast<int> (map::SetupStep::generate), nullptr);
        model->state.setProperty (Id::mode, static_cast<int> (map::EditorMode::setupWizard), nullptr);
        git.addSshKey (value);
    });
}

void TITProcessor::pollRemoteUpdate()
{
    static const jam::HashMap<int, bool> autoUpdateModes {
        { map::EditorMode::menuNormal, true },
        { map::EditorMode::menuMerging, true },
        { map::EditorMode::menuRebasing, true },
        { map::EditorMode::menuTimeTraveling, true },
        { map::EditorMode::menuDirtyOperation, true },
        { map::EditorMode::menuPinned, true },
    };

    const auto isEnabled { static_cast<bool> (config->getPreference (Id::autoUpdate)) };
    const auto mode { static_cast<int> (model->state.getProperty (Id::mode)) };
    const auto isBusy { static_cast<bool> (model->state.getProperty (Id::isRunning))
                        or static_cast<bool> (model->state.getProperty (Id::isUpdating)) };
    const auto hasRemote { static_cast<int> (getGitTree().getProperty (Id::remote)) == map::Remote::hasRemote };

    if (isEnabled and not isBusy and hasRemote and autoUpdateModes.contains (mode))
    {
        const auto now { juce::Time::currentTimeMillis() };
        const auto lastActivity { static_cast<juce::int64> (model->state.getProperty (Id::lastActivity, juce::int64 { 0 })) };
        const auto intervalMinutes { juce::jmax (minUpdateInterval, static_cast<int> (config->getPreference (Id::updateInterval))) };

        if (now - lastActivity >= idleThresholdMs and now - lastAutoUpdateMs >= static_cast<juce::int64> (intervalMinutes) * msPerMinute)
        {
            lastAutoUpdateMs = now;
            git.update();
        }
    }
}