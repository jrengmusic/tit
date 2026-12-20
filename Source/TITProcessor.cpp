#include "TITProcessor.h"
#include "TITView.h"

static constexpr int primaryResult { 1 };
static constexpr int secondaryResult { 2 };

static jam::String getOperationText (const jam::Properties& git)
{
    static constexpr std::array texts {
        text::Header::notRepo, text::Header::ready, text::Header::merging, text::Header::conflicted,
        text::Header::rebasing, text::Header::timeTravel, text::Header::dirtyOperation, text::Header::ready, text::Header::pinnedAt
    };

    const auto operation { jam::PropertyConvert::toInt (git.getProperty (Id::operation)) };

    if (operation == map::Operation::timeTraveling and jam::PropertyConvert::toBool (git.getProperty (Id::isDetached)) and not jam::PropertyConvert::toBool (git.getProperty (Id::isTitTimeTravel)))
        return jam::String { text::Header::detached };

    if (operation == map::Operation::pinned)
        return jam::String { texts.at (static_cast<size_t> (operation)) } + jam::String::charToString (Chars::space) + jam::String { jam::PropertyConvert::toString (git.getProperty (Id::currentHash)) };

    return jam::String { texts.at (static_cast<size_t> (operation)) };
}

static jam::String getBranchText (const jam::Properties& git)
{
    if (jam::PropertyConvert::toBool (git.getProperty (Id::isDetached)) and not jam::PropertyConvert::toBool (git.getProperty (Id::isTitTimeTravel)))
        return jam::String { jam::PropertyConvert::toString (git.getProperty (Id::currentHash)) };

    const jam::String branch { jam::PropertyConvert::toString (git.getProperty (Id::currentBranch)) };

    return jam::String { text::Header::branchMark } + jam::String::charToString (Chars::space)
           + (branch.isNotEmpty() ? branch : jam::String { text::Header::notAvailable });
}

static jam::String getRemoteText (const jam::Properties& git)
{
    const jam::String remoteUrl { jam::PropertyConvert::toString (git.getProperty (Id::remoteUrl)) };

    if (remoteUrl.isEmpty())
        return jam::String { text::Header::noRemote };

    return jam::String { text::Header::remoteMark } + jam::String::charToString (Chars::space) + remoteUrl;
}

static jam::String getWorkingTreeText (const jam::Properties& git)
{
    if (jam::PropertyConvert::toInt (git.getProperty (Id::workingTree)) != map::WorkingTree::dirty)
        return jam::String { text::Header::clean };

    const auto count { jam::PropertyConvert::toInt (git.getProperty (Id::modifiedCount)) };

    if (count > 0)
        return jam::String { text::Header::dirty } + jam::String::charToString (Chars::space)
               + jam::String { text::Header::modifiedMark } + jam::String::charToString (Chars::space) + jam::String { count };

    return jam::String { text::Header::dirty };
}

static jam::String getTimelineText (const jam::Properties& git)
{
    const auto space { jam::String::charToString (Chars::space) };

    if (jam::PropertyConvert::toInt (git.getProperty (Id::operation)) == map::Operation::timeTraveling)
        return jam::String { text::Header::detachedAt } + space + jam::String { jam::PropertyConvert::toString (git.getProperty (Id::currentHash)) };

    const auto ahead { jam::PropertyConvert::toInt (git.getProperty (Id::commitsAhead)) };
    const auto behind { jam::PropertyConvert::toInt (git.getProperty (Id::commitsBehind)) };
    const jam::String aheadMark { text::Header::aheadMark };
    const jam::String behindMark { text::Header::behindMark };
    const std::array<jam::String, 5> texts {
        jam::String { text::Header::timelineNone },
        jam::String { text::Header::inSync },
        jam::String { text::Header::ahead } + (ahead > 0 ? space + aheadMark + jam::String { ahead } : jam::String {}),
        jam::String { text::Header::behind } + (behind > 0 ? space + behindMark + jam::String { behind } : jam::String {}),
        jam::String { text::Header::diverged } + (ahead > 0 ? space + aheadMark + jam::String { ahead } : jam::String {})
            + (behind > 0 ? space + behindMark + jam::String { behind } : jam::String {})
    };

    return texts.at (static_cast<size_t> (jam::PropertyConvert::toInt (git.getProperty (Id::timeline))));
}

static jam::String getTimelineDescription (const jam::Properties& git)
{
    const auto space { jam::String::charToString (Chars::space) };

    if (jam::PropertyConvert::toInt (git.getProperty (Id::operation)) == map::Operation::timeTraveling)
    {
        if (jam::PropertyConvert::toBool (git.getProperty (Id::isTitTimeTravel)))
            return jam::String { text::Header::viewingCommit } + space
                   + jam::String { jam::Time::fromISO8601 (jam::PropertyConvert::toString (git.getProperty (Id::commitDate))).formatted (text::Header::commitDateFormat, true) };

        return jam::String { text::Header::notOnBranch };
    }

    const auto ahead { jam::PropertyConvert::toInt (git.getProperty (Id::commitsAhead)) };
    const auto behind { jam::PropertyConvert::toInt (git.getProperty (Id::commitsBehind)) };
    const auto hasRemote { jam::PropertyConvert::toInt (git.getProperty (Id::remote)) == map::Remote::hasRemote };
    const std::array<jam::String, 5> texts {
        jam::String { hasRemote ? text::Header::remoteNoCommits : text::Header::noRemoteDescription },
        jam::String { text::Header::inSyncDescription },
        jam::String { ahead } + space + jam::String { text::Header::aheadDescription },
        jam::String { behind } + space + jam::String { text::Header::behindDescription },
        jam::String { ahead } + jam::String { text::Header::divergedAheadMark } + space
            + jam::String { behind } + jam::String { text::Header::divergedBehindMark }
    };
    return texts.at (static_cast<size_t> (jam::PropertyConvert::toInt (git.getProperty (Id::timeline))));
}

static jam::String getLfsText (const jam::Properties& git)
{
    if (not jam::PropertyConvert::toBool (git.getProperty (Id::isUsingLfs)))
        return {};

    return jam::String { jam::PropertyConvert::toBool (git.getProperty (Id::isLfsReady)) ? text::Header::lfs : text::Header::lfsNotReady };
}

static std::string_view getFooterHint (const jam::Properties& state)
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
        jam::Function::Map<int, jam::Function::pointerCapacity, bool (const jam::Properties&)> map;
        map.add (map::EditorMode::console, [] (int, const jam::Properties& s) { return not jam::PropertyConvert::toBool (s.getProperty (Id::isRunning)); });
        map.add (map::EditorMode::history, [] (int, const jam::Properties& s) { return jam::PropertyConvert::toInt (s.getProperty (Id::historyState, static_cast<int> (map::HistoryState::browse))) == map::HistoryState::inspect; });
        map.add (map::EditorMode::conflictResolve, [] (int, const jam::Properties& s)
        {
            const auto pane { jam::PropertyConvert::toInt (s.getProperty (Id::focusedPane)) };
            return pane != map::ConflictPane::oursFiles and pane != map::ConflictPane::theirsFiles;
        });
        map.add (map::EditorMode::branchPicker, [] (int, const jam::Properties& s)
        {
            const auto branches { s.getChildWithName (jam::Identifier::toType (Id::branches)) };
            return jam::PropertyConvert::toBool (branches.getChild (jam::PropertyConvert::toInt (branches.getProperty (Id::selectedIndex))).getProperty (Id::isCurrent));
        });
        const auto isInvalidUrl { [] (int, const jam::Properties& s)
        {
            return not TITGitProcessor::isValidUrl (jam::Strings::getView (jam::PropertyConvert::toString (s.getProperty (Id::text))));
        } };
        map.add (map::EditorMode::repositoryUrl, isInvalidUrl);
        map.add (map::EditorMode::remoteUrl, isInvalidUrl);
        map.add (map::EditorMode::initialBranchName, [] (int, const jam::Properties& s)
        {
            const auto remote { jam::PropertyConvert::toString (s.getProperty (Id::remoteUrl)).trim() };
            return remote.isNotEmpty() and not TITGitProcessor::isValidUrl (jam::Strings::getView (remote));
        });
        return map;
    }());

    const auto mode { jam::PropertyConvert::toInt (state.getProperty (Id::mode)) };

    if (hints.contains (mode))
        return hints.at (mode).at (alternates.contains (mode) and alternates.get (mode, state) ? 1 : 0);

    return {};
}

static void setHeaderRow (jam::Properties& headerTree, const jam::Identifier& rowId,
                          std::string_view left, std::string_view right)
{
    if (auto row { headerTree.getChildWithName (jam::Identifier::toType (rowId)) }; row.isValid())
    {
        row.setProperty (Id::left, jam::String { left }, nullptr);
        row.setProperty (Id::right, jam::String { right }, nullptr);
    }
}

TITProcessor::CallbackTimer::CallbackTimer (jam::FixedSizeFunction<jam::Function::pointerCapacity, void ()> callback)
    : onTick { std::move (callback) }
{
}

TITProcessor::CallbackTimer::~CallbackTimer()
{
    stopTimer();
}

void TITProcessor::CallbackTimer::timerCallback()
{
    if (onTick)
        onTick();
}

TITProcessor::TITProcessor()
{
    registerEvents();
    registerCommands();
    model->getProperties().addListener (this);
}

TITProcessor::~TITProcessor()
{
    releaseResources();
}

void TITProcessor::prepare()
{
    const auto directory { TITGitProcessor::getRepositoryDirectory (jam::File::getCurrentWorkingDirectory()) };

    directory.getChildFile (files::gitDirectory.toStringView()).getChildFile (files::indexLock.toStringView()).deleteFile();
    config->loadFromPath();
    jam::TerminalAppProcessor::prepare();
    git.prepare();
    model->getProperties().setProperty (Id::directory, directory.getFullPathName(), nullptr);
    lastAutoUpdateMs = jam::Time::currentTimeMillis();
    autoUpdateTimer.startTimer (pollIntervalMs);
    git.update();
}

void TITProcessor::releaseResources()
{
    confirmTimer.stopTimer();
    autoUpdateTimer.stopTimer();
    cancelPendingUpdate();
    model->getProperties().removeListener (this);
    jam::TerminalAppProcessor::releaseResources();
}

jam::Model& TITProcessor::getModel() noexcept
{
    return *model;
}

jam::TerminalProcessor::Getters& TITProcessor::getConsoleGetters() noexcept
{
    return git.console.userInterfaceGetters;
}

jam::Registry::Events& TITProcessor::getConsoleEvents() noexcept
{
    return git.console.chainEvents;
}

jam::Properties TITProcessor::getGitTree() const
{
    return model->getProperties().getChildWithName (jam::Identifier::toType (Id::git));
}

void TITProcessor::runGit (const jam::Strings& commandLines, const jam::Strings& fallbackCommandLines)
{
    model->getProperties().setProperty (Id::mode, static_cast<int> (map::EditorMode::console), nullptr);
    git.run (commandLines, fallbackCommandLines);
}

static std::string_view getInputError (jam::CommandID commandId, std::string_view value)
{
    static const jam::HashMap<jam::CommandID, const char*> emptyErrors {
        { map::CommandId::inputSubmit, text::Footer::commitMessageEmpty },
        { map::CommandId::rewordSubmit, text::Footer::commitMessageEmpty },
        { map::CommandId::newBranchNameSubmit, text::Footer::branchNameEmpty },
        { map::CommandId::initialBranchNameSubmit, text::Footer::branchNameEmpty },
        { map::CommandId::repositoryNameSubmit, text::Repository::directoryNameEmpty },
        { map::CommandId::repositoryUrlSubmit, text::Repository::urlEmpty },
        { map::CommandId::remoteUrlSubmit, text::Repository::remoteUrlEmpty },
        { map::CommandId::emailSubmit, text::Setup::emailInvalid },
    };

    if (value.empty() and emptyErrors.contains (commandId)) return emptyErrors.at (commandId);

    static const auto formatErrors ([]
    {
        jam::Function::Map<jam::CommandID, jam::Function::pointerCapacity, std::string_view (std::string_view)> map;
        const auto urlError { [] (jam::CommandID, std::string_view s) -> std::string_view { return TITGitProcessor::isValidUrl (s) ? std::string_view {} : text::Repository::urlInvalid; } };
        const auto branchError { [] (jam::CommandID, std::string_view s) -> std::string_view { return TITGitProcessor::isValidBranchName (s) ? std::string_view {} : text::Repository::branchNameInvalid; } };
        map.add (map::CommandId::remoteUrlSubmit, urlError);
        map.add (map::CommandId::repositoryUrlSubmit, urlError);
        map.add (map::CommandId::initialBranchNameSubmit, branchError);
        map.add (map::CommandId::newBranchNameSubmit, branchError);
        map.add (map::CommandId::emailSubmit, [] (jam::CommandID, std::string_view s) -> std::string_view { return s.find (text::Setup::emailMark) != std::string_view::npos and s.find (text::Setup::domainMark) != std::string_view::npos ? std::string_view {} : text::Setup::emailInvalid; });
        return map;
    }());

    if (formatErrors.contains (commandId)) return formatErrors.get (commandId, value);
    return {};
}

void TITProcessor::performInput (jam::CommandID commandId, std::string_view text)
{
    if (inputCommands.contains (commandId))
    {
        auto error { getInputError (commandId, text) };

        if (error.empty() and commandId == map::CommandId::initialBranchNameSubmit)
        {
            const auto remote { jam::String { jam::PropertyConvert::toString (model->getProperties().getProperty (Id::remoteUrl)) }.trim() };

            if (remote.isNotEmpty() and not TITGitProcessor::isValidUrl (remote))
                error = text::Repository::urlInvalid;
        }

        if (error.empty())
            inputCommands.get (commandId, text);
        else
            setAlert (text::Footer::invalidInput, error);
    }
}
static jam::String getShortcut (const jam::Properties& state, int commandId)
{
    if (commandId == map::CommandId::cancel) return {};

    static const jam::HashMap<int, int> aliases {
        { map::CommandId::pushAutoSync, map::CommandId::push },
        { map::CommandId::removeRemote, map::CommandId::addRemote },
        { map::CommandId::pullRebase, map::CommandId::addRemote },
    };
    const auto keyCommandId { aliases.contains (commandId) ? aliases.at (commandId) : commandId };
    const jam::SharedInstance<map::CommandId> commandIds { std::in_place };
    const auto keys { state.getChildWithName (jam::Identifier::toType (Id::keys)) };
    const auto entry { keys.getChildWithName (jam::Identifier::toType (commandIds->get (keyCommandId))) };

    return jam::String { jam::PropertyConvert::toString (entry.getProperty (Id::value)) };
}

static void addMenuItem (jam::Properties& menuTree, const jam::ConfigDocument& menuDoc,
                         const char* key, int commandId, bool isEnabled = true, std::string_view valueSuffix = {},
                         std::string_view labelOverride = {})
{
    static constexpr std::string_view emptyEmojiPadding { "  " };
    const auto& rows { menuDoc.getConfigRows (jam::String::toScreamingSnakeCase (key)) };

    if (const auto* row { rows.isEmpty() ? nullptr : rows.at (0) }; row != nullptr)
    {
        const auto emoji { menuDoc.getTableValueView (*row, Id::emoji) };
        const auto baseLabel { not labelOverride.empty() ? labelOverride : menuDoc.getTableValueView (*row, Id::value) };

        jam::String text;
        text.reserve (emoji.size() + baseLabel.size() + valueSuffix.size() + 8);

        if (not emoji.empty())
        {
            text.append (emoji);
            text.pushBack (static_cast<char> (Chars::space));
        }
        else
        {
            text.append (emptyEmojiPadding);
        }

        text.append (baseLabel);

        if (not valueSuffix.empty())
        {
            text.append (Id::diagnosticSeparator);
            text.append (valueSuffix);
        }

        menuTree.appendChild (jam::Properties { jam::Identifier::toType (Id::item),
                                                { { Id::id, jam::String { key } },
                                                  { Id::command, commandId },
                                                  { Id::text, text },
                                                  { Id::isEnabled, isEnabled } } },
                              nullptr);
    }
}

static void addMenuSeparator (jam::Properties& menuTree)
{
    if (menuTree.getNumChildren() > 0)
        menuTree.appendChild (jam::Properties { jam::Identifier::toType (Id::separator) }, nullptr);
}

static void addNormalMenuItems (jam::Properties& menuTree, const jam::ConfigDocument& menuDoc, const jam::Properties& state)
{
    const auto git { state.getChildWithName (jam::Identifier::toType (Id::git)) };
    const auto isDirty { jam::PropertyConvert::toInt (git.getProperty (Id::workingTree)) == map::WorkingTree::dirty };
    const auto hasHead { jam::PropertyConvert::toString (git.getProperty (Id::headHash)).isNotEmpty() };
    const auto hasRemote { jam::PropertyConvert::toInt (git.getProperty (Id::remote)) == map::Remote::hasRemote };
    const auto timeline { jam::PropertyConvert::toInt (git.getProperty (Id::timeline)) };
    const auto isCacheReady { jam::PropertyConvert::toBool (state.getProperty (Id::isCacheReady)) };

    if (isDirty)
    {
        addMenuItem (menuTree, menuDoc, "commit", map::CommandId::commit);

        if (hasRemote)
            addMenuItem (menuTree, menuDoc, "commit push", map::CommandId::commitPush);

        if (hasHead)
            addMenuItem (menuTree, menuDoc, "amend", map::CommandId::amend);

        addMenuItem (menuTree, menuDoc, "reset discard changes", map::CommandId::resetDiscardChanges);
    }
    else if (hasHead)
    {
        addMenuItem (menuTree, menuDoc, "edit commit message", map::CommandId::editCommitMessage);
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

std::unique_ptr<jam::Component> TITProcessor::createView()
{
    auto view { std::make_unique<TITView> (*this) };
    setModeFromOperation();
    setHeader();
    setFooter();
    setMenu();
    return view;
}

bool TITProcessor::isCommandActive (jam::CommandID commandId) const
{
    static const jam::HashMap<jam::CommandID, bool> alwaysActive {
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
    const auto mode { jam::PropertyConvert::toInt (model->getProperties().getProperty (Id::mode)) };

    if (mode == map::EditorMode::history or mode == map::EditorMode::search)
    {
        static const jam::HashMap<jam::CommandID, bool> historyCommands {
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
        const auto isCurrent { jam::PropertyConvert::toInt (getSelectedBranch().getProperty (Id::isCurrent, 0)) != 0 };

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
        static const jam::HashMap<jam::CommandID, bool> rebaseCommands {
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
    const auto menuTree { model->getProperties().getChildWithName (jam::Identifier::toType (Id::menu)) };

    return std::any_of (menuTree.begin(), menuTree.end(), [effectiveId] (const jam::Properties& item)
    {
        return jam::PropertyConvert::toInt (item.getProperty (Id::command, 0)) == effectiveId
               and jam::PropertyConvert::toBool (item.getProperty (Id::isEnabled, true));
    });
}

jam::CommandID TITProcessor::getCommandId (jam::CommandID commandId) const
{
    const auto gitTree { model->getProperties().getChildWithName (jam::Identifier::toType (Id::git)) };
    const auto mode { jam::PropertyConvert::toInt (model->getProperties().getProperty (Id::mode)) };
    const auto hasRemote { jam::PropertyConvert::toInt (gitTree.getProperty (Id::remote)) == map::Remote::hasRemote };
    const auto isDirty { jam::PropertyConvert::toInt (gitTree.getProperty (Id::workingTree)) == map::WorkingTree::dirty };

    if (commandId == map::CommandId::commitPush or commandId == map::CommandId::push)
        return isDirty ? map::CommandId::commitPush
                       : (jam::PropertyConvert::toInt (gitTree.getProperty (Id::timeline)) == map::Timeline::diverged ? map::CommandId::pushAutoSync : map::CommandId::push);

    if (commandId == map::CommandId::addRemote and hasRemote)
        return mode == map::EditorMode::menuConfig ? map::CommandId::removeRemote : map::CommandId::pullRebase;

    return commandId;
}

void TITProcessor::setConfirmation (jam::CommandID commandId, int dialog,
                                    std::initializer_list<std::string_view> titleArgs,
                                    std::initializer_list<std::string_view> explanationArgs,
                                    bool hasCancel)
{
    const auto titleText { titleArgs.size() > 0 ? TITGitProcessor::formatText (map::confirmationTitle[dialog], titleArgs) : jam::String {} };
    const auto explanationText { explanationArgs.size() > 0 ? TITGitProcessor::formatText (map::confirmationExplanation[dialog], explanationArgs) : jam::String {} };
    const auto titleView { titleArgs.size() > 0 ? std::string_view { titleText } : std::string_view { map::confirmationTitle[dialog] } };
    const auto explanationView { explanationArgs.size() > 0 ? std::string_view { explanationText } : std::string_view { map::confirmationExplanation[dialog] } };

    jam::Properties confirmation { jam::Identifier::toType (Id::confirmation),
                                   { { Id::command, static_cast<int> (commandId) },
                                     { Id::mode, jam::PropertyConvert::toInt (model->getProperties().getProperty (Id::mode)) },
                                     { Id::title, jam::String { titleView } },
                                     { Id::description, jam::String { explanationView } },
                                     { Id::yes, jam::String { map::confirmationYes[dialog] } },
                                     { Id::no, jam::String { map::confirmationNo[dialog] } } } };

    if (hasCancel)
        confirmation.setProperty (Id::cancel, jam::String { text::Footer::cancel }, nullptr);

    model->setChild (confirmation);
    model->getProperties().setProperty (Id::mode, static_cast<int> (map::EditorMode::confirmation), nullptr);
}

void TITProcessor::setAlert (std::string_view title, std::string_view description)
{
    jam::Properties confirmation { jam::Identifier::toType (Id::confirmation),
                                   { { Id::command, 0 },
                                     { Id::mode, jam::PropertyConvert::toInt (model->getProperties().getProperty (Id::mode)) },
                                     { Id::title, jam::String { title } },
                                     { Id::description, jam::String { description } },
                                     { Id::yes, jam::String { text::Footer::ok } } } };

    model->setChild (confirmation);
    model->getProperties().setProperty (Id::mode, static_cast<int> (map::EditorMode::confirmation), nullptr);
}

void TITProcessor::perform (jam::CommandID commandId)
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
    auto confirmation { model->getProperties().getChildWithName (jam::Identifier::toType (Id::confirmation)) };

    if (confirmation.isValid())
    {
        const auto commandId { static_cast<jam::CommandID> (jam::PropertyConvert::toInt (confirmation.getProperty (Id::command))) };
        const auto previousMode { jam::PropertyConvert::toInt (confirmation.getProperty (Id::mode)) };

        model->getProperties().removeChild (confirmation, nullptr);
        model->getProperties().setProperty (Id::mode, previousMode, nullptr);

        if (confirmedCommands.contains (commandId))
            confirmedCommands.get (commandId, returnValue);
    }
}

void TITProcessor::systemRequestedQuit()
{
    if (jam::PropertyConvert::toBool (model->getProperties().getProperty (Id::isRunning)))
    {
        model->getProperties().setProperty (Id::message, jam::String { text::Footer::operationInProgress }, nullptr);
    }
    else if (jam::PropertyConvert::toBool (model->getProperties().getProperty (Id::isQuitConfirmActive)))
    {
        resetConfirmations();
        jam::TerminalAppProcessor::systemRequestedQuit();
    }
    else
    {
        model->getProperties().setProperty (Id::isQuitConfirmActive, true, nullptr);
        confirmTimer.startTimer (confirmTimeoutMs);
    }
}

void TITProcessor::resetConfirmations()
{
    confirmTimer.stopTimer();
    model->getProperties().setProperty (Id::isQuitConfirmActive, false, nullptr);
    model->getProperties().setProperty (Id::isClearConfirmActive, false, nullptr);
    model->getProperties().setProperty (Id::toastMessage, jam::String {}, nullptr);
}

void TITProcessor::setPreferenceAutoUpdate()
{
    const auto isEnabled { jam::PropertyConvert::toBool (config->getPreference (Id::autoUpdate)) };
    config->setPreference (Id::autoUpdate, jam::String { isEnabled ? Id::tokenFalse.toString() : Id::tokenTrue.toString() });
}

void TITProcessor::setInterval (int delta)
{
    static constexpr int maxUpdateInterval { 60 };

    config->setPreference (Id::updateInterval,
                           jam::String { jam::clip (jam::PropertyConvert::toInt (config->getPreference (Id::updateInterval)) + delta, minUpdateInterval, maxUpdateInterval) });
}

void TITProcessor::cancelMode()
{
    const auto mode { jam::PropertyConvert::toInt (model->getProperties().getProperty (Id::mode)) };

    static const auto modeCancels ([]
    {
        jam::Function::Map<int, jam::Function::pointerCapacity, void (TITProcessor&)> table;

        table.add (map::EditorMode::console, [] (int, TITProcessor& self)
        {
            if (jam::PropertyConvert::toBool (self.model->getProperties().getProperty (Id::isRunning)))
            {
                self.git.cancel();
            }
            else
            {
                self.model->getProperties().setProperty (Id::message, jam::String {}, nullptr);
                self.model->getProperties().setProperty (Id::mode, static_cast<int> (map::EditorMode::startup), nullptr);
            }
        });

        auto cancelHistory = [] (int activeMode, TITProcessor& self)
        {
            const std::array<std::pair<bool, jam::FixedSizeFunction<jam::Function::pointerCapacity, void()>>, 6> steps { {
                { jam::PropertyConvert::toInt (self.model->getProperties().getProperty (Id::activeModal, static_cast<int> (map::HistoryModal::none))) != map::HistoryModal::none,
                  [&self] { self.model->getProperties().setProperty (Id::activeModal, static_cast<int> (map::HistoryModal::none), nullptr); } },
                { activeMode == map::EditorMode::search,
                  [&self] { self.model->getProperties().setProperty (Id::mode, static_cast<int> (map::EditorMode::history), nullptr); } },
                { jam::PropertyConvert::toBool (self.model->getProperties().getProperty (Id::isFilterLocked, false))
                      or jam::PropertyConvert::toString (self.model->getProperties().getProperty (Id::fileHistoryPath)).isNotEmpty(),
                  [&self]
                  {
                      self.model->getProperties().setProperty (Id::isFilterLocked, false, nullptr);
                      self.model->getProperties().setProperty (Id::filterText, jam::String {}, nullptr);
                      self.model->getProperties().setProperty (Id::fileHistoryPath, jam::String {}, nullptr);
                      self.model->getProperties().setProperty (Id::source, jam::Identifier::toType (Id::history).toString(), nullptr);
                  } },
                { jam::PropertyConvert::toBool (self.model->getProperties().getProperty (Id::isCompareMode, false)),
                  [&self]
                  {
                      self.model->getProperties().setProperty (Id::isCompareMode, false, nullptr);
                      self.model->getProperties().setProperty (Id::compareTarget, jam::String {}, nullptr);
                      self.model->getProperties().setProperty (Id::source, jam::Identifier::toType (Id::history).toString(), nullptr);
                  } },
                { jam::PropertyConvert::toBool (self.model->getProperties().getProperty (Id::isZoomed, false)),
                  [&self] { self.model->getProperties().setProperty (Id::isZoomed, false, nullptr); } },
                { jam::PropertyConvert::toInt (self.model->getProperties().getProperty (Id::historyState, static_cast<int> (map::HistoryState::browse))) == map::HistoryState::inspect,
                  [&self]
                  {
                      self.model->getProperties().setProperty (Id::historyState, static_cast<int> (map::HistoryState::browse), nullptr);
                      self.model->getProperties().setProperty (Id::focusedPane, static_cast<int> (map::Pane::files), nullptr);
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

            self.model->getProperties().setProperty (Id::source, jam::Identifier::toType (Id::history).toString(), nullptr);
            self.model->getProperties().setProperty (Id::message, jam::String {}, nullptr);
            self.model->getProperties().setProperty (Id::mode, static_cast<int> (map::EditorMode::startup), nullptr);
        };

        table.add (map::EditorMode::history, cancelHistory);
        table.add (map::EditorMode::search, cancelHistory);

        table.add (map::EditorMode::conflictResolve, [] (int, TITProcessor& self)
        {
            self.runGit (TITGitProcessor::getConflictAbortLines (self.getGitTree()));
        });

        table.add (map::EditorMode::setupWizard, [] (int, TITProcessor& self)
        {
            self.model->getProperties().setProperty (Id::message, jam::String {}, nullptr);

            if (jam::PropertyConvert::toInt (self.model->getProperties().getProperty (Id::setupStep, static_cast<int> (map::SetupStep::welcome))) == map::SetupStep::error)
            {
                self.model->getProperties().setProperty (Id::setupStep, static_cast<int> (map::SetupStep::email), nullptr);
                self.model->getProperties().setProperty (Id::mode, static_cast<int> (map::EditorMode::email), nullptr);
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

        model->getProperties().setProperty (Id::message, jam::String {}, nullptr);

        if (mode == map::EditorMode::email)
            model->getProperties().setProperty (Id::setupStep, static_cast<int> (map::SetupStep::welcome), nullptr);

        if (mode == map::EditorMode::branchPicker and jam::PropertyConvert::toBool (getGitTree().getProperty (Id::isDetached)))
            model->getProperties().setProperty (Id::mode, static_cast<int> (map::EditorMode::startup), nullptr);
        else if (backModes.contains (mode))
            model->getProperties().setProperty (Id::mode, backModes.at (mode), nullptr);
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
    static const jam::HashMap<jam::CommandID, int> modeCommands {
        { map::CommandId::config, map::EditorMode::menuConfig },
        { map::CommandId::preferences, map::EditorMode::menuPreferences },
        { map::CommandId::init, map::EditorMode::menuInitializeLocation },
        { map::CommandId::clone, map::EditorMode::menuCloneLocation },
        { map::CommandId::commit, map::EditorMode::input },
        { map::CommandId::commitPush, map::EditorMode::input },
        { map::CommandId::amend, map::EditorMode::input },
        { map::CommandId::editCommitMessage, map::EditorMode::input },
        { map::CommandId::history, map::EditorMode::history },
        { map::CommandId::addRemote, map::EditorMode::remoteUrl },
        { map::CommandId::switchRemote, map::EditorMode::remoteUrl },
        { map::CommandId::initHere, map::EditorMode::initialBranchName },
        { map::CommandId::initSubdir, map::EditorMode::repositoryName },
        { map::CommandId::cloneHere, map::EditorMode::repositoryUrl },
        { map::CommandId::cloneSubdir, map::EditorMode::repositoryName },
    };

    auto onMode = [this] (jam::CommandID id)
    {
        const auto targetMode { modeCommands.at (id) };
        const auto initialText { (id == map::CommandId::amend or id == map::CommandId::editCommitMessage)
                                     ? git.getHeadCommitMessage()
                                     : (targetMode == map::EditorMode::initialBranchName ? jam::String { text::Repository::defaultBranch } : jam::String {}) };

        model->getProperties().setProperty (Id::command, static_cast<int> (id), nullptr);
        model->getProperties().setProperty (Id::text, initialText, nullptr);
        model->getProperties().setProperty (Id::remoteUrl, jam::String {}, nullptr);
        if (targetMode == map::EditorMode::history)
            model->getProperties().setProperty (Id::source, jam::Identifier::toType (Id::history).toString(), nullptr);
        model->getProperties().setProperty (Id::mode, targetMode, nullptr);
    };

    for (const auto& [id, targetMode] : modeCommands)
        commands.add (id, onMode);

    commands.add (map::CommandId::cancel, [this] (jam::CommandID) { cancelMode(); });
    commands.add (map::CommandId::preferencesAutoUpdate, [this] (jam::CommandID) { setPreferenceAutoUpdate(); });
    commands.add (map::CommandId::preferencesIncrement, [this] (jam::CommandID) { setInterval (intervalStep); });
    commands.add (map::CommandId::preferencesDecrement, [this] (jam::CommandID) { setInterval (-intervalStep); });
    commands.add (map::CommandId::preferencesIncrementTen, [this] (jam::CommandID) { setInterval (intervalLargeStep); });
    commands.add (map::CommandId::preferencesDecrementTen, [this] (jam::CommandID) { setInterval (-intervalLargeStep); });

    commands.add (map::CommandId::incomingOutgoing, [this] (jam::CommandID)
    {
        model->getProperties().getChildWithName (jam::Identifier::toType (Id::reading)).removeAllChildren (nullptr);
        model->getProperties().setProperty (Id::source, jam::Identifier::toType (Id::reading).toString(), nullptr);
        git.readIncomingOutgoing (TITGitProcessor::getUpstream (getGitTree()));
        model->getProperties().setProperty (Id::mode, static_cast<int> (map::EditorMode::history), nullptr);
    });

    commands.add (map::CommandId::branchPicker, [this] (jam::CommandID)
    {
        git.readBranches();
        model->getProperties().setProperty (Id::mode, static_cast<int> (map::EditorMode::branchPicker), nullptr);
    });
    commands.add (map::CommandId::push, [this] (jam::CommandID) { runGit (jam::Strings { TITGitProcessor::getPushLine (getGitTree()) }, {}); });
    commands.add (map::CommandId::pushAutoSync, [this] (jam::CommandID) { runGit ({ text::Git::pullMerge, TITGitProcessor::getPushLine (getGitTree()) }, {}); });
    commands.add (map::CommandId::finalizeMerge, [this] (jam::CommandID) { runGit ({ text::Git::commitNoEdit }, {}); });
    commands.add (map::CommandId::abortMerge, [this] (jam::CommandID) { runGit (TITGitProcessor::getMergeAbortLines (getGitTree()), {}); });
    commands.add (map::CommandId::rebaseContinue, [this] (jam::CommandID) { runGit ({ text::Git::rebaseContinue }, {}); });
    commands.add (map::CommandId::rebaseAbort, [this] (jam::CommandID) { runGit ({ text::Git::rebaseAbort }, {}); });
    commands.add (map::CommandId::dirtyContinue, [this] (jam::CommandID) { runGit (TITGitProcessor::getStashLines (getGitTree()), {}); });
    commands.add (map::CommandId::dirtyAbort, [this] (jam::CommandID) { runGit (TITGitProcessor::getDirtyAbortLines (getGitTree()), {}); });

    commands.add (map::CommandId::historyZoom, [this] (jam::CommandID)
    {
        model->getProperties().setProperty (Id::isZoomed, not jam::PropertyConvert::toBool (model->getProperties().getProperty (Id::isZoomed, false)), nullptr);
    });
    commands.add (map::CommandId::historyToggleFullFile, [this] (jam::CommandID)
    {
        model->getProperties().setProperty (Id::isFullFileMode, not jam::PropertyConvert::toBool (model->getProperties().getProperty (Id::isFullFileMode, false)), nullptr);
    });
    commands.add (map::CommandId::historyToggleSplitDiff, [this] (jam::CommandID)
    {
        model->getProperties().setProperty (Id::isSplitDiff, not jam::PropertyConvert::toBool (model->getProperties().getProperty (Id::isSplitDiff)), nullptr);
    });
    commands.add (map::CommandId::historyToggleWhitespace, [this] (jam::CommandID)
    {
        model->getProperties().setProperty (Id::isIgnoreWhitespace, not jam::PropertyConvert::toBool (model->getProperties().getProperty (Id::isIgnoreWhitespace, false)), nullptr);
    });
    commands.add (map::CommandId::historyCommitDetails, [this] (jam::CommandID)
    {
        const auto current { jam::PropertyConvert::toInt (model->getProperties().getProperty (Id::activeModal, static_cast<int> (map::HistoryModal::none))) };
        const auto next { current == map::HistoryModal::commitInspect ? map::HistoryModal::none : map::HistoryModal::commitInspect };

        model->getProperties().setProperty (Id::activeModal, static_cast<int> (next), nullptr);
    });
    commands.add (map::CommandId::historyHelp, [this] (jam::CommandID)
    {
        const auto current { jam::PropertyConvert::toInt (model->getProperties().getProperty (Id::activeModal, static_cast<int> (map::HistoryModal::none))) };
        const auto next { current == map::HistoryModal::help ? map::HistoryModal::none : map::HistoryModal::help };

        model->getProperties().setProperty (Id::activeModal, static_cast<int> (next), nullptr);
    });
}

void TITProcessor::registerConfirmations()
{
    static const jam::HashMap<jam::CommandID, int> staticConfirmations {
        { map::CommandId::forcePush, map::Confirmation::forcePush },
        { map::CommandId::replaceLocal, map::Confirmation::hardReset },
        { map::CommandId::pullRebase, map::Confirmation::pullRebase },
        { map::CommandId::removeRemote, map::Confirmation::removeRemote },
    };

    auto onStaticConfirmation = [this] (jam::CommandID id) { setConfirmation (id, staticConfirmations.at (id)); };

    for (const auto& [id, dialog] : staticConfirmations)
        confirmations.add (id, onStaticConfirmation);

    confirmations.add (map::CommandId::dirtyPullMerge, [this] (jam::CommandID id)
    {
        setConfirmation (id, map::Confirmation::dirtyPull, {}, {}, true);
    });

    confirmations.add (map::CommandId::pullMerge, [this] (jam::CommandID id)
    {
        const auto isDiverged { jam::PropertyConvert::toInt (getGitTree().getProperty (Id::timeline)) == map::Timeline::diverged };
        setConfirmation (id, isDiverged ? map::Confirmation::pullMergeDiverged : map::Confirmation::pullMerge);
    });

    confirmations.add (map::CommandId::resetDiscardChanges, [this] (jam::CommandID id)
    {
        const auto gitTree { getGitTree() };
        const auto hasRemoteChoice { jam::PropertyConvert::toInt (gitTree.getProperty (Id::operation)) == map::Operation::normal
                                     and jam::PropertyConvert::toInt (gitTree.getProperty (Id::remote)) == map::Remote::hasRemote };

        setConfirmation (id, hasRemoteChoice ? map::Confirmation::discardChangesRemoteChoice : map::Confirmation::discardChangesLocal,
                         {}, {}, hasRemoteChoice);
    });

    confirmations.add (map::CommandId::timeTravelReturn, [this] (jam::CommandID id)
    {
        const auto gitTree { getGitTree() };
        const jam::String branch { jam::PropertyConvert::toString (gitTree.getProperty (Id::originalBranch)) };
        const auto isDirty { jam::PropertyConvert::toInt (gitTree.getProperty (Id::workingTree)) == map::WorkingTree::dirty };
        const auto isTit { jam::PropertyConvert::toBool (gitTree.getProperty (Id::isTitTimeTravel)) };
        const auto dialog { isDirty ? (isTit ? map::Confirmation::timeTravelReturnDirty : map::Confirmation::timeTravelReturnDirtyStash)
                                    : map::Confirmation::timeTravelReturn };

        setConfirmation (id, dialog, { branch }, {}, isDirty);
    });

    confirmations.add (map::CommandId::unpin, [this] (jam::CommandID id)
    {
        const auto gitTree { getGitTree() };
        const auto isDirty { jam::PropertyConvert::toInt (gitTree.getProperty (Id::workingTree)) == map::WorkingTree::dirty };

        if (isDirty)
        {
            setConfirmation (id, map::Confirmation::unpinDirty, {}, {}, true);
        }
        else
        {
            const jam::String branch { jam::PropertyConvert::toString (gitTree.getProperty (Id::originalBranch)) };
            const auto hash { TITGitProcessor::getShortHash (jam::String { jam::PropertyConvert::toString (gitTree.getProperty (Id::pinOriginalHead)) }) };

            setConfirmation (id, map::Confirmation::unpin, {}, { branch, hash });
        }
    });
}

void TITProcessor::registerConfirmedCommands()
{
    confirmedCommands.add (map::CommandId::forcePush, [this] (jam::CommandID, int result)
    {
        if (result == primaryResult)
            runGit (jam::Strings { TITGitProcessor::getForcePushLine (getGitTree()) }, {});
    });

    confirmedCommands.add (map::CommandId::replaceLocal, [this] (jam::CommandID, int result)
    {
        if (result == primaryResult)
            runGit (TITGitProcessor::getReplaceLocalLines (getGitTree()), {});
    });

    confirmedCommands.add (map::CommandId::pullMerge, [this] (jam::CommandID, int result)
    {
        if (result == primaryResult)
            runGit ({ text::Git::pullMerge }, {});
    });

    confirmedCommands.add (map::CommandId::pullRebase, [this] (jam::CommandID, int result)
    {
        if (result == primaryResult)
            runGit ({ text::Git::pullRebase }, {});
    });

    confirmedCommands.add (map::CommandId::dirtyPullMerge, [this] (jam::CommandID, int result)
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

    confirmedCommands.add (map::CommandId::resetDiscardChanges, [this] (jam::CommandID, int result)
    {
        const auto gitTree { getGitTree() };

        if (result == primaryResult)
            runGit (TITGitProcessor::getDiscardLines (gitTree, {}), {});
        else if (result == secondaryResult)
            runGit (TITGitProcessor::getReplaceLocalLines (gitTree), {});
    });

    confirmedCommands.add (map::CommandId::removeRemote, [this] (jam::CommandID, int result)
    {
        if (result == primaryResult)
            runGit ({ text::Git::removeOrigin }, {});
    });

    confirmedCommands.add (map::CommandId::timeTravelReturn, [this] (jam::CommandID, int result)
    {
        const auto gitTree { getGitTree() };
        const jam::String branch { jam::PropertyConvert::toString (gitTree.getProperty (Id::originalBranch)) };
        const auto isDirty { jam::PropertyConvert::toInt (gitTree.getProperty (Id::workingTree)) == map::WorkingTree::dirty };
        const auto isTit { jam::PropertyConvert::toBool (gitTree.getProperty (Id::isTitTimeTravel)) };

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

    confirmedCommands.add (map::CommandId::unpin, [this] (jam::CommandID, int result)
    {
        const auto gitTree { getGitTree() };
        const auto resetLines { TITGitProcessor::getResetLines (gitTree, TITGitProcessor::getLine ({ text::Git::resetHard, jam::String { jam::PropertyConvert::toString (gitTree.getProperty (Id::pinOriginalHead)) } })) };
        const auto isDirty { jam::PropertyConvert::toInt (gitTree.getProperty (Id::workingTree)) == map::WorkingTree::dirty };

        if (result == primaryResult)
            runGit (isDirty ? TITGitProcessor::getDirtyLines (resetLines) : resetLines,
                     isDirty ? TITGitProcessor::getDirtyMarkerLines (gitTree) : jam::Strings {});
        else if (result == secondaryResult)
            runGit (resetLines, {});
    });
}

void TITProcessor::registerEvents()
{
    events.add (Id::numShellExits, [this] (const jam::Identifier&, jam::Properties& tree)
    {
        if (tree.hasType (jam::Identifier::toType (Id::console)))
            git.setShellExit();
    });

    events.add (Id::numRecords, [this] (const jam::Identifier&, jam::Properties&) { git.setRecords(); });
    events.add (Id::directory, [this] (const jam::Identifier&, jam::Properties&) { setHeader(); });
    events.add (Id::isUpdating, [this] (const jam::Identifier&, jam::Properties&) { setHeader(); });
    events.add (Id::isCacheReady, [this] (const jam::Identifier&, jam::Properties&) { setMenu(); });

    const auto onPreview { [this] (const jam::Identifier&, jam::Properties& tree)
    {
        const auto mode { jam::PropertyConvert::toInt (tree.getProperty (Id::mode)) };

        if ((mode == map::EditorMode::history or mode == map::EditorMode::search)
            and jam::PropertyConvert::toInt (tree.getProperty (Id::historyState, static_cast<int> (map::HistoryState::browse))) == map::HistoryState::inspect)
            requestFilePreview();
    } };

    for (const auto& property : { Id::viewerWidth, Id::isFullFileMode, Id::isSplitDiff, Id::isIgnoreWhitespace, Id::isCompareMode })
        events.add (property, onPreview);

    events.add (Id::selectedIndex, [this] (const jam::Identifier&, jam::Properties& tree)
    {
        const auto root { tree.getRoot() };
        const auto mode { jam::PropertyConvert::toInt (root.getProperty (Id::mode)) };

        if (mode == map::EditorMode::branchPicker)
            setFooter();

        if (mode == map::EditorMode::conflictResolve and tree.hasType (jam::Identifier::toType (Id::conflict)))
        {
            readSelectedConflictVersions();
            setFooter();
        }

        if (mode == map::EditorMode::history or mode == map::EditorMode::search)
        {
            if (tree.hasType (jam::Identifier::toType (Id::history)) or tree.hasType (jam::Identifier::toType (Id::reading)))
                readSelectedCommitFiles();

            if (jam::PropertyConvert::toInt (root.getProperty (Id::historyState, static_cast<int> (map::HistoryState::browse))) == map::HistoryState::inspect
                and (tree.hasType (jam::Identifier::toType (Id::commit)) or tree.hasType (jam::Identifier::toType (Id::allFiles))))
                requestFilePreview();
        }
    });

    events.add (Id::clipboardText, [this] (const jam::Identifier&, jam::Properties& tree)
    {
        const jam::String text { jam::PropertyConvert::toString (tree.getProperty (Id::clipboardText)) };

        if (text.isNotEmpty())
        {
            tree.setProperty (Id::clipboardText, jam::String {}, nullptr);
            copyToClipboardWithToast (text);
        }
    });

    events.add (Id::mode, [this] (const jam::Identifier&, jam::Properties& tree)
    {
        const auto mode { jam::PropertyConvert::toInt (tree.getProperty (Id::mode)) };

        if (mode == map::EditorMode::startup)
            setModeFromOperation();

        if (mode == map::EditorMode::history)
            readSelectedCommitFiles();

        if (mode == map::EditorMode::conflictResolve)
            git.readConflicts (getConflictLabels());

        setFooter();
        setMenu();
    });

    events.add (Id::isRunning, [this] (const jam::Identifier&, jam::Properties& tree)
    {
        const auto isRunning { jam::PropertyConvert::toBool (tree.getProperty (Id::isRunning)) };
        const auto mode { jam::PropertyConvert::toInt (tree.getProperty (Id::mode)) };
        const auto step { jam::PropertyConvert::toInt (tree.getProperty (Id::setupStep, static_cast<int> (map::SetupStep::welcome))) };

        if (not isRunning and mode == map::EditorMode::setupWizard and step == map::SetupStep::generate)
        {
            if (jam::PropertyConvert::toInt (tree.getProperty (Id::exitCode, 0)) == 0)
            {
                TITGitProcessor::addSshConfig();
                const auto publicKey { TITGitProcessor::getPublicKey() };
                tree.setProperty (Id::publicKey, publicKey, nullptr);
                jam::SystemClipboard::copyTextToClipboard (publicKey);
                tree.setProperty (Id::setupStep, static_cast<int> (map::SetupStep::displayKey), nullptr);
            }
            else
            {
                tree.setProperty (Id::setupStep, static_cast<int> (map::SetupStep::error), nullptr);
            }
        }

        setFooter();
    });

    const auto onFooter { [this] (const jam::Identifier&, jam::Properties&) { setFooter(); } };

    for (const auto& property : { Id::isQuitConfirmActive, Id::isClearConfirmActive, Id::message, Id::toastMessage,
                                  Id::focusedPane, Id::isRemoteReachable, Id::text, Id::remoteUrl })
        events.add (property, onFooter);
    events.add (Id::historyState, [this] (const jam::Identifier&, jam::Properties& tree)
    {
        setFooter();

        if (jam::PropertyConvert::toInt (tree.getProperty (Id::historyState, static_cast<int> (map::HistoryState::browse))) == map::HistoryState::inspect)
            requestFilePreview();
    });
}

void TITProcessor::setHeader()
{
    auto root { model->getProperties() };
    const auto gitTree { root.getChildWithName (jam::Identifier::toType (Id::git)) };
    const auto isUpdating { jam::PropertyConvert::toBool (root.getProperty (Id::isUpdating)) };
    const auto isRepo { jam::PropertyConvert::toInt (gitTree.getProperty (Id::operation)) != map::Operation::notRepo };
    const auto isDirty { jam::PropertyConvert::toInt (gitTree.getProperty (Id::workingTree)) == map::WorkingTree::dirty };
    const auto space { jam::String::charToString (Chars::space) };
    const auto indentCells { jam::Desktop::getInstance().getDefaultStyle().getMetric<int> (Id::descriptionIndent) };
    jam::String indent;
    for (int index { 0 }; index < indentCells; ++index)
        indent.append (space);
    setHeaderRow (root, Id::directory,
                  jam::String { text::Header::directoryMark } + space + jam::String { jam::PropertyConvert::toString (root.getProperty (Id::directory)) },
                  getOperationText (gitTree));
    setHeaderRow (root, Id::remote, getRemoteText (gitTree), getBranchText (gitTree));

    if (isRepo)
    {
        const auto lfs { getLfsText (gitTree) };
        const auto rightVersion { (lfs.isNotEmpty() ? lfs + space + space : jam::String {}) + jam::String { ProjectInfo::versionString } };

        setHeaderRow (root, Id::workingTree,
                      isUpdating ? jam::String { text::Header::syncing } : getWorkingTreeText (gitTree),
                      rightVersion);
        setHeaderRow (root, Id::workingTreeDescription,
                      indent + (isUpdating ? text::Header::checkingLocalState : (isDirty ? text::Header::dirtyDescription : text::Header::cleanDescription)),
                      {});
        setHeaderRow (root, Id::timeline,
                      isUpdating ? jam::String { text::Header::syncing } : getTimelineText (gitTree),
                      {});
        setHeaderRow (root, Id::timelineDescription,
                      indent + (isUpdating ? text::Header::fetchingRemoteUpdates : getTimelineDescription (gitTree)),
                      {});
    }
    else
    {
        setHeaderRow (root, Id::workingTree, {}, ProjectInfo::versionString);
        setHeaderRow (root, Id::workingTreeDescription, {}, {});
        setHeaderRow (root, Id::timeline, {}, {});
        setHeaderRow (root, Id::timelineDescription, {}, {});
    }
}

void TITProcessor::setFooter()
{
    const auto gitTree { getGitTree() };
    jam::String text { getFooterHint (model->getProperties()) };

    if (jam::PropertyConvert::toBool (gitTree.getProperty (Id::isUsingLfs)) and not jam::PropertyConvert::toBool (gitTree.getProperty (Id::isLfsBinaryAvailable)))
        text = jam::String { text::Footer::lfsMissing };

    if (not jam::PropertyConvert::toBool (model->getProperties().getProperty (Id::isRemoteReachable)))
        text = jam::String { text::Footer::remoteUnreachable };

    if (const jam::String message { jam::PropertyConvert::toString (model->getProperties().getProperty (Id::message)) }; message.isNotEmpty())
        text = message;

    if (const jam::String toast { jam::PropertyConvert::toString (model->getProperties().getProperty (Id::toastMessage)) }; toast.isNotEmpty())
        text = toast;

    if (jam::PropertyConvert::toBool (model->getProperties().getProperty (Id::isClearConfirmActive)))
        text = jam::String { text::Footer::clearConfirm };

    if (jam::PropertyConvert::toBool (model->getProperties().getProperty (Id::isQuitConfirmActive)))
        text = jam::String { text::Footer::quitConfirm };

    if (jam::String { jam::PropertyConvert::toString (model->getProperties().getProperty (Id::footer)) }.compare (text) != 0)
        model->getProperties().setProperty (Id::footer, text, nullptr);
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

    const auto mode { jam::PropertyConvert::toInt (model->getProperties().getProperty (Id::mode)) };
    const auto gitTree { getGitTree() };
    const auto gitEnv { jam::PropertyConvert::toInt (gitTree.getProperty (Id::gitEnvironment, static_cast<int> (map::GitEnvironment::ready))) };

    if (gitEnv != map::GitEnvironment::ready and operationMenus.contains (mode))
    {
        const auto step { gitEnv == map::GitEnvironment::needsSetup ? map::SetupStep::welcome : map::SetupStep::prerequisites };
        model->getProperties().setProperty (Id::setupStep, static_cast<int> (step), nullptr);
        model->getProperties().setProperty (Id::mode, static_cast<int> (map::EditorMode::setupWizard), nullptr);
    }
    else if (operationMenus.contains (mode))
    {
        const auto operation { jam::PropertyConvert::toInt (gitTree.getProperty (Id::operation)) };
        model->getProperties().setProperty (Id::mode, static_cast<int> (operationModes.at (static_cast<size_t> (operation))), nullptr);
    }
}

void TITProcessor::setMenu()
{
    const auto& menuDoc { *jam::ConfigDocument::getOrCreate (files::titMenu) };
    const auto mode { jam::PropertyConvert::toInt (model->getProperties().getProperty (Id::mode)) };

    static const auto modeMenus ([]
    {
        jam::Function::Map<int, jam::Function::pointerCapacity, void (jam::Properties&, const jam::ConfigDocument&, const jam::Properties&)> map;

        map.add (map::EditorMode::menuNotRepo, [] (int, jam::Properties& menuTree, const jam::ConfigDocument& doc, const jam::Properties&)
        {
            addMenuItem (menuTree, doc, "init", map::CommandId::init);
            addMenuItem (menuTree, doc, "clone", map::CommandId::clone);
        });

        map.add (map::EditorMode::menuNormal, [] (int, jam::Properties& menuTree, const jam::ConfigDocument& doc, const jam::Properties& state)
        {
            addNormalMenuItems (menuTree, doc, state);
        });

        map.add (map::EditorMode::menuMerging, [] (int, jam::Properties& menuTree, const jam::ConfigDocument& doc, const jam::Properties&)
        {
            addMenuItem (menuTree, doc, "finalize merge", map::CommandId::finalizeMerge);
            addMenuItem (menuTree, doc, "abort merge", map::CommandId::abortMerge);
        });

        map.add (map::EditorMode::menuRebasing, [] (int, jam::Properties& menuTree, const jam::ConfigDocument& doc, const jam::Properties&)
        {
            addMenuItem (menuTree, doc, "rebase continue", map::CommandId::rebaseContinue);
            addMenuItem (menuTree, doc, "rebase abort", map::CommandId::rebaseAbort);
        });

        map.add (map::EditorMode::menuTimeTraveling, [] (int, jam::Properties& menuTree, const jam::ConfigDocument& doc, const jam::Properties& state)
        {
            const auto gitTree { state.getChildWithName (jam::Identifier::toType (Id::git)) };
            const auto isCacheReady { jam::PropertyConvert::toBool (state.getProperty (Id::isCacheReady)) };
            const jam::String branch { jam::PropertyConvert::toString (gitTree.getProperty (Id::originalBranch)) };
            const auto returnLabel { branch.isNotEmpty() ? TITGitProcessor::formatText (text::Branch::returnToBranch, { branch })
                                                         : jam::String { text::Branch::returnToBranchFallback } };

            addMenuItem (menuTree, doc, isCacheReady ? "time travel history" : "history loading", map::CommandId::history, isCacheReady);
            addMenuItem (menuTree, doc, "time travel return", map::CommandId::timeTravelReturn, true, {}, returnLabel);
        });

        map.add (map::EditorMode::menuDirtyOperation, [] (int, jam::Properties& menuTree, const jam::ConfigDocument& doc, const jam::Properties&)
        {
            addMenuItem (menuTree, doc, "dirty continue", map::CommandId::dirtyContinue);
            addMenuItem (menuTree, doc, "dirty abort", map::CommandId::dirtyAbort);
        });

        map.add (map::EditorMode::menuPinned, [] (int, jam::Properties& menuTree, const jam::ConfigDocument& doc, const jam::Properties& state)
        {
            const auto gitTree { state.getChildWithName (jam::Identifier::toType (Id::git)) };
            const auto isDirty { jam::PropertyConvert::toInt (gitTree.getProperty (Id::workingTree)) == map::WorkingTree::dirty };
            const auto isCacheReady { jam::PropertyConvert::toBool (state.getProperty (Id::isCacheReady)) };

            addMenuItem (menuTree, doc, isCacheReady ? "history" : "history loading", map::CommandId::history, isCacheReady);

            if (isDirty)
                addMenuItem (menuTree, doc, "reset discard changes", map::CommandId::resetDiscardChanges);

            addMenuItem (menuTree, doc, "unpin", map::CommandId::unpin);
        });

        map.add (map::EditorMode::menuConfig, [] (int, jam::Properties& menuTree, const jam::ConfigDocument& doc, const jam::Properties& state)
        {
            const auto hasRemote { jam::PropertyConvert::toInt (state.getChildWithName (jam::Identifier::toType (Id::git)).getProperty (Id::remote)) == map::Remote::hasRemote };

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

        map.add (map::EditorMode::menuPreferences, [] (int, jam::Properties& menuTree, const jam::ConfigDocument& doc, const jam::Properties& state)
        {
            const auto preferences { state.getChildWithName (jam::Identifier::toType (Id::preferences)) };
            const auto autoUpdate { jam::PropertyConvert::toBool (preferences.getProperty (jam::Identifier::toType (Id::autoUpdate))) ? std::string_view { text::Preferences::on }
                                                                                                                        : std::string_view { text::Preferences::off } };
            const jam::String intervalValue { jam::PropertyConvert::toString (preferences.getProperty (jam::Identifier::toType (Id::updateInterval))) };
            const auto interval { TITGitProcessor::formatText (text::Preferences::minutes, { intervalValue }) };

            addMenuItem (menuTree, doc, "preferences auto update", map::CommandId::preferencesAutoUpdate, true, autoUpdate);
            addMenuItem (menuTree, doc, "preferences interval", map::CommandId::preferencesInterval, true, interval);
        });

        map.add (map::EditorMode::menuInitializeLocation, [] (int, jam::Properties& menuTree, const jam::ConfigDocument& doc, const jam::Properties&)
        {
            addMenuItem (menuTree, doc, "init here", map::CommandId::initHere);
            addMenuItem (menuTree, doc, "init subdir", map::CommandId::initSubdir);
        });

        map.add (map::EditorMode::menuCloneLocation, [] (int, jam::Properties& menuTree, const jam::ConfigDocument& doc, const jam::Properties&)
        {
            addMenuItem (menuTree, doc, "clone here", map::CommandId::cloneHere);
            addMenuItem (menuTree, doc, "clone subdir", map::CommandId::cloneSubdir);
        });

        return map;
    }());

    jam::Properties menuTree { jam::Identifier::toType (Id::menu) };

    if (modeMenus.contains (mode))
        modeMenus.get (mode, menuTree, menuDoc, model->getProperties());

    for (auto item : menuTree)
        if (item.hasType (jam::Identifier::toType (Id::item)))
            item.setProperty (Id::shortcut, getShortcut (model->getProperties(), jam::PropertyConvert::toInt (item.getProperty (Id::command))), nullptr);

    const auto previousMenu { model->getProperties().getChildWithName (jam::Identifier::toType (Id::menu)) };
    const auto previousIndex { jam::PropertyConvert::toInt (previousMenu.getProperty (Id::selectedIndex, 0)) };
    const auto selectedIndex { mode == map::EditorMode::menuPreferences and menuTree.getNumChildren() > 0
                                   ? jam::clip (previousIndex, 0, menuTree.getNumChildren() - 1)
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

void TITProcessor::propertyChanged (jam::Properties& tree, const jam::Identifier& property)
{
    if (const jam::Identifier changedProperty { property }; events.contains (changedProperty))
        events.get (changedProperty, tree);
    else if (tree.hasType (jam::Identifier::toType (Id::git)))
        triggerAsyncUpdate();
    else if (tree.hasType (jam::Identifier::toType (Id::preferences)))
        setMenu();
}

void TITProcessor::childAdded (jam::Properties& parent, jam::Properties& child)
{
    if (parent == model->getProperties())
    {
        const auto type { child.getType() };

        if (type == jam::Identifier::toType (Id::directory)
            or type == jam::Identifier::toType (Id::remote)
            or type == jam::Identifier::toType (Id::workingTree)
            or type == jam::Identifier::toType (Id::workingTreeDescription)
            or type == jam::Identifier::toType (Id::timeline)
            or type == jam::Identifier::toType (Id::timelineDescription))
        {
            setHeader();
        }
    }
    else if (parent.hasType (jam::Identifier::toType (Id::conflict))
             and jam::PropertyConvert::toInt (model->getProperties().getProperty (Id::mode)) == map::EditorMode::conflictResolve)
    {
        readSelectedConflictVersions();
    }
}

jam::TerminalProcessor::Getters& TITProcessor::getPatchGetters() noexcept
{
    return git.patch.userInterfaceGetters;
}

jam::Registry::Events& TITProcessor::getPatchEvents() noexcept
{
    return git.patch.chainEvents;
}

void TITProcessor::readSelectedCommitFiles()
{
    const auto commit { TITModel::getActiveCommit (model->getProperties()) };

    if (commit.isValid()
        and jam::PropertyConvert::toInt (commit.getProperty (Id::isUnsaved, 0)) == 0
        and jam::PropertyConvert::toInt (commit.getProperty (Id::isLoaded, 0)) == 0
        and commit.getNumChildren() == 0)
        git.readCommitFiles (jam::Strings::getView (jam::PropertyConvert::toString (commit.getProperty (Id::id))));
}

void TITProcessor::requestFilePreview()
{
    git.readFilePreview (jam::Desktop::getInstance().getDefaultStyle().getMetric<int> (Id::minSplitDiffWidth));
}

void TITProcessor::copyToClipboardWithToast (std::string_view value)
{
    const jam::String valueString { value };
    jam::SystemClipboard::copyTextToClipboard (value);

    static constexpr std::string_view ellipsis { "..." };
    const auto preview { valueString.length() > toastPreviewLength ? valueString.substring (0, static_cast<size_t> (toastPreviewLength)) + ellipsis : valueString };
    const auto toast { TITGitProcessor::formatText (text::Reading::copiedToast, { preview }) };

    model->getProperties().setProperty (Id::toastMessage, toast, nullptr);
    confirmTimer.startTimer (confirmTimeoutMs);
}

void TITProcessor::registerHistoryCommands()
{
    inputCommands.add (map::CommandId::inputSubmit, [this] (jam::CommandID, std::string_view value)
    {
        git.setCommitMessage (value);
        const auto pendingCommand { static_cast<jam::CommandID> (jam::PropertyConvert::toInt (model->getProperties().getProperty (Id::command))) };

        if (pendingCommand == map::CommandId::amend or pendingCommand == map::CommandId::editCommitMessage)
        {
            jam::Strings lines;

            if (pendingCommand == map::CommandId::amend)
                lines.add (text::Git::addAll);

            lines.add (text::Git::amendCommitFile);

            const auto gitTree { getGitTree() };

            if (jam::PropertyConvert::toInt (gitTree.getProperty (Id::remote)) == map::Remote::hasRemote)
                lines.add (TITGitProcessor::getForceWithLeasePushLine (gitTree));

            runGit (lines);
        }
        else if (pendingCommand == map::CommandId::commitPush)
            runGit ({ text::Git::addAll, text::Git::commitFile, TITGitProcessor::getPushLine (getGitTree()) });
        else
            runGit ({ text::Git::addAll, text::Git::commitFile });
    });

    inputCommands.add (map::CommandId::remoteUrlSubmit, [this] (jam::CommandID, std::string_view value)
    {
        const auto gitTree { getGitTree() };
        const auto pending { static_cast<jam::CommandID> (jam::PropertyConvert::toInt (model->getProperties().getProperty (Id::command))) };
        const auto remoteLine { pending == map::CommandId::switchRemote ? text::Git::remoteSetUrl : text::Git::remoteAdd };
        const auto hasHead { jam::PropertyConvert::toString (gitTree.getProperty (Id::headHash)).isNotEmpty() };

        runGit (TITGitProcessor::getRemoteLines (gitTree, remoteLine, value),
                hasHead ? jam::Strings { TITGitProcessor::getPushLine (gitTree) } : jam::Strings {});
    });

    inputCommands.add (map::CommandId::initialBranchNameSubmit, [this] (jam::CommandID, std::string_view value)
    {
        const auto remoteUrl { jam::String { jam::PropertyConvert::toString (model->getProperties().getProperty (Id::remoteUrl)) }.trim() };

        git.setGitIgnore();
        runGit (TITGitProcessor::getInitLines (value, remoteUrl));
    });

    inputCommands.add (map::CommandId::repositoryNameSubmit, [this] (jam::CommandID, std::string_view value)
    {
        const auto pending { static_cast<jam::CommandID> (jam::PropertyConvert::toInt (model->getProperties().getProperty (Id::command))) };
        const auto nextMode { pending == map::CommandId::cloneSubdir ? map::EditorMode::repositoryUrl : map::EditorMode::initialBranchName };

        git.setRepositoryDirectory (value);
        model->getProperties().setProperty (Id::text,
                                  nextMode == map::EditorMode::initialBranchName ? jam::String { text::Repository::defaultBranch } : jam::String {},
                                  nullptr);
        model->getProperties().setProperty (Id::remoteUrl, jam::String {}, nullptr);
        model->getProperties().setProperty (Id::mode, static_cast<int> (nextMode), nullptr);
    });

    inputCommands.add (map::CommandId::repositoryUrlSubmit, [this] (jam::CommandID, std::string_view value)
    {
        git.setCloneDirectory (value);
        runGit (TITGitProcessor::getCloneLines (value));
    });

    const auto onFocusNext { [this] (jam::CommandID)
    {
        const auto mode { jam::PropertyConvert::toInt (model->getProperties().getProperty (Id::mode)) };
        const auto focused { jam::PropertyConvert::toInt (model->getProperties().getProperty (Id::focusedPane, static_cast<int> (map::Pane::records))) };

        if (mode == map::EditorMode::branchPicker)
        {
            model->getProperties().setProperty (Id::focusedPane, static_cast<int> (focused == map::Pane::records ? map::Pane::text : map::Pane::records), nullptr);
        }
        else if (mode == map::EditorMode::conflictResolve)
        {
            static constexpr int numPanes { static_cast<int> (map::ConflictPane::theirsPreview) + 1 };
            model->getProperties().setProperty (Id::focusedPane, (focused + 1) % numPanes, nullptr);
        }
        else
        {
            const auto isInspect { jam::PropertyConvert::toInt (model->getProperties().getProperty (Id::historyState, static_cast<int> (map::HistoryState::browse))) == map::HistoryState::inspect };

            if (isInspect)
                model->getProperties().setProperty (Id::focusedPane, static_cast<int> (focused == map::Pane::files ? map::Pane::text : map::Pane::files), nullptr);
            else
                model->getProperties().setProperty (Id::focusedPane, static_cast<int> (focused == map::Pane::records ? map::Pane::files : map::Pane::records), nullptr);
        }
    } };

    commands.add (map::CommandId::historyFocusNext, onFocusNext);
    commands.add (map::CommandId::historyTab, onFocusNext);
    commands.add (map::CommandId::searchHistory, [this] (jam::CommandID)
    {
        model->getProperties().setProperty (Id::mode, static_cast<int> (map::EditorMode::search), nullptr);
    });

    commands.add (map::CommandId::searchSubmit, [this] (jam::CommandID)
    {
        const auto filterText { jam::PropertyConvert::toString (model->getProperties().getProperty (Id::filterText)) };

        model->getProperties().setProperty (Id::isFilterLocked, filterText.isNotEmpty(), nullptr);
        model->getProperties().setProperty (Id::mode, static_cast<int> (map::EditorMode::history), nullptr);
    });
    commands.add (map::CommandId::historyToggleAllFiles, [this] (jam::CommandID)
    {
        const auto next { not jam::PropertyConvert::toBool (model->getProperties().getProperty (Id::isAllFilesMode, false)) };

        model->getProperties().setProperty (Id::isAllFilesMode, next, nullptr);

        if (next)
        {
            const auto commit { TITModel::getActiveCommit (model->getProperties()) };

            git.readAllFiles (commit.isValid() ? jam::String { jam::PropertyConvert::toString (commit.getProperty (Id::id)) } : jam::String {});
        }
    });

    commands.add (map::CommandId::historyToggleCompare, [this] (jam::CommandID)
    {
        const auto isCompare { jam::PropertyConvert::toBool (model->getProperties().getProperty (Id::isCompareMode, false)) };
        const auto commit { TITModel::getActiveCommit (model->getProperties()) };

        if (isCompare)
        {
            model->getProperties().setProperty (Id::isCompareMode, false, nullptr);
            model->getProperties().setProperty (Id::compareTarget, jam::String {}, nullptr);
            model->getProperties().setProperty (Id::source, jam::Identifier::toType (Id::history).toString(), nullptr);
        }
        else if (commit.isValid() and jam::PropertyConvert::toString (commit.getProperty (Id::id)).isNotEmpty())
        {
            const auto isDirty { jam::PropertyConvert::toInt (getGitTree().getProperty (Id::workingTree)) == map::WorkingTree::dirty };
            const jam::String hash { jam::PropertyConvert::toString (commit.getProperty (Id::id)) };

            model->getProperties().setProperty (Id::compareTarget, jam::String { isDirty ? text::Reading::unsavedBadge : text::Git::headName }, nullptr);
            model->getProperties().setProperty (Id::isCompareMode, true, nullptr);
            model->getProperties().setProperty (Id::source, jam::Identifier::toType (Id::reading).toString(), nullptr);
            git.readCompare (hash, isDirty);
        }
    });

    commands.add (map::CommandId::historyFileHistory, [this] (jam::CommandID)
    {
        const auto currentPath { jam::PropertyConvert::toString (model->getProperties().getProperty (Id::fileHistoryPath)) };
        const auto file { TITModel::getActiveFile (model->getProperties()) };

        if (currentPath.isNotEmpty())
        {
            model->getProperties().setProperty (Id::fileHistoryPath, jam::String {}, nullptr);
            model->getProperties().setProperty (Id::source, jam::Identifier::toType (Id::history).toString(), nullptr);
        }
        else if (file.isValid() and jam::PropertyConvert::toString (file.getProperty (Id::id)).isNotEmpty())
        {
            const jam::String path { jam::PropertyConvert::toString (file.getProperty (Id::id)) };

            model->getProperties().setProperty (Id::fileHistoryPath, path, nullptr);
            model->getProperties().setProperty (Id::source, jam::Identifier::toType (Id::reading).toString(), nullptr);
            git.readFileHistory (path);
        }
    });

    commands.add (map::CommandId::copyHash, [this] (jam::CommandID)
    {
        const auto focused { jam::PropertyConvert::toInt (model->getProperties().getProperty (Id::focusedPane)) };
        const jam::String value { focused == map::Pane::records ? jam::PropertyConvert::toString (TITModel::getActiveCommit (model->getProperties()).getProperty (Id::shortHash))
                                                                : jam::PropertyConvert::toString (TITModel::getActiveFile (model->getProperties()).getProperty (Id::id)) };

        if (value.isNotEmpty())
            copyToClipboardWithToast (value);
    });

    commands.add (map::CommandId::copyFullHash, [this] (jam::CommandID)
    {
        const auto focused { jam::PropertyConvert::toInt (model->getProperties().getProperty (Id::focusedPane)) };
        const auto commit { TITModel::getActiveCommit (model->getProperties()) };
        const auto value { focused == map::Pane::records ? jam::String { jam::PropertyConvert::toString (commit.getProperty (Id::id)) }
                                                         : jam::String { jam::PropertyConvert::toString (commit.getProperty (Id::shortHash)) } + static_cast<char> (Chars::colon) + jam::String { jam::PropertyConvert::toString (TITModel::getActiveFile (model->getProperties()).getProperty (Id::id)) } };

        if (value.isNotEmpty())
            copyToClipboardWithToast (value);
    });

    const auto onNavigation { [this] (jam::CommandID id)
    {
        model->getProperties().setProperty (Id::navigationCommand, static_cast<int> (id), nullptr);
        model->getProperties().setProperty (Id::navigationSeq, jam::PropertyConvert::toInt (model->getProperties().getProperty (Id::navigationSeq, 0)) + 1, nullptr);
    } };

    for (const auto id : { map::CommandId::historyShrinkLeft, map::CommandId::historyGrowLeft, map::CommandId::historyResetSplit,
                           map::CommandId::historyTop, map::CommandId::historyBottom,
                           map::CommandId::historyHalfPageDown, map::CommandId::historyHalfPageUp,
                           map::CommandId::historyNextHunk, map::CommandId::historyPrevHunk,
                           map::CommandId::historyNextMatch, map::CommandId::historyPrevMatch })
        commands.add (id, onNavigation);

    commands.add (map::CommandId::historyCopyCommit, [this] (jam::CommandID)
    {
        static constexpr std::string_view paragraphSeparator { "\n\n" };
        const auto commit { TITModel::getActiveCommit (model->getProperties()) };
        const jam::String subject { jam::PropertyConvert::toString (commit.getProperty (Id::subject)) };
        const jam::String body { jam::PropertyConvert::toString (commit.getProperty (Id::body)) };
        const auto fullMsg { body.isNotEmpty() ? subject + paragraphSeparator + body : subject };

        if (fullMsg.isNotEmpty())
            copyToClipboardWithToast (fullMsg);
    });
}
jam::TerminalProcessor::Getters& TITProcessor::getVersionGetters (int index) noexcept
{
    return git.versions.at (static_cast<size_t> (jam::clip (index, 0, TITGitProcessor::numVersions - 1))).userInterfaceGetters;
}

jam::Registry::Events& TITProcessor::getVersionEvents (int index) noexcept
{
    return git.versions.at (static_cast<size_t> (jam::clip (index, 0, TITGitProcessor::numVersions - 1))).chainEvents;
}

jam::Properties TITProcessor::getSelectedBranch() const
{
    const auto branches { model->getProperties().getChildWithName (jam::Identifier::toType (Id::branches)) };

    return branches.getChild (jam::PropertyConvert::toInt (branches.getProperty (Id::selectedIndex, 0)));
}

jam::Strings TITProcessor::getConflictLabels() const
{
    const auto gitTree { getGitTree() };
    const jam::String branch { jam::PropertyConvert::toString (gitTree.getProperty (Id::currentBranch)) };
    const jam::String mergeName { jam::PropertyConvert::toString (gitTree.getProperty (Id::mergeName)) };
    const auto isMerging { jam::PropertyConvert::toBool (gitTree.getProperty (Id::isMerging)) };
    const auto isRebasing { jam::PropertyConvert::toBool (gitTree.getProperty (Id::isRebasing)) };
    const auto hasStash { jam::PropertyConvert::toString (gitTree.getProperty (Id::titStash)).isNotEmpty() };

    if (isRebasing)
        return { text::Conflict::ours, text::Conflict::theirs };

    if (hasStash)
        return { TITGitProcessor::formatText (text::Conflict::merged, { branch }),
                 text::Conflict::stashed };

    const auto& incoming { isMerging and mergeName.isNotEmpty() ? mergeName : branch };

    return { TITGitProcessor::formatText (text::Conflict::current, { branch }),
             TITGitProcessor::formatText (text::Conflict::incoming, { incoming }) };
}

void TITProcessor::readSelectedConflictVersions()
{
    const auto conflict { model->getProperties().getChildWithName (jam::Identifier::toType (Id::conflict)) };
    const auto file { conflict.getChild (jam::PropertyConvert::toInt (conflict.getProperty (Id::selectedIndex, 0))) };

    if (file.isValid())
    {
        jam::Strings patchLines;
        jam::Strings fallbackTexts;

        for (int index { 0 }; index < TITGitProcessor::numVersions; ++index)
        {
            const auto version { file.getChild (index) };

            patchLines.add (jam::String { jam::PropertyConvert::toString (version.getProperty (Id::patch)) });
            fallbackTexts.add (jam::String { jam::PropertyConvert::toString (version.getProperty (Id::text)) });
        }

        git.readVersions (patchLines, fallbackTexts);
    }
}

void TITProcessor::registerBranchCommands()
{
    commands.add (map::CommandId::branchPickerAdd, [this] (jam::CommandID)
    {
        model->getProperties().setProperty (Id::text, jam::String {}, nullptr);
        model->getProperties().setProperty (Id::mode, static_cast<int> (map::EditorMode::branchName), nullptr);
    });

    inputCommands.add (map::CommandId::newBranchNameSubmit, [this] (jam::CommandID, std::string_view value)
    {
        const auto quotedValue { jam::String { value }.quoted() };
        const auto checkLine { TITGitProcessor::getLine ({ text::Git::checkBranchName, quotedValue }) };
        const auto createLine { TITGitProcessor::getLine ({ text::Git::createBranch, quotedValue }) };

        runGit ({ checkLine, createLine });
    });

    commands.add (map::CommandId::branchPickerEnter, [this] (jam::CommandID)
    {
        const auto branch { getSelectedBranch() };

        if (branch.isValid())
        {
            const jam::String name { jam::PropertyConvert::toString (branch.getProperty (Id::id)) };
            const auto gitTree { getGitTree() };

            if (jam::PropertyConvert::toInt (branch.getProperty (Id::isCurrent, 0)) != 0)
            {
                model->getProperties().setProperty (Id::mode, static_cast<int> (map::EditorMode::menuConfig), nullptr);
            }
            else if (jam::PropertyConvert::toInt (gitTree.getProperty (Id::workingTree)) == map::WorkingTree::dirty)
            {
                setConfirmation (map::CommandId::branchPickerEnter, map::Confirmation::branchSwitchDirty,
                                 { name }, {}, true);
            }
            else if (jam::PropertyConvert::toBool (gitTree.getProperty (Id::isDetached)))
            {
                runGit (TITGitProcessor::getReturnLines (gitTree, name));
            }
            else
            {
                runGit (jam::Strings { TITGitProcessor::getLine ({ text::Git::switchBranch, name.quoted() }) });
            }
        }
    });

    confirmedCommands.add (map::CommandId::branchPickerEnter, [this] (jam::CommandID, int result)
    {
        const auto branch { getSelectedBranch() };

        if (branch.isValid())
        {
            const jam::String name { jam::PropertyConvert::toString (branch.getProperty (Id::id)) };
            const auto gitTree { getGitTree() };
            const auto switchLine { TITGitProcessor::getLine ({ text::Git::switchBranch, name.quoted() }) };

            if (result == primaryResult)
                runGit (TITGitProcessor::getDirtyLines (jam::Strings { switchLine }), TITGitProcessor::getDirtyMarkerLines (gitTree));
            else if (result == secondaryResult)
                runGit (TITGitProcessor::getDiscardLines (gitTree, jam::Strings { switchLine }));
        }
    });

    commands.add (map::CommandId::branchPickerMerge, [this] (jam::CommandID)
    {
        const auto branch { getSelectedBranch() };

        if (branch.isValid() and jam::PropertyConvert::toInt (branch.getProperty (Id::isCurrent, 0)) == 0)
        {
            const jam::String selected { jam::PropertyConvert::toString (branch.getProperty (Id::id)) };
            const auto gitTree { getGitTree() };
            const jam::String current { jam::PropertyConvert::toString (gitTree.getProperty (Id::currentBranch)) };
            const auto isDirty { jam::PropertyConvert::toInt (gitTree.getProperty (Id::workingTree)) == map::WorkingTree::dirty };

            if (isDirty)
                setConfirmation (map::CommandId::branchPickerMerge, map::Confirmation::mergeBranchDirty, {}, {}, true);
            else
                setConfirmation (map::CommandId::branchPickerMerge, map::Confirmation::mergeBranch,
                                 {}, { selected, current });
        }
    });

    confirmedCommands.add (map::CommandId::branchPickerMerge, [this] (jam::CommandID, int result)
    {
        const auto branch { getSelectedBranch() };

        if (branch.isValid())
        {
            const jam::String name { jam::PropertyConvert::toString (branch.getProperty (Id::id)) };
            const auto gitTree { getGitTree() };
            const auto mergeLine { TITGitProcessor::getLine ({ text::Git::merge, name.quoted() }) };
            const auto isDirty { jam::PropertyConvert::toInt (gitTree.getProperty (Id::workingTree)) == map::WorkingTree::dirty };

            if (result == primaryResult)
                runGit (isDirty ? TITGitProcessor::getDirtyLines (jam::Strings { mergeLine }) : jam::Strings { mergeLine },
                        isDirty ? TITGitProcessor::getDirtyMarkerLines (gitTree) : jam::Strings {});
            else if (result == secondaryResult and isDirty)
                runGit (TITGitProcessor::getDiscardLines (gitTree, jam::Strings { mergeLine }));
        }
    });

    commands.add (map::CommandId::branchPickerRebase, [this] (jam::CommandID)
    {
        const auto branch { getSelectedBranch() };

        if (branch.isValid() and jam::PropertyConvert::toInt (branch.getProperty (Id::isCurrent, 0)) == 0)
        {
            if (jam::PropertyConvert::toInt (branch.getProperty (Id::pushedCount, 0)) > 0)
            {
                model->getProperties().setProperty (Id::message, jam::String { text::Footer::pushedCommits }, nullptr);
            }
            else
            {
                const jam::String selected { jam::PropertyConvert::toString (branch.getProperty (Id::id)) };
                const auto gitTree { getGitTree() };
                const jam::String current { jam::PropertyConvert::toString (gitTree.getProperty (Id::currentBranch)) };
                const auto isDirty { jam::PropertyConvert::toInt (gitTree.getProperty (Id::workingTree)) == map::WorkingTree::dirty };

                if (isDirty)
                    setConfirmation (map::CommandId::branchPickerRebase, map::Confirmation::rebaseBranchDirty, {}, {}, true);
                else
                    setConfirmation (map::CommandId::branchPickerRebase, map::Confirmation::rebaseBranch,
                                     {}, { current, selected });
            }
        }
    });

    confirmedCommands.add (map::CommandId::branchPickerRebase, [this] (jam::CommandID, int result)
    {
        const auto branch { getSelectedBranch() };

        if (branch.isValid())
        {
            const jam::String name { jam::PropertyConvert::toString (branch.getProperty (Id::id)) };
            const auto gitTree { getGitTree() };
            const auto rebaseLine { TITGitProcessor::getLine ({ text::Git::rebase, name.quoted() }) };
            const auto isDirty { jam::PropertyConvert::toInt (gitTree.getProperty (Id::workingTree)) == map::WorkingTree::dirty };

            if (result == primaryResult)
                runGit (isDirty ? TITGitProcessor::getDirtyLines (jam::Strings { rebaseLine }) : jam::Strings { rebaseLine },
                        isDirty ? TITGitProcessor::getDirtyMarkerLines (gitTree) : jam::Strings {});
            else if (result == secondaryResult and isDirty)
                runGit (TITGitProcessor::getDiscardLines (gitTree, jam::Strings { rebaseLine }));
        }
    });

    commands.add (map::CommandId::branchPickerDelete, [this] (jam::CommandID)
    {
        const auto branch { getSelectedBranch() };

        if (branch.isValid() and jam::PropertyConvert::toInt (branch.getProperty (Id::isCurrent, 0)) == 0)
        {
            const jam::String name { jam::PropertyConvert::toString (branch.getProperty (Id::id)) };
            setConfirmation (map::CommandId::branchPickerDelete, map::Confirmation::branchDelete,
                             { name });
        }
    });

    confirmedCommands.add (map::CommandId::branchPickerDelete, [this] (jam::CommandID, int result)
    {
        const auto branch { getSelectedBranch() };

        if (result == primaryResult and branch.isValid())
        {
            const jam::String name { jam::PropertyConvert::toString (branch.getProperty (Id::id)) };
            runGit (jam::Strings { TITGitProcessor::getLine ({ text::Git::deleteBranch, name.quoted() }) });
        }
    });
}

void TITProcessor::registerConflictCommands()
{
    commands.add (map::CommandId::conflictSpace, [this] (jam::CommandID)
    {
        const auto pane { jam::PropertyConvert::toInt (model->getProperties().getProperty (Id::focusedPane)) };

        if (pane == map::ConflictPane::oursFiles or pane == map::ConflictPane::theirsFiles)
        {
            const auto conflict { model->getProperties().getChildWithName (jam::Identifier::toType (Id::conflict)) };
            auto file { conflict.getChild (jam::PropertyConvert::toInt (conflict.getProperty (Id::selectedIndex, 0))) };
            static constexpr int oursVersionIndex { 0 };
            static constexpr int theirsVersionIndex { 1 };
            const auto versionIndex { pane == map::ConflictPane::oursFiles ? oursVersionIndex : theirsVersionIndex };

            if (file.isValid())
            {
                const auto currentChoice { jam::PropertyConvert::toInt (file.getProperty (Id::selectedIndex, TITGitProcessor::noVersion)) };
                const auto nextChoice { currentChoice == versionIndex ? TITGitProcessor::noVersion : versionIndex };

                file.setProperty (Id::selectedIndex, nextChoice, nullptr);

                if (nextChoice != TITGitProcessor::noVersion)
                {
                    const jam::String label { jam::PropertyConvert::toString (file.getChild (versionIndex).getProperty (Id::title)) };
                    const jam::String filePath { jam::PropertyConvert::toString (file.getProperty (Id::value)) };
                    const auto toast { TITGitProcessor::formatText (text::Footer::marked, { filePath, label }) };

                    model->getProperties().setProperty (Id::toastMessage, toast, nullptr);
                    confirmTimer.startTimer (confirmTimeoutMs);
                }
            }
        }
    });

    commands.add (map::CommandId::conflictEnter, [this] (jam::CommandID)
    {
        const auto conflict { model->getProperties().getChildWithName (jam::Identifier::toType (Id::conflict)) };
        const auto allMarked { conflict.getNumChildren() > 0
                               and std::all_of (conflict.begin(), conflict.end(), [] (const jam::Properties& file)
                               {
                                   return jam::PropertyConvert::toInt (file.getProperty (Id::selectedIndex, TITGitProcessor::noVersion)) != TITGitProcessor::noVersion;
                               }) };

        if (not allMarked)
            model->getProperties().setProperty (Id::message, jam::String { text::Footer::conflictMarkAll }, nullptr);
        else
            runGit (TITGitProcessor::getConflictLines (getGitTree(), conflict));
    });
}

void TITProcessor::registerRebaseCommands()
{
    static constexpr int moveDownDelta { 1 };
    static constexpr int moveUpDelta { -1 };

    commands.add (map::CommandId::rebaseInteractive, [this] (jam::CommandID)
    {
        const auto gitTree { getGitTree() };
        const auto isPinned { jam::PropertyConvert::toInt (gitTree.getProperty (Id::operation)) == map::Operation::pinned };
        const auto isDirty { jam::PropertyConvert::toInt (gitTree.getProperty (Id::workingTree)) == map::WorkingTree::dirty };
        const auto hasUpstream { jam::PropertyConvert::toBool (gitTree.getProperty (Id::hasUpstream)) };
        const auto ahead { jam::PropertyConvert::toInt (gitTree.getProperty (Id::commitsAhead, 0)) };

        if (not isPinned)
        {
            if (isDirty)
            {
                model->getProperties().setProperty (Id::message, jam::String { text::Footer::commitFirst }, nullptr);
            }
            else if (hasUpstream and ahead <= 0)
            {
                model->getProperties().setProperty (Id::message, jam::String { text::Footer::noUnpushedCommits }, nullptr);
            }
            else
            {
                git.readRebase (TITGitProcessor::getRebaseRange (gitTree));
                model->getProperties().setProperty (Id::mode, static_cast<int> (map::EditorMode::rebaseList), nullptr);
            }
        }
    });

    commands.add (map::CommandId::rebaseSquash, [this] (jam::CommandID) { git.setRebaseAction (text::Rebase::squash); });
    commands.add (map::CommandId::rebaseFixup, [this] (jam::CommandID) { git.setRebaseAction (text::Rebase::fixup); });
    commands.add (map::CommandId::rebaseDrop, [this] (jam::CommandID) { git.setRebaseAction (text::Rebase::drop); });
    commands.add (map::CommandId::rebaseMoveDown, [this] (jam::CommandID) { git.moveRebaseCommit (moveDownDelta); });
    commands.add (map::CommandId::rebaseMoveUp, [this] (jam::CommandID) { git.moveRebaseCommit (moveUpDelta); });
    commands.add (map::CommandId::rebaseReword, [this] (jam::CommandID)
    {
        const auto rebase { model->getProperties().getChildWithName (jam::Identifier::toType (Id::rebase)) };

        if (rebase.getNumChildren() > 0)
        {
            const auto existingText { jam::PropertyConvert::toString (rebase.getChild (jam::PropertyConvert::toInt (rebase.getProperty (Id::selectedIndex, 0))).getProperty (Id::text)) };
            model->getProperties().setProperty (Id::text, existingText, nullptr);
            model->getProperties().setProperty (Id::mode, static_cast<int> (map::EditorMode::rebaseReword), nullptr);
        }
    });

    inputCommands.add (map::CommandId::rewordSubmit, [this] (jam::CommandID, std::string_view value)
    {
        git.setRebaseMessage (value);
        model->getProperties().setProperty (Id::mode, static_cast<int> (map::EditorMode::rebaseList), nullptr);
    });

    commands.add (map::CommandId::rebaseApply, [this] (jam::CommandID)
    {
        const auto count { model->getProperties().getChildWithName (jam::Identifier::toType (Id::rebase)).getNumChildren() };

        if (count > 0)
        {
            const jam::String countText { count };
            setConfirmation (map::CommandId::rebaseApply, map::Confirmation::rebaseInteractive,
                             {}, { countText });
        }
    });

    confirmedCommands.add (map::CommandId::rebaseApply, [this] (jam::CommandID, int result)
    {
        if (result == primaryResult)
        {
            git.setRebaseFiles();
            runGit (jam::Strings { TITGitProcessor::getRebaseLine (getGitTree()) });
        }
    });
}

void TITProcessor::registerSetupCommands()
{
    commands.add (map::CommandId::setupWizardEnter, [this] (jam::CommandID)
    {
        const auto step { jam::PropertyConvert::toInt (model->getProperties().getProperty (Id::setupStep, static_cast<int> (map::SetupStep::welcome))) };
        const auto env { jam::PropertyConvert::toInt (getGitTree().getProperty (Id::gitEnvironment, static_cast<int> (map::GitEnvironment::ready))) };

        static const auto stepActions ([]
        {
            jam::Function::Map<int, jam::Function::pointerCapacity, void (TITProcessor&, int)> map;

            map.add (map::SetupStep::welcome, [] (int, TITProcessor& self, int gitEnv)
            {
                if (gitEnv == map::GitEnvironment::needsSetup)
                {
                    self.model->getProperties().setProperty (Id::setupStep, static_cast<int> (map::SetupStep::email), nullptr);
                    self.model->getProperties().setProperty (Id::mode, static_cast<int> (map::EditorMode::email), nullptr);
                }
                else
                {
                    self.model->getProperties().setProperty (Id::setupStep, static_cast<int> (map::SetupStep::prerequisites), nullptr);
                }
            });

            map.add (map::SetupStep::prerequisites, [] (int, TITProcessor& self, int gitEnv)
            {
                if (gitEnv == map::GitEnvironment::needsSetup)
                {
                    self.model->getProperties().setProperty (Id::setupStep, static_cast<int> (map::SetupStep::email), nullptr);
                    self.model->getProperties().setProperty (Id::mode, static_cast<int> (map::EditorMode::email), nullptr);
                }
                else
                {
                    self.git.update();
                }
            });

            map.add (map::SetupStep::displayKey, [] (int, TITProcessor& self, int)
            {
                self.model->getProperties().setProperty (Id::setupStep, static_cast<int> (map::SetupStep::complete), nullptr);
            });

            map.add (map::SetupStep::complete, [] (int, TITProcessor& self, int)
            {
                self.model->getProperties().setProperty (Id::mode, static_cast<int> (map::EditorMode::startup), nullptr);
                self.git.update();
            });

            map.add (map::SetupStep::error, [] (int, TITProcessor& self, int)
            {
                self.model->getProperties().setProperty (Id::message, jam::String {}, nullptr);
                self.model->getProperties().setProperty (Id::setupStep, static_cast<int> (map::SetupStep::email), nullptr);
                self.model->getProperties().setProperty (Id::text, jam::String {}, nullptr);
                self.model->getProperties().setProperty (Id::mode, static_cast<int> (map::EditorMode::email), nullptr);
            });

            return map;
        }());

        if (stepActions.contains (step))
            stepActions.get (step, *this, env);
    });

    inputCommands.add (map::CommandId::emailSubmit, [this] (jam::CommandID, std::string_view value)
    {
        model->getProperties().setProperty (Id::message, jam::String {}, nullptr);
        model->getProperties().setProperty (Id::setupStep, static_cast<int> (map::SetupStep::generate), nullptr);
        model->getProperties().setProperty (Id::mode, static_cast<int> (map::EditorMode::setupWizard), nullptr);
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

    const auto isEnabled { jam::PropertyConvert::toBool (config->getPreference (Id::autoUpdate)) };
    const auto mode { jam::PropertyConvert::toInt (model->getProperties().getProperty (Id::mode)) };
    const auto isBusy { jam::PropertyConvert::toBool (model->getProperties().getProperty (Id::isRunning))
                        or jam::PropertyConvert::toBool (model->getProperties().getProperty (Id::isUpdating)) };
    const auto hasRemote { jam::PropertyConvert::toInt (getGitTree().getProperty (Id::remote)) == map::Remote::hasRemote };

    if (isEnabled and not isBusy and hasRemote and autoUpdateModes.contains (mode))
    {
        const auto now { jam::Time::currentTimeMillis() };
        const auto lastActivity { jam::PropertyConvert::toInt64 (model->getProperties().getProperty (Id::lastActivity, int64_t { 0 })) };
        const auto intervalMinutes { std::max (minUpdateInterval, jam::PropertyConvert::toInt (config->getPreference (Id::updateInterval))) };

        if (now - lastActivity >= idleThresholdMs and now - lastAutoUpdateMs >= static_cast<int64_t> (intervalMinutes) * msPerMinute)
        {
            lastAutoUpdateMs = now;
            git.update();
        }
    }
}