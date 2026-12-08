#include "TITProcessor.h"
#include "TITView.h"

static jam::String getOperationText (const juce::ValueTree& git)
{
    static constexpr std::array texts {
        text::Header::notRepo, text::Header::ready, text::Header::merging, text::Header::conflicted,
        text::Header::rebasing, text::Header::timeTravel, text::Header::dirtyOperation, text::Header::ready, text::Header::pinnedAt
    };

    const auto operation { static_cast<int> (git.getProperty (Id::operation.toJuceIdentifier())) };

    if (operation == map::Operation::timeTraveling and static_cast<bool> (git.getProperty (Id::isDetached.toJuceIdentifier())) and not static_cast<bool> (git.getProperty (Id::isTitTimeTravel.toJuceIdentifier())))
        return jam::String { text::Header::detached };

    if (operation == map::Operation::pinned)
        return jam::String { texts.at (static_cast<size_t> (operation)) } + jam::String::charToString (Chars::space) + jam::String { git.getProperty (Id::currentHash.toJuceIdentifier()).toString() };

    return jam::String { texts.at (static_cast<size_t> (operation)) };
}

static jam::String getBranchText (const juce::ValueTree& git)
{
    if (static_cast<bool> (git.getProperty (Id::isDetached.toJuceIdentifier())) and not static_cast<bool> (git.getProperty (Id::isTitTimeTravel.toJuceIdentifier())))
        return jam::String { git.getProperty (Id::currentHash.toJuceIdentifier()).toString() };

    const jam::String branch { git.getProperty (Id::currentBranch.toJuceIdentifier()).toString() };

    return jam::String { text::Header::branchMark } + jam::String::charToString (Chars::space)
           + (branch.isNotEmpty() ? branch : jam::String { text::Header::notAvailable });
}

static jam::String getRemoteText (const juce::ValueTree& git)
{
    const jam::String remoteUrl { git.getProperty (Id::remoteUrl.toJuceIdentifier()).toString() };

    if (remoteUrl.isEmpty())
        return jam::String { text::Header::noRemote };

    return jam::String { text::Header::remoteMark } + jam::String::charToString (Chars::space) + remoteUrl;
}

static jam::String getWorkingTreeText (const juce::ValueTree& git)
{
    if (static_cast<int> (git.getProperty (Id::workingTree.toJuceIdentifier())) != map::WorkingTree::dirty)
        return jam::String { text::Header::clean };

    const auto count { static_cast<int> (git.getProperty (Id::modifiedCount.toJuceIdentifier())) };

    if (count > 0)
        return jam::String { text::Header::dirty } + jam::String::charToString (Chars::space)
               + jam::String { text::Header::modifiedMark } + jam::String::charToString (Chars::space) + jam::String { count };

    return jam::String { text::Header::dirty };
}

static jam::String getTimelineText (const juce::ValueTree& git)
{
    const auto space { jam::String::charToString (Chars::space) };

    if (static_cast<int> (git.getProperty (Id::operation.toJuceIdentifier())) == map::Operation::timeTraveling)
        return jam::String { text::Header::detachedAt } + space + jam::String { git.getProperty (Id::currentHash.toJuceIdentifier()).toString() };

    const auto ahead { static_cast<int> (git.getProperty (Id::commitsAhead.toJuceIdentifier())) };
    const auto behind { static_cast<int> (git.getProperty (Id::commitsBehind.toJuceIdentifier())) };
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

    return texts.at (static_cast<size_t> (static_cast<int> (git.getProperty (Id::timeline.toJuceIdentifier()))));
}

static jam::String getTimelineDescription (const juce::ValueTree& git)
{
    const auto space { jam::String::charToString (Chars::space) };

    if (static_cast<int> (git.getProperty (Id::operation.toJuceIdentifier())) == map::Operation::timeTraveling)
    {
        if (static_cast<bool> (git.getProperty (Id::isTitTimeTravel.toJuceIdentifier())))
            return jam::String { text::Header::viewingCommit } + space
                   + jam::String { juce::Time::fromISO8601 (git.getProperty (Id::commitDate.toJuceIdentifier()).toString()).formatted (text::Header::commitDateFormat) };

        return jam::String { text::Header::notOnBranch };
    }

    const auto ahead { static_cast<int> (git.getProperty (Id::commitsAhead.toJuceIdentifier())) };
    const auto behind { static_cast<int> (git.getProperty (Id::commitsBehind.toJuceIdentifier())) };
    const auto hasRemote { static_cast<int> (git.getProperty (Id::remote.toJuceIdentifier())) == map::Remote::hasRemote };
    const std::array<jam::String, 5> texts {
        jam::String { hasRemote ? text::Header::remoteNoCommits : text::Header::noRemoteDescription },
        jam::String { text::Header::inSyncDescription },
        jam::String { ahead } + space + jam::String { text::Header::aheadDescription },
        jam::String { behind } + space + jam::String { text::Header::behindDescription },
        jam::String { ahead } + jam::String { text::Header::divergedAheadMark } + space
            + jam::String { behind } + jam::String { text::Header::divergedBehindMark }
    };
    return texts.at (static_cast<size_t> (static_cast<int> (git.getProperty (Id::timeline.toJuceIdentifier()))));
}

static jam::String getLfsText (const juce::ValueTree& git)
{
    if (not static_cast<bool> (git.getProperty (Id::isUsingLfs.toJuceIdentifier())))
        return {};

    return jam::String { static_cast<bool> (git.getProperty (Id::isLfsReady.toJuceIdentifier())) ? text::Header::lfs : text::Header::lfsNotReady };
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
        map.add (map::EditorMode::console, [] (int, const juce::ValueTree& s) { return not static_cast<bool> (s.getProperty (Id::isRunning.toJuceIdentifier())); });
        map.add (map::EditorMode::history, [] (int, const juce::ValueTree& s) { return static_cast<int> (s.getProperty (Id::historyState.toJuceIdentifier(), static_cast<int> (map::HistoryState::browse))) == map::HistoryState::inspect; });
        map.add (map::EditorMode::conflictResolve, [] (int, const juce::ValueTree& s) { return static_cast<int> (s.getProperty (Id::focusedPane.toJuceIdentifier())) != map::ConflictPane::files; });
        map.add (map::EditorMode::branchPicker, [] (int, const juce::ValueTree& s)
        {
            const auto branches { s.getChildWithName (jam::Identifier::toType (Id::branches).toJuceIdentifier()) };
            return static_cast<bool> (branches.getChild (static_cast<int> (branches.getProperty (Id::selectedIndex.toJuceIdentifier()))).getProperty (Id::isCurrent.toJuceIdentifier()));
        });
        auto isInvalidUrl = [] (int, const juce::ValueTree& s)
        {
            return not TITGitProcessor::isValidUrl (jam::Strings::getView (s.getProperty (Id::text.toJuceIdentifier()).toString()));
        };
        map.add (map::EditorMode::repositoryUrl, isInvalidUrl);
        map.add (map::EditorMode::remoteUrl, isInvalidUrl);
        map.add (map::EditorMode::initialBranchName, [] (int, const juce::ValueTree& s)
        {
            const auto remote { s.getProperty (Id::remoteUrl.toJuceIdentifier()).toString().trim() };
            return remote.isNotEmpty() and not TITGitProcessor::isValidUrl (jam::Strings::getView (remote));
        });
        return map;
    }());

    const auto mode { static_cast<int> (state.getProperty (Id::mode.toJuceIdentifier())) };

    if (hints.contains (mode))
        return hints.at (mode).at (alternates.contains (mode) and alternates.get (mode, state) ? 1 : 0);

    return {};
}

static void setHeaderRow (juce::ValueTree& headerTree, const jam::Identifier& rowId,
                          std::string_view left, std::string_view right)
{
    if (auto row { headerTree.getChildWithName (jam::Identifier::toType (rowId).toJuceIdentifier()) }; row.isValid())
    {
        row.setProperty (Id::left.toJuceIdentifier(), jam::String { left }.toJuceString(), nullptr);
        row.setProperty (Id::right.toJuceIdentifier(), jam::String { right }.toJuceString(), nullptr);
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

    directory.getChildFile (files::gitDirectory.toString().toJuceString()).getChildFile (files::indexLock.toString().toJuceString()).deleteFile();
    config->loadFromPath();
    jam::TerminalAppProcessor::prepare();
    git.prepare();
    model->state.setProperty (Id::directory.toJuceIdentifier(), directory.getFullPathName(), nullptr);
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

jam::TerminalProcessor::Getters& TITProcessor::getConsoleGetters() noexcept
{
    return git.console.userInterfaceGetters;
}

jam::Registry::Events& TITProcessor::getConsoleEvents() noexcept
{
    return git.console.chainEvents;
}

juce::ValueTree TITProcessor::getGitTree() const
{
    return model->state.getChildWithName (jam::Identifier::toType (Id::git).toJuceIdentifier());
}

void TITProcessor::runGit (const jam::Strings& commandLines, const jam::Strings& fallbackCommandLines)
{
    model->state.setProperty (Id::mode.toJuceIdentifier(), static_cast<int> (map::EditorMode::console), nullptr);
    git.run (commandLines, fallbackCommandLines);
}

static std::string_view getInputError (juce::CommandID commandId, std::string_view value)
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

    if (value.empty() and emptyErrors.contains (commandId)) return emptyErrors.at (commandId);

    static const auto formatErrors ([]
    {
        jam::Function::Map<juce::CommandID, jam::Function::pointerCapacity, std::string_view (std::string_view)> map;
        auto urlError = [] (juce::CommandID, std::string_view s) -> std::string_view { return TITGitProcessor::isValidUrl (s) ? std::string_view {} : text::Repository::urlInvalid; };
        auto branchError = [] (juce::CommandID, std::string_view s) -> std::string_view { return TITGitProcessor::isValidBranchName (s) ? std::string_view {} : text::Repository::branchNameInvalid; };
        map.add (map::CommandId::remoteUrlSubmit, urlError);
        map.add (map::CommandId::repositoryUrlSubmit, urlError);
        map.add (map::CommandId::initialBranchNameSubmit, branchError);
        map.add (map::CommandId::newBranchNameSubmit, branchError);
        map.add (map::CommandId::emailSubmit, [] (juce::CommandID, std::string_view s) -> std::string_view { return s.find (text::Setup::emailMark) != std::string_view::npos and s.find (text::Setup::domainMark) != std::string_view::npos ? std::string_view {} : text::Setup::emailInvalid; });
        return map;
    }());

    if (formatErrors.contains (commandId)) return formatErrors.get (commandId, value);
    return {};
}

void TITProcessor::performInput (juce::CommandID commandId, std::string_view text)
{
    if (inputCommands.contains (commandId))
    {
        auto error { getInputError (commandId, text) };

        if (error.empty() and commandId == map::CommandId::initialBranchNameSubmit)
        {
            const auto remote { jam::String { model->state.getProperty (Id::remoteUrl.toJuceIdentifier()).toString() }.trim() };

            if (remote.isNotEmpty() and not TITGitProcessor::isValidUrl (remote))
                error = text::Repository::urlInvalid;
        }

        if (error.empty())
            inputCommands.get (commandId, text);
        else
            setAlert (text::Footer::invalidInput, error);
    }
}
static jam::String getShortcut (const juce::ValueTree& state, int commandId)
{
    if (commandId == map::CommandId::cancel) return {};

    static const jam::HashMap<int, int> aliases {
        { map::CommandId::pushAutoSync, map::CommandId::push },
        { map::CommandId::removeRemote, map::CommandId::addRemote },
        { map::CommandId::pullRebase, map::CommandId::addRemote },
    };
    const auto keyCommandId { aliases.contains (commandId) ? aliases.at (commandId) : commandId };
    const jam::SharedInstance<map::CommandId> commandIds { std::in_place };
    const auto keys { state.getChildWithName (jam::Identifier::toType (Id::keys).toJuceIdentifier()) };
    const auto entry { keys.getChildWithName (jam::Identifier::toType (commandIds->get (keyCommandId)).toJuceIdentifier()) };

    return jam::String { entry.getProperty (Id::value.toJuceIdentifier()).toString() };
}

static void addMenuItem (juce::ValueTree& menuTree, const jam::ConfigDocument& menuDoc,
                         const char* key, int commandId, bool isEnabled = true, std::string_view valueSuffix = {},
                         std::string_view labelOverride = {})
{
    static constexpr std::string_view emptyEmojiPadding { "  " };
    const auto& rows { menuDoc.getConfigRows (jam::String::toScreamingSnakeCase (key)) };

    if (const auto* row { rows.isEmpty() ? nullptr : rows[0] }; row != nullptr)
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

        menuTree.appendChild (juce::ValueTree { jam::Identifier::toType (Id::item).toJuceIdentifier(),
                                                { { Id::id.toJuceIdentifier(), juce::String::fromUTF8 (key) },
                                                  { Id::command.toJuceIdentifier(), commandId },
                                                  { Id::text.toJuceIdentifier(), text.toJuceString() },
                                                  { Id::isEnabled.toJuceIdentifier(), isEnabled } } },
                              nullptr);
    }
}

static void addMenuSeparator (juce::ValueTree& menuTree)
{
    if (menuTree.getNumChildren() > 0)
        menuTree.appendChild (juce::ValueTree { jam::Identifier::toType (Id::separator).toJuceIdentifier() }, nullptr);
}

static void addNormalMenuItems (juce::ValueTree& menuTree, const jam::ConfigDocument& menuDoc, const juce::ValueTree& state)
{
    const auto git { state.getChildWithName (jam::Identifier::toType (Id::git).toJuceIdentifier()) };
    const auto isDirty { static_cast<int> (git.getProperty (Id::workingTree.toJuceIdentifier())) == map::WorkingTree::dirty };
    const auto hasRemote { static_cast<int> (git.getProperty (Id::remote.toJuceIdentifier())) == map::Remote::hasRemote };
    const auto timeline { static_cast<int> (git.getProperty (Id::timeline.toJuceIdentifier())) };
    const auto isCacheReady { static_cast<bool> (state.getProperty (Id::isCacheReady.toJuceIdentifier())) };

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
    const auto mode { static_cast<int> (model->state.getProperty (Id::mode.toJuceIdentifier())) };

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
        const auto isCurrent { static_cast<int> (getSelectedBranch().getProperty (Id::isCurrent.toJuceIdentifier(), 0)) != 0 };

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
    const auto menuTree { model->state.getChildWithName (jam::Identifier::toType (Id::menu).toJuceIdentifier()) };

    return std::any_of (menuTree.begin(), menuTree.end(), [effectiveId] (const juce::ValueTree& item)
    {
        return static_cast<int> (item.getProperty (Id::command.toJuceIdentifier(), 0)) == effectiveId
               and static_cast<bool> (item.getProperty (Id::isEnabled.toJuceIdentifier(), true));
    });
}

juce::CommandID TITProcessor::getCommandId (juce::CommandID commandId) const
{
    const auto gitTree { model->state.getChildWithName (jam::Identifier::toType (Id::git).toJuceIdentifier()) };
    const auto mode { static_cast<int> (model->state.getProperty (Id::mode.toJuceIdentifier())) };
    const auto hasRemote { static_cast<int> (gitTree.getProperty (Id::remote.toJuceIdentifier())) == map::Remote::hasRemote };
    const auto isDirty { static_cast<int> (gitTree.getProperty (Id::workingTree.toJuceIdentifier())) == map::WorkingTree::dirty };

    if (commandId == map::CommandId::commitPush or commandId == map::CommandId::push)
        return isDirty ? map::CommandId::commitPush
                       : (static_cast<int> (gitTree.getProperty (Id::timeline.toJuceIdentifier())) == map::Timeline::diverged ? map::CommandId::pushAutoSync : map::CommandId::push);

    if (commandId == map::CommandId::addRemote and hasRemote)
        return mode == map::EditorMode::menuConfig ? map::CommandId::removeRemote : map::CommandId::pullRebase;

    return commandId;
}

static jam::String formatText (std::string_view pattern, std::initializer_list<std::string_view> args)
{
    static constexpr std::string_view placeholder { "%s" };
    jam::String result;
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
    const auto titleText { titleArgs.size() > 0 ? formatText (map::confirmationTitle[dialog], titleArgs) : jam::String {} };
    const auto explanationText { explanationArgs.size() > 0 ? formatText (map::confirmationExplanation[dialog], explanationArgs) : jam::String {} };
    const auto titleView { titleArgs.size() > 0 ? std::string_view { titleText } : std::string_view { map::confirmationTitle[dialog] } };
    const auto explanationView { explanationArgs.size() > 0 ? std::string_view { explanationText } : std::string_view { map::confirmationExplanation[dialog] } };

    juce::ValueTree confirmation { jam::Identifier::toType (Id::confirmation).toJuceIdentifier(),
                                   { { Id::command.toJuceIdentifier(), static_cast<int> (commandId) },
                                     { Id::mode.toJuceIdentifier(), static_cast<int> (model->state.getProperty (Id::mode.toJuceIdentifier())) },
                                     { Id::title.toJuceIdentifier(), jam::String { titleView }.toJuceString() },
                                     { Id::description.toJuceIdentifier(), jam::String { explanationView }.toJuceString() },
                                     { Id::yes.toJuceIdentifier(), juce::String::fromUTF8 (map::confirmationYes[dialog]) },
                                     { Id::no.toJuceIdentifier(), juce::String::fromUTF8 (map::confirmationNo[dialog]) } } };

    if (hasCancel)
        confirmation.setProperty (Id::cancel.toJuceIdentifier(), juce::String::fromUTF8 (text::Footer::cancel), nullptr);

    model->setChild (confirmation);
    model->state.setProperty (Id::mode.toJuceIdentifier(), static_cast<int> (map::EditorMode::confirmation), nullptr);
}

void TITProcessor::setAlert (std::string_view title, std::string_view description)
{
    juce::ValueTree confirmation { jam::Identifier::toType (Id::confirmation).toJuceIdentifier(),
                                   { { Id::command.toJuceIdentifier(), 0 },
                                     { Id::mode.toJuceIdentifier(), static_cast<int> (model->state.getProperty (Id::mode.toJuceIdentifier())) },
                                     { Id::title.toJuceIdentifier(), jam::String { title }.toJuceString() },
                                     { Id::description.toJuceIdentifier(), jam::String { description }.toJuceString() },
                                     { Id::yes.toJuceIdentifier(), juce::String::fromUTF8 (text::Footer::ok) } } };

    model->setChild (confirmation);
    model->state.setProperty (Id::mode.toJuceIdentifier(), static_cast<int> (map::EditorMode::confirmation), nullptr);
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
    auto confirmation { model->state.getChildWithName (jam::Identifier::toType (Id::confirmation).toJuceIdentifier()) };

    if (confirmation.isValid())
    {
        const auto commandId { static_cast<juce::CommandID> (static_cast<int> (confirmation.getProperty (Id::command.toJuceIdentifier()))) };
        const auto previousMode { static_cast<int> (confirmation.getProperty (Id::mode.toJuceIdentifier())) };

        model->state.removeChild (confirmation, nullptr);
        model->state.setProperty (Id::mode.toJuceIdentifier(), previousMode, nullptr);

        if (confirmedCommands.contains (commandId))
            confirmedCommands.get (commandId, returnValue);
    }
}

void TITProcessor::systemRequestedQuit()
{
    if (static_cast<bool> (model->state.getProperty (Id::isRunning.toJuceIdentifier())))
    {
        model->state.setProperty (Id::message.toJuceIdentifier(), juce::String::fromUTF8 (text::Footer::operationInProgress), nullptr);
    }
    else if (static_cast<bool> (model->state.getProperty (Id::isQuitConfirmActive.toJuceIdentifier())))
    {
        resetConfirmations();
        jam::TerminalAppProcessor::systemRequestedQuit();
    }
    else
    {
        model->state.setProperty (Id::isQuitConfirmActive.toJuceIdentifier(), true, nullptr);
        startTimer (confirmTimerId, confirmTimeoutMs);
    }
}

void TITProcessor::resetConfirmations()
{
    stopTimer (confirmTimerId);
    model->state.setProperty (Id::isQuitConfirmActive.toJuceIdentifier(), false, nullptr);
    model->state.setProperty (Id::isClearConfirmActive.toJuceIdentifier(), false, nullptr);
    model->state.setProperty (Id::toastMessage.toJuceIdentifier(), juce::String {}, nullptr);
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
    config->setPreference (Id::autoUpdate, jam::String { isEnabled ? Id::tokenFalse.toString() : Id::tokenTrue.toString() });
}

void TITProcessor::setInterval (int delta)
{
    static constexpr int maxUpdateInterval { 60 };

    config->setPreference (Id::updateInterval,
                           jam::String { juce::jlimit (minUpdateInterval, maxUpdateInterval, static_cast<int> (config->getPreference (Id::updateInterval)) + delta) });
}

void TITProcessor::cancelMode()
{
    const auto mode { static_cast<int> (model->state.getProperty (Id::mode.toJuceIdentifier())) };

    static const auto modeCancels ([]
    {
        jam::Function::Map<int, jam::Function::pointerCapacity, void (TITProcessor&)> table;

        table.add (map::EditorMode::console, [] (int, TITProcessor& self)
        {
            if (static_cast<bool> (self.model->state.getProperty (Id::isRunning.toJuceIdentifier())))
            {
                self.git.cancel();
            }
            else
            {
                self.model->state.setProperty (Id::message.toJuceIdentifier(), juce::String {}, nullptr);
                self.model->state.setProperty (Id::mode.toJuceIdentifier(), static_cast<int> (map::EditorMode::startup), nullptr);
            }
        });

        auto cancelHistory = [] (int activeMode, TITProcessor& self)
        {
            const std::array<std::pair<bool, std::function<void()>>, 6> steps { {
                { static_cast<int> (self.model->state.getProperty (Id::activeModal.toJuceIdentifier(), static_cast<int> (map::HistoryModal::none))) != map::HistoryModal::none,
                  [&self] { self.model->state.setProperty (Id::activeModal.toJuceIdentifier(), static_cast<int> (map::HistoryModal::none), nullptr); } },
                { activeMode == map::EditorMode::search,
                  [&self] { self.model->state.setProperty (Id::mode.toJuceIdentifier(), static_cast<int> (map::EditorMode::history), nullptr); } },
                { static_cast<bool> (self.model->state.getProperty (Id::isFilterLocked.toJuceIdentifier(), false))
                      or self.model->state.getProperty (Id::fileHistoryPath.toJuceIdentifier()).toString().isNotEmpty(),
                  [&self]
                  {
                      self.model->state.setProperty (Id::isFilterLocked.toJuceIdentifier(), false, nullptr);
                      self.model->state.setProperty (Id::filterText.toJuceIdentifier(), juce::String {}, nullptr);
                      self.model->state.setProperty (Id::fileHistoryPath.toJuceIdentifier(), juce::String {}, nullptr);
                      self.model->state.setProperty (Id::source.toJuceIdentifier(), jam::Identifier::toType (Id::history).toString().toJuceString(), nullptr);
                  } },
                { static_cast<bool> (self.model->state.getProperty (Id::isCompareMode.toJuceIdentifier(), false)),
                  [&self]
                  {
                      self.model->state.setProperty (Id::isCompareMode.toJuceIdentifier(), false, nullptr);
                      self.model->state.setProperty (Id::compareTarget.toJuceIdentifier(), juce::String {}, nullptr);
                      self.model->state.setProperty (Id::source.toJuceIdentifier(), jam::Identifier::toType (Id::history).toString().toJuceString(), nullptr);
                  } },
                { static_cast<bool> (self.model->state.getProperty (Id::isZoomed.toJuceIdentifier(), false)),
                  [&self] { self.model->state.setProperty (Id::isZoomed.toJuceIdentifier(), false, nullptr); } },
                { static_cast<int> (self.model->state.getProperty (Id::historyState.toJuceIdentifier(), static_cast<int> (map::HistoryState::browse))) == map::HistoryState::inspect,
                  [&self]
                  {
                      self.model->state.setProperty (Id::historyState.toJuceIdentifier(), static_cast<int> (map::HistoryState::browse), nullptr);
                      self.model->state.setProperty (Id::focusedPane.toJuceIdentifier(), static_cast<int> (map::Pane::files), nullptr);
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

            self.model->state.setProperty (Id::message.toJuceIdentifier(), juce::String {}, nullptr);
            self.model->state.setProperty (Id::mode.toJuceIdentifier(), static_cast<int> (map::EditorMode::startup), nullptr);
        };

        table.add (map::EditorMode::history, cancelHistory);
        table.add (map::EditorMode::search, cancelHistory);

        table.add (map::EditorMode::conflictResolve, [] (int, TITProcessor& self)
        {
            self.runGit (TITGitProcessor::getConflictAbortLines (self.getGitTree()));
        });

        table.add (map::EditorMode::setupWizard, [] (int, TITProcessor& self)
        {
            self.model->state.setProperty (Id::message.toJuceIdentifier(), juce::String {}, nullptr);

            if (static_cast<int> (self.model->state.getProperty (Id::setupStep.toJuceIdentifier(), static_cast<int> (map::SetupStep::welcome))) == map::SetupStep::error)
            {
                self.model->state.setProperty (Id::setupStep.toJuceIdentifier(), static_cast<int> (map::SetupStep::email), nullptr);
                self.model->state.setProperty (Id::mode.toJuceIdentifier(), static_cast<int> (map::EditorMode::email), nullptr);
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

        model->state.setProperty (Id::message.toJuceIdentifier(), juce::String {}, nullptr);

        if (mode == map::EditorMode::email)
            model->state.setProperty (Id::setupStep.toJuceIdentifier(), static_cast<int> (map::SetupStep::welcome), nullptr);

        if (mode == map::EditorMode::branchPicker and static_cast<bool> (getGitTree().getProperty (Id::isDetached.toJuceIdentifier())))
            model->state.setProperty (Id::mode.toJuceIdentifier(), static_cast<int> (map::EditorMode::startup), nullptr);
        else if (backModes.contains (mode))
            model->state.setProperty (Id::mode.toJuceIdentifier(), backModes.at (mode), nullptr);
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

        model->state.setProperty (Id::command.toJuceIdentifier(), static_cast<int> (id), nullptr);
        model->state.setProperty (Id::text.toJuceIdentifier(),
                                  targetMode == map::EditorMode::initialBranchName ? juce::String { text::Repository::defaultBranch } : juce::String {},
                                  nullptr);
        model->state.setProperty (Id::remoteUrl.toJuceIdentifier(), juce::String {}, nullptr);
        model->state.setProperty (Id::mode.toJuceIdentifier(), targetMode, nullptr);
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
        model->state.setProperty (Id::mode.toJuceIdentifier(), static_cast<int> (map::EditorMode::history), nullptr);
    });

    commands.add (map::CommandId::incomingOutgoing, [this] (juce::CommandID)
    {
        git.readIncomingOutgoing (TITGitProcessor::getUpstream (getGitTree()));
        model->state.setProperty (Id::mode.toJuceIdentifier(), static_cast<int> (map::EditorMode::history), nullptr);
    });

    commands.add (map::CommandId::branchPicker, [this] (juce::CommandID)
    {
        git.readBranches();
        model->state.setProperty (Id::mode.toJuceIdentifier(), static_cast<int> (map::EditorMode::branchPicker), nullptr);
    });
    commands.add (map::CommandId::push, [this] (juce::CommandID) { runGit (jam::Strings { TITGitProcessor::getPushLine (getGitTree()) }, {}); });
    commands.add (map::CommandId::pushAutoSync, [this] (juce::CommandID) { runGit ({ text::Git::pullMerge, TITGitProcessor::getPushLine (getGitTree()) }, {}); });
    commands.add (map::CommandId::finalizeMerge, [this] (juce::CommandID) { runGit ({ text::Git::commitNoEdit }, {}); });
    commands.add (map::CommandId::abortMerge, [this] (juce::CommandID) { runGit (TITGitProcessor::getMergeAbortLines (getGitTree()), {}); });
    commands.add (map::CommandId::rebaseContinue, [this] (juce::CommandID) { runGit ({ text::Git::rebaseContinue }, {}); });
    commands.add (map::CommandId::rebaseAbort, [this] (juce::CommandID) { runGit ({ text::Git::rebaseAbort }, {}); });
    commands.add (map::CommandId::dirtyContinue, [this] (juce::CommandID) { runGit (TITGitProcessor::getStashLines (getGitTree()), {}); });
    commands.add (map::CommandId::dirtyAbort, [this] (juce::CommandID) { runGit (TITGitProcessor::getDirtyAbortLines (getGitTree()), {}); });

    commands.add (map::CommandId::historyZoom, [this] (juce::CommandID)
    {
        model->state.setProperty (Id::isZoomed.toJuceIdentifier(), not static_cast<bool> (model->state.getProperty (Id::isZoomed.toJuceIdentifier(), false)), nullptr);
    });
    commands.add (map::CommandId::historyToggleFullFile, [this] (juce::CommandID)
    {
        model->state.setProperty (Id::isFullFileMode.toJuceIdentifier(), not static_cast<bool> (model->state.getProperty (Id::isFullFileMode.toJuceIdentifier(), false)), nullptr);
    });
    commands.add (map::CommandId::historyToggleSplitDiff, [this] (juce::CommandID)
    {
        model->state.setProperty (Id::isSplitDiff.toJuceIdentifier(), not static_cast<bool> (model->state.getProperty (Id::isSplitDiff.toJuceIdentifier())), nullptr);
    });
    commands.add (map::CommandId::historyToggleWhitespace, [this] (juce::CommandID)
    {
        model->state.setProperty (Id::isIgnoreWhitespace.toJuceIdentifier(), not static_cast<bool> (model->state.getProperty (Id::isIgnoreWhitespace.toJuceIdentifier(), false)), nullptr);
    });
    commands.add (map::CommandId::historyCommitDetails, [this] (juce::CommandID)
    {
        const auto current { static_cast<int> (model->state.getProperty (Id::activeModal.toJuceIdentifier(), static_cast<int> (map::HistoryModal::none))) };
        const auto next { current == map::HistoryModal::commitInspect ? map::HistoryModal::none : map::HistoryModal::commitInspect };

        model->state.setProperty (Id::activeModal.toJuceIdentifier(), static_cast<int> (next), nullptr);
    });
    commands.add (map::CommandId::historyHelp, [this] (juce::CommandID)
    {
        const auto current { static_cast<int> (model->state.getProperty (Id::activeModal.toJuceIdentifier(), static_cast<int> (map::HistoryModal::none))) };
        const auto next { current == map::HistoryModal::help ? map::HistoryModal::none : map::HistoryModal::help };

        model->state.setProperty (Id::activeModal.toJuceIdentifier(), static_cast<int> (next), nullptr);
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
        const auto isDiverged { static_cast<int> (getGitTree().getProperty (Id::timeline.toJuceIdentifier())) == map::Timeline::diverged };
        setConfirmation (id, isDiverged ? map::Confirmation::pullMergeDiverged : map::Confirmation::pullMerge);
    });

    confirmations.add (map::CommandId::resetDiscardChanges, [this] (juce::CommandID id)
    {
        const auto gitTree { getGitTree() };
        const auto hasRemoteChoice { static_cast<int> (gitTree.getProperty (Id::operation.toJuceIdentifier())) == map::Operation::normal
                                     and static_cast<int> (gitTree.getProperty (Id::remote.toJuceIdentifier())) == map::Remote::hasRemote };

        setConfirmation (id, hasRemoteChoice ? map::Confirmation::discardChangesRemoteChoice : map::Confirmation::discardChangesLocal,
                         {}, {}, hasRemoteChoice);
    });

    confirmations.add (map::CommandId::timeTravelReturn, [this] (juce::CommandID id)
    {
        const auto gitTree { getGitTree() };
        const jam::String branch { gitTree.getProperty (Id::originalBranch.toJuceIdentifier()).toString() };
        const auto isDirty { static_cast<int> (gitTree.getProperty (Id::workingTree.toJuceIdentifier())) == map::WorkingTree::dirty };
        const auto isTit { static_cast<bool> (gitTree.getProperty (Id::isTitTimeTravel.toJuceIdentifier())) };
        const auto dialog { isDirty ? (isTit ? map::Confirmation::timeTravelReturnDirty : map::Confirmation::timeTravelReturnDirtyStash)
                                    : map::Confirmation::timeTravelReturn };

        setConfirmation (id, dialog, { branch }, {}, isDirty);
    });

    confirmations.add (map::CommandId::unpin, [this] (juce::CommandID id)
    {
        const auto gitTree { getGitTree() };
        const auto isDirty { static_cast<int> (gitTree.getProperty (Id::workingTree.toJuceIdentifier())) == map::WorkingTree::dirty };

        if (isDirty)
        {
            setConfirmation (id, map::Confirmation::unpinDirty, {}, {}, true);
        }
        else
        {
            const jam::String branch { gitTree.getProperty (Id::originalBranch.toJuceIdentifier()).toString() };
            const auto hash { TITGitProcessor::getShortHash (jam::String { gitTree.getProperty (Id::pinOriginalHead.toJuceIdentifier()).toString() }) };

            setConfirmation (id, map::Confirmation::unpin, {}, { branch, hash });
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
            runGit (jam::Strings { TITGitProcessor::getForcePushLine (getGitTree()) }, {});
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
        const jam::String branch { gitTree.getProperty (Id::originalBranch.toJuceIdentifier()).toString() };
        const auto isDirty { static_cast<int> (gitTree.getProperty (Id::workingTree.toJuceIdentifier())) == map::WorkingTree::dirty };
        const auto isTit { static_cast<bool> (gitTree.getProperty (Id::isTitTimeTravel.toJuceIdentifier())) };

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
        const auto resetLines { TITGitProcessor::getResetLines (gitTree, TITGitProcessor::getLine ({ text::Git::resetHard, jam::String { gitTree.getProperty (Id::pinOriginalHead.toJuceIdentifier()).toString() } })) };
        const auto isDirty { static_cast<int> (gitTree.getProperty (Id::workingTree.toJuceIdentifier())) == map::WorkingTree::dirty };

        if (result == primaryResult)
            runGit (isDirty ? TITGitProcessor::getDirtyLines (resetLines) : resetLines,
                     isDirty ? TITGitProcessor::getDirtyMarkerLines (gitTree) : jam::Strings {});
        else if (result == secondaryResult)
            runGit (resetLines, {});
    });
}

void TITProcessor::registerEvents()
{
    events.add (Id::numShellExits, [this] (const jam::Identifier&, juce::ValueTree& tree)
    {
        if (tree.hasType (jam::Identifier::toType (Id::console).toJuceIdentifier()))
            git.setShellExit();
    });

    events.add (Id::numRecords, [this] (const jam::Identifier&, juce::ValueTree&) { git.setRecords(); });
    events.add (Id::directory, [this] (const jam::Identifier&, juce::ValueTree&) { setHeader(); });
    events.add (Id::isUpdating, [this] (const jam::Identifier&, juce::ValueTree&) { setHeader(); });
    events.add (Id::isCacheReady, [this] (const jam::Identifier&, juce::ValueTree&) { setMenu(); });

    auto onPreview = [this] (const jam::Identifier&, juce::ValueTree&)
    {
        const auto mode { static_cast<int> (model->state.getProperty (Id::mode.toJuceIdentifier())) };

        if ((mode == map::EditorMode::history or mode == map::EditorMode::search)
            and static_cast<int> (model->state.getProperty (Id::historyState.toJuceIdentifier(), static_cast<int> (map::HistoryState::browse))) == map::HistoryState::inspect)
            requestFilePreview();
    };

    for (const auto& property : { Id::viewerWidth, Id::isFullFileMode, Id::isSplitDiff, Id::isIgnoreWhitespace, Id::isCompareMode })
        events.add (property, onPreview);

    events.add (Id::selectedIndex, [this] (const jam::Identifier&, juce::ValueTree& tree)
    {
        const auto mode { static_cast<int> (model->state.getProperty (Id::mode.toJuceIdentifier())) };

        if (mode == map::EditorMode::branchPicker)
            setFooter();

        if (mode == map::EditorMode::conflictResolve and tree.hasType (jam::Identifier::toType (Id::conflict).toJuceIdentifier()))
        {
            readSelectedConflictVersions();
            setFooter();
        }

        if (mode == map::EditorMode::history or mode == map::EditorMode::search)
        {
            if (tree.hasType (jam::Identifier::toType (Id::history).toJuceIdentifier()) or tree.hasType (jam::Identifier::toType (Id::reading).toJuceIdentifier()))
                readSelectedCommitFiles();

            if (static_cast<int> (model->state.getProperty (Id::historyState.toJuceIdentifier(), static_cast<int> (map::HistoryState::browse))) == map::HistoryState::inspect
                and (tree.hasType (jam::Identifier::toType (Id::commit).toJuceIdentifier()) or tree.hasType (jam::Identifier::toType (Id::allFiles).toJuceIdentifier())))
                requestFilePreview();
        }
    });

    events.add (Id::clipboardText, [this] (const jam::Identifier&, juce::ValueTree&)
    {
        const jam::String text { model->state.getProperty (Id::clipboardText.toJuceIdentifier()).toString() };

        if (text.isNotEmpty())
        {
            model->state.setProperty (Id::clipboardText.toJuceIdentifier(), juce::String {}, nullptr);
            copyToClipboardWithToast (text);
        }
    });

    events.add (Id::mode, [this] (const jam::Identifier&, juce::ValueTree&)
    {
        const auto mode { static_cast<int> (model->state.getProperty (Id::mode.toJuceIdentifier())) };

        if (mode == map::EditorMode::startup)
            setModeFromOperation();

        if (mode == map::EditorMode::history)
            readSelectedCommitFiles();

        if (mode == map::EditorMode::conflictResolve)
            git.readConflicts (getConflictLabels());

        setFooter();
        setMenu();
    });

    events.add (Id::isRunning, [this] (const jam::Identifier&, juce::ValueTree&)
    {
        const auto isRunning { static_cast<bool> (model->state.getProperty (Id::isRunning.toJuceIdentifier())) };
        const auto mode { static_cast<int> (model->state.getProperty (Id::mode.toJuceIdentifier())) };
        const auto step { static_cast<int> (model->state.getProperty (Id::setupStep.toJuceIdentifier(), static_cast<int> (map::SetupStep::welcome))) };

        if (not isRunning and mode == map::EditorMode::setupWizard and step == map::SetupStep::generate)
        {
            if (static_cast<int> (model->state.getProperty (Id::exitCode.toJuceIdentifier(), 0)) == 0)
            {
                TITGitProcessor::addSshConfig();
                const auto publicKey { TITGitProcessor::getPublicKey() };
                model->state.setProperty (Id::publicKey.toJuceIdentifier(), publicKey.toJuceString(), nullptr);
                juce::SystemClipboard::copyTextToClipboard (publicKey.toJuceString());
                model->state.setProperty (Id::setupStep.toJuceIdentifier(), static_cast<int> (map::SetupStep::displayKey), nullptr);
            }
            else
            {
                model->state.setProperty (Id::setupStep.toJuceIdentifier(), static_cast<int> (map::SetupStep::error), nullptr);
            }
        }

        setFooter();
    });

    auto onFooter = [this] (const jam::Identifier&, juce::ValueTree&) { setFooter(); };

    for (const auto& property : { Id::isQuitConfirmActive, Id::isClearConfirmActive, Id::message, Id::toastMessage,
                                  Id::focusedPane, Id::isRemoteReachable, Id::text, Id::remoteUrl })
        events.add (property, onFooter);
    events.add (Id::historyState, [this] (const jam::Identifier&, juce::ValueTree&)
    {
        setFooter();

        if (static_cast<int> (model->state.getProperty (Id::historyState.toJuceIdentifier(), static_cast<int> (map::HistoryState::browse))) == map::HistoryState::inspect)
            requestFilePreview();
    });
}

void TITProcessor::setHeader()
{
    if (auto headerTree { model->state.getChildWithName (jam::Identifier::toType (Id::header).toJuceIdentifier()) }; headerTree.isValid())
    {
        const auto gitTree { model->state.getChildWithName (jam::Identifier::toType (Id::git).toJuceIdentifier()) };
        const auto isUpdating { static_cast<bool> (model->state.getProperty (Id::isUpdating.toJuceIdentifier())) };
        const auto isRepo { static_cast<int> (gitTree.getProperty (Id::operation.toJuceIdentifier())) != map::Operation::notRepo };
        const auto isDirty { static_cast<int> (gitTree.getProperty (Id::workingTree.toJuceIdentifier())) == map::WorkingTree::dirty };
        const auto space { jam::String::charToString (Chars::space) };
        const auto indentCells { jam::StyleManager::getInstance()->getMetrics<int> (jam::CssDocument::getSheetType (files::styleSheet), Id::descriptionIndent) };
        jam::String indent;
        for (int index { 0 }; index < indentCells; ++index)
            indent.append (space);
        setHeaderRow (headerTree, Id::directory,
                      jam::String { text::Header::directoryMark } + space + jam::String { model->state.getProperty (Id::directory.toJuceIdentifier()).toString() },
                      getOperationText (gitTree));
        setHeaderRow (headerTree, Id::remote, getRemoteText (gitTree), getBranchText (gitTree));

        if (isRepo)
        {
            const auto lfs { getLfsText (gitTree) };
            const auto rightVersion { (lfs.isNotEmpty() ? lfs + space + space : jam::String {}) + jam::String { ProjectInfo::versionString } };

            setHeaderRow (headerTree, Id::workingTree,
                          isUpdating ? jam::String { text::Header::syncing } : getWorkingTreeText (gitTree),
                          rightVersion);
            setHeaderRow (headerTree, Id::workingTreeDescription,
                          indent + (isUpdating ? text::Header::checkingLocalState : (isDirty ? text::Header::dirtyDescription : text::Header::cleanDescription)),
                          {});
            setHeaderRow (headerTree, Id::timeline,
                          isUpdating ? jam::String { text::Header::syncing } : getTimelineText (gitTree),
                          {});
            setHeaderRow (headerTree, Id::timelineDescription,
                          indent + (isUpdating ? jam::String { text::Header::fetchingRemoteUpdates } : getTimelineDescription (gitTree)),
                          {});
        }
        else
        {
            setHeaderRow (headerTree, Id::workingTree, {}, ProjectInfo::versionString);
        }
    }
}

void TITProcessor::setFooter()
{
    const auto gitTree { getGitTree() };
    jam::String text { getFooterHint (model->state) };

    if (static_cast<bool> (gitTree.getProperty (Id::isUsingLfs.toJuceIdentifier())) and not static_cast<bool> (gitTree.getProperty (Id::isLfsBinaryAvailable.toJuceIdentifier())))
        text = jam::String { text::Footer::lfsMissing };

    if (not static_cast<bool> (model->state.getProperty (Id::isRemoteReachable.toJuceIdentifier())))
        text = jam::String { text::Footer::remoteUnreachable };

    if (const jam::String message { model->state.getProperty (Id::message.toJuceIdentifier()).toString() }; message.isNotEmpty())
        text = message;

    if (const jam::String toast { model->state.getProperty (Id::toastMessage.toJuceIdentifier()).toString() }; toast.isNotEmpty())
        text = toast;

    if (static_cast<bool> (model->state.getProperty (Id::isClearConfirmActive.toJuceIdentifier())))
        text = jam::String { text::Footer::clearConfirm };

    if (static_cast<bool> (model->state.getProperty (Id::isQuitConfirmActive.toJuceIdentifier())))
        text = jam::String { text::Footer::quitConfirm };

    if (jam::String { model->state.getProperty (Id::footer.toJuceIdentifier()).toString() }.compare (text) != 0)
        model->state.setProperty (Id::footer.toJuceIdentifier(), text.toJuceString(), nullptr);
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

    const auto mode { static_cast<int> (model->state.getProperty (Id::mode.toJuceIdentifier())) };
    const auto gitTree { getGitTree() };
    const auto gitEnv { static_cast<int> (gitTree.getProperty (Id::gitEnvironment.toJuceIdentifier(), static_cast<int> (map::GitEnvironment::ready))) };

    if (gitEnv != map::GitEnvironment::ready and operationMenus.contains (mode))
    {
        const auto step { gitEnv == map::GitEnvironment::needsSetup ? map::SetupStep::welcome : map::SetupStep::prerequisites };
        model->state.setProperty (Id::setupStep.toJuceIdentifier(), static_cast<int> (step), nullptr);
        model->state.setProperty (Id::mode.toJuceIdentifier(), static_cast<int> (map::EditorMode::setupWizard), nullptr);
    }
    else if (operationMenus.contains (mode))
    {
        const auto operation { static_cast<int> (gitTree.getProperty (Id::operation.toJuceIdentifier())) };
        model->state.setProperty (Id::mode.toJuceIdentifier(), static_cast<int> (operationModes.at (static_cast<size_t> (operation))), nullptr);
    }
}

void TITProcessor::setMenu()
{
    const auto& menuDoc { *jam::ConfigDocument::getOrCreate (files::titMenu) };
    const auto mode { static_cast<int> (model->state.getProperty (Id::mode.toJuceIdentifier())) };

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
            const auto gitTree { state.getChildWithName (jam::Identifier::toType (Id::git).toJuceIdentifier()) };
            const auto isCacheReady { static_cast<bool> (state.getProperty (Id::isCacheReady.toJuceIdentifier())) };
            const jam::String branch { gitTree.getProperty (Id::originalBranch.toJuceIdentifier()).toString() };
            const auto returnLabel { branch.isNotEmpty() ? formatText (text::Branch::returnToBranch, { branch })
                                                         : jam::String { text::Branch::returnToBranchFallback } };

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
            const auto gitTree { state.getChildWithName (jam::Identifier::toType (Id::git).toJuceIdentifier()) };
            const auto isDirty { static_cast<int> (gitTree.getProperty (Id::workingTree.toJuceIdentifier())) == map::WorkingTree::dirty };
            const auto isCacheReady { static_cast<bool> (state.getProperty (Id::isCacheReady.toJuceIdentifier())) };

            addMenuItem (menuTree, doc, isCacheReady ? "history" : "history loading", map::CommandId::history, isCacheReady);

            if (isDirty)
                addMenuItem (menuTree, doc, "reset discard changes", map::CommandId::resetDiscardChanges);

            addMenuItem (menuTree, doc, "unpin", map::CommandId::unpin);
        });

        map.add (map::EditorMode::menuConfig, [] (int, juce::ValueTree& menuTree, const jam::ConfigDocument& doc, const juce::ValueTree& state)
        {
            const auto hasRemote { static_cast<int> (state.getChildWithName (jam::Identifier::toType (Id::git).toJuceIdentifier()).getProperty (Id::remote.toJuceIdentifier())) == map::Remote::hasRemote };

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
            const auto preferences { state.getChildWithName (jam::Identifier::toType (Id::preferences).toJuceIdentifier()) };
            const auto autoUpdate { static_cast<bool> (preferences.getProperty (jam::Identifier::toType (Id::autoUpdate).toJuceIdentifier())) ? std::string_view { text::Preferences::on }
                                                                                                                        : std::string_view { text::Preferences::off } };
            const jam::String intervalValue { preferences.getProperty (jam::Identifier::toType (Id::updateInterval).toJuceIdentifier()).toString() };
            const auto interval { formatText (text::Preferences::minutes, { intervalValue }) };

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

    juce::ValueTree menuTree { jam::Identifier::toType (Id::menu).toJuceIdentifier() };

    if (modeMenus.contains (mode))
        modeMenus.get (mode, menuTree, menuDoc, model->state);

    for (auto item : menuTree)
        if (item.hasType (jam::Identifier::toType (Id::item).toJuceIdentifier()))
            item.setProperty (Id::shortcut.toJuceIdentifier(), getShortcut (model->state, static_cast<int> (item.getProperty (Id::command.toJuceIdentifier()))).toJuceString(), nullptr);

    const auto previousMenu { model->state.getChildWithName (jam::Identifier::toType (Id::menu).toJuceIdentifier()) };
    const auto previousIndex { static_cast<int> (previousMenu.getProperty (Id::selectedIndex.toJuceIdentifier(), 0)) };
    const auto selectedIndex { mode == map::EditorMode::menuPreferences and menuTree.getNumChildren() > 0
                                   ? juce::jlimit (0, menuTree.getNumChildren() - 1, previousIndex)
                                   : 0 };

    menuTree.setProperty (Id::selectedIndex.toJuceIdentifier(), selectedIndex, nullptr);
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
    if (const jam::Identifier changedProperty { property }; events.contains (changedProperty))
        events.get (changedProperty, tree);
    else if (tree.hasType (jam::Identifier::toType (Id::git).toJuceIdentifier()))
        triggerAsyncUpdate();
    else if (tree.hasType (jam::Identifier::toType (Id::preferences).toJuceIdentifier()))
        setMenu();
}

void TITProcessor::valueTreeChildAdded (juce::ValueTree& parent, juce::ValueTree&)
{
    if (parent.hasType (jam::Identifier::toType (Id::header).toJuceIdentifier()))
        setHeader();
    else if (parent.hasType (jam::Identifier::toType (Id::conflict).toJuceIdentifier())
             and static_cast<int> (model->state.getProperty (Id::mode.toJuceIdentifier())) == map::EditorMode::conflictResolve)
        readSelectedConflictVersions();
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
    const auto commit { TITModel::getActiveCommit (model->state) };

    if (commit.isValid()
        and static_cast<int> (commit.getProperty (Id::isUnsaved.toJuceIdentifier(), 0)) == 0
        and static_cast<int> (commit.getProperty (Id::isLoaded.toJuceIdentifier(), 0)) == 0
        and commit.getNumChildren() == 0)
        git.readCommitFiles (jam::Strings::getView (commit.getProperty (Id::id.toJuceIdentifier()).toString()));
}

void TITProcessor::requestFilePreview()
{
    git.readFilePreview (jam::StyleManager::getInstance()->getMetrics<int> (jam::CssDocument::getSheetType (files::styleSheet), Id::minSplitDiffWidth));
}

void TITProcessor::copyToClipboardWithToast (std::string_view value)
{
    const jam::String valueString { value };
    juce::SystemClipboard::copyTextToClipboard (valueString.toJuceString());

    const auto preview { valueString.length() > toastPreviewLength ? valueString.substring (0, static_cast<size_t> (toastPreviewLength)) + "..." : valueString };
    const auto toast { formatText (text::Reading::copiedToast, { preview }) };

    model->state.setProperty (Id::toastMessage.toJuceIdentifier(), toast.toJuceString(), nullptr);
    startTimer (confirmTimerId, confirmTimeoutMs);
}

void TITProcessor::registerHistoryCommands()
{
    inputCommands.add (map::CommandId::inputSubmit, [this] (juce::CommandID, std::string_view value)
    {
        git.setCommitMessage (value);
        jam::Strings lines { text::Git::addAll, text::Git::commitFile };

        if (static_cast<juce::CommandID> (static_cast<int> (model->state.getProperty (Id::command.toJuceIdentifier()))) == map::CommandId::commitPush)
            lines.add (TITGitProcessor::getPushLine (getGitTree()));

        runGit (lines);
    });

    inputCommands.add (map::CommandId::remoteUrlSubmit, [this] (juce::CommandID, std::string_view value)
    {
        const auto gitTree { getGitTree() };
        const auto pending { static_cast<juce::CommandID> (static_cast<int> (model->state.getProperty (Id::command.toJuceIdentifier()))) };
        const auto remoteLine { pending == map::CommandId::switchRemote ? text::Git::remoteSetUrl : text::Git::remoteAdd };
        const auto hasHead { gitTree.getProperty (Id::headHash.toJuceIdentifier()).toString().isNotEmpty() };

        runGit (TITGitProcessor::getRemoteLines (gitTree, remoteLine, value),
                hasHead ? jam::Strings { TITGitProcessor::getPushLine (gitTree) } : jam::Strings {});
    });

    inputCommands.add (map::CommandId::initialBranchNameSubmit, [this] (juce::CommandID, std::string_view value)
    {
        const auto remoteUrl { jam::String { model->state.getProperty (Id::remoteUrl.toJuceIdentifier()).toString() }.trim() };

        git.setGitIgnore();
        runGit (TITGitProcessor::getInitLines (value, remoteUrl));
    });

    inputCommands.add (map::CommandId::repositoryNameSubmit, [this] (juce::CommandID, std::string_view value)
    {
        const auto pending { static_cast<juce::CommandID> (static_cast<int> (model->state.getProperty (Id::command.toJuceIdentifier()))) };
        const auto nextMode { pending == map::CommandId::cloneSubdir ? map::EditorMode::repositoryUrl : map::EditorMode::initialBranchName };

        git.setRepositoryDirectory (value);
        model->state.setProperty (Id::text.toJuceIdentifier(),
                                  nextMode == map::EditorMode::initialBranchName ? juce::String::fromUTF8 (text::Repository::defaultBranch) : juce::String {},
                                  nullptr);
        model->state.setProperty (Id::remoteUrl.toJuceIdentifier(), juce::String {}, nullptr);
        model->state.setProperty (Id::mode.toJuceIdentifier(), static_cast<int> (nextMode), nullptr);
    });

    inputCommands.add (map::CommandId::repositoryUrlSubmit, [this] (juce::CommandID, std::string_view value)
    {
        git.setCloneDirectory (value);
        runGit (TITGitProcessor::getCloneLines (value));
    });

    auto onFocusNext = [this] (juce::CommandID)
    {
        const auto mode { static_cast<int> (model->state.getProperty (Id::mode.toJuceIdentifier())) };
        const auto focused { static_cast<int> (model->state.getProperty (Id::focusedPane.toJuceIdentifier(), static_cast<int> (map::Pane::records))) };

        if (mode == map::EditorMode::branchPicker)
        {
            model->state.setProperty (Id::focusedPane.toJuceIdentifier(), static_cast<int> (focused == map::Pane::records ? map::Pane::text : map::Pane::records), nullptr);
        }
        else if (mode == map::EditorMode::conflictResolve)
        {
            static constexpr int numPanes { static_cast<int> (map::ConflictPane::theirs) + 1 };
            model->state.setProperty (Id::focusedPane.toJuceIdentifier(), (focused + 1) % numPanes, nullptr);
        }
        else
        {
            const auto isInspect { static_cast<int> (model->state.getProperty (Id::historyState.toJuceIdentifier(), static_cast<int> (map::HistoryState::browse))) == map::HistoryState::inspect };

            if (isInspect)
                model->state.setProperty (Id::focusedPane.toJuceIdentifier(), static_cast<int> (focused == map::Pane::files ? map::Pane::text : map::Pane::files), nullptr);
            else
                model->state.setProperty (Id::focusedPane.toJuceIdentifier(), static_cast<int> (focused == map::Pane::records ? map::Pane::files : map::Pane::records), nullptr);
        }
    };

    commands.add (map::CommandId::historyFocusNext, onFocusNext);
    commands.add (map::CommandId::historyTab, onFocusNext);
    commands.add (map::CommandId::searchHistory, [this] (juce::CommandID)
    {
        model->state.setProperty (Id::mode.toJuceIdentifier(), static_cast<int> (map::EditorMode::search), nullptr);
    });

    commands.add (map::CommandId::searchSubmit, [this] (juce::CommandID)
    {
        const auto filterText { model->state.getProperty (Id::filterText.toJuceIdentifier()).toString() };

        model->state.setProperty (Id::isFilterLocked.toJuceIdentifier(), filterText.isNotEmpty(), nullptr);
        model->state.setProperty (Id::mode.toJuceIdentifier(), static_cast<int> (map::EditorMode::history), nullptr);
    });
    commands.add (map::CommandId::historyToggleAllFiles, [this] (juce::CommandID)
    {
        const auto next { not static_cast<bool> (model->state.getProperty (Id::isAllFilesMode.toJuceIdentifier(), false)) };

        model->state.setProperty (Id::isAllFilesMode.toJuceIdentifier(), next, nullptr);

        if (next)
        {
            const auto commit { TITModel::getActiveCommit (model->state) };

            git.readAllFiles (commit.isValid() ? jam::String { commit.getProperty (Id::id.toJuceIdentifier()).toString() } : jam::String {});
        }
    });

    commands.add (map::CommandId::historyToggleCompare, [this] (juce::CommandID)
    {
        const auto isCompare { static_cast<bool> (model->state.getProperty (Id::isCompareMode.toJuceIdentifier(), false)) };
        const auto commit { TITModel::getActiveCommit (model->state) };

        if (isCompare)
        {
            model->state.setProperty (Id::isCompareMode.toJuceIdentifier(), false, nullptr);
            model->state.setProperty (Id::compareTarget.toJuceIdentifier(), juce::String {}, nullptr);
            model->state.setProperty (Id::source.toJuceIdentifier(), jam::Identifier::toType (Id::history).toString().toJuceString(), nullptr);
        }
        else if (commit.isValid() and commit.getProperty (Id::id.toJuceIdentifier()).toString().isNotEmpty())
        {
            const auto isDirty { static_cast<int> (getGitTree().getProperty (Id::workingTree.toJuceIdentifier())) == map::WorkingTree::dirty };
            const jam::String hash { commit.getProperty (Id::id.toJuceIdentifier()).toString() };

            model->state.setProperty (Id::compareTarget.toJuceIdentifier(), juce::String::fromUTF8 (isDirty ? text::Reading::unsavedBadge : text::Git::headName), nullptr);
            model->state.setProperty (Id::isCompareMode.toJuceIdentifier(), true, nullptr);
            model->state.setProperty (Id::source.toJuceIdentifier(), jam::Identifier::toType (Id::reading).toString().toJuceString(), nullptr);
            git.readCompare (hash, isDirty);
        }
    });

    commands.add (map::CommandId::historyFileHistory, [this] (juce::CommandID)
    {
        const auto currentPath { model->state.getProperty (Id::fileHistoryPath.toJuceIdentifier()).toString() };
        const auto file { TITModel::getActiveFile (model->state) };

        if (currentPath.isNotEmpty())
        {
            model->state.setProperty (Id::fileHistoryPath.toJuceIdentifier(), juce::String {}, nullptr);
            model->state.setProperty (Id::source.toJuceIdentifier(), jam::Identifier::toType (Id::history).toString().toJuceString(), nullptr);
        }
        else if (file.isValid() and file.getProperty (Id::id.toJuceIdentifier()).toString().isNotEmpty())
        {
            const jam::String path { file.getProperty (Id::id.toJuceIdentifier()).toString() };

            model->state.setProperty (Id::fileHistoryPath.toJuceIdentifier(), path.toJuceString(), nullptr);
            model->state.setProperty (Id::source.toJuceIdentifier(), jam::Identifier::toType (Id::reading).toString().toJuceString(), nullptr);
            git.readFileHistory (path);
        }
    });

    commands.add (map::CommandId::copyHash, [this] (juce::CommandID)
    {
        const auto focused { static_cast<int> (model->state.getProperty (Id::focusedPane.toJuceIdentifier())) };
        const jam::String value { focused == map::Pane::records ? TITModel::getActiveCommit (model->state).getProperty (Id::shortHash.toJuceIdentifier()).toString()
                                                                : TITModel::getActiveFile (model->state).getProperty (Id::id.toJuceIdentifier()).toString() };

        if (value.isNotEmpty())
            copyToClipboardWithToast (value);
    });

    commands.add (map::CommandId::copyFullHash, [this] (juce::CommandID)
    {
        const auto focused { static_cast<int> (model->state.getProperty (Id::focusedPane.toJuceIdentifier())) };
        const auto commit { TITModel::getActiveCommit (model->state) };
        const auto value { focused == map::Pane::records ? jam::String { commit.getProperty (Id::id.toJuceIdentifier()).toString() }
                                                         : jam::String { commit.getProperty (Id::shortHash.toJuceIdentifier()).toString() } + ":" + jam::String { TITModel::getActiveFile (model->state).getProperty (Id::id.toJuceIdentifier()).toString() } };

        if (value.isNotEmpty())
            copyToClipboardWithToast (value);
    });

    auto onNavigation = [this] (juce::CommandID id)
    {
        model->state.setProperty (Id::navigationCommand.toJuceIdentifier(), static_cast<int> (id), nullptr);
        model->state.setProperty (Id::navigationSeq.toJuceIdentifier(), static_cast<int> (model->state.getProperty (Id::navigationSeq.toJuceIdentifier(), 0)) + 1, nullptr);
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
        const jam::String subject { commit.getProperty (Id::subject.toJuceIdentifier()).toString() };
        const jam::String body { commit.getProperty (Id::body.toJuceIdentifier()).toString() };
        const auto fullMsg { body.isNotEmpty() ? subject + "\n\n" + body : subject };

        if (fullMsg.isNotEmpty())
            copyToClipboardWithToast (fullMsg);
    });
}
jam::TerminalProcessor::Getters& TITProcessor::getVersionGetters (int index) noexcept
{
    return git.versions.at (static_cast<size_t> (juce::jlimit (0, TITGitProcessor::numVersions - 1, index))).userInterfaceGetters;
}

jam::Registry::Events& TITProcessor::getVersionEvents (int index) noexcept
{
    return git.versions.at (static_cast<size_t> (juce::jlimit (0, TITGitProcessor::numVersions - 1, index))).chainEvents;
}

juce::ValueTree TITProcessor::getSelectedBranch() const
{
    const auto branches { model->state.getChildWithName (jam::Identifier::toType (Id::branches).toJuceIdentifier()) };

    return branches.getChild (static_cast<int> (branches.getProperty (Id::selectedIndex.toJuceIdentifier(), 0)));
}

jam::Strings TITProcessor::getConflictLabels() const
{
    const auto gitTree { getGitTree() };
    const jam::String branch { gitTree.getProperty (Id::currentBranch.toJuceIdentifier()).toString() };
    const jam::String mergeName { gitTree.getProperty (Id::mergeName.toJuceIdentifier()).toString() };
    const auto isMerging { static_cast<bool> (gitTree.getProperty (Id::isMerging.toJuceIdentifier())) };
    const auto isRebasing { static_cast<bool> (gitTree.getProperty (Id::isRebasing.toJuceIdentifier())) };
    const auto hasStash { gitTree.getProperty (Id::titStash.toJuceIdentifier()).toString().isNotEmpty() };

    if (isRebasing)
        return { text::Conflict::base, text::Conflict::ours, text::Conflict::theirs };

    if (hasStash)
        return { text::Conflict::base,
                 formatText (text::Conflict::merged, { branch }),
                 text::Conflict::stashed };

    const auto& incoming { isMerging and mergeName.isNotEmpty() ? mergeName : branch };

    return { text::Conflict::base,
             formatText (text::Conflict::current, { branch }),
             formatText (text::Conflict::incoming, { incoming }) };
}

void TITProcessor::readSelectedConflictVersions()
{
    const auto conflict { model->state.getChildWithName (jam::Identifier::toType (Id::conflict).toJuceIdentifier()) };
    const auto file { conflict.getChild (static_cast<int> (conflict.getProperty (Id::selectedIndex.toJuceIdentifier(), 0))) };

    if (file.isValid())
    {
        jam::Strings patchLines;

        for (int index { 0 }; index < TITGitProcessor::numVersions; ++index)
            patchLines.add (jam::String { file.getChild (index).getProperty (Id::patch.toJuceIdentifier()).toString() });

        git.readVersions (patchLines);
    }
}

void TITProcessor::registerBranchCommands()
{
    static constexpr int primaryResult { 1 };
    static constexpr int secondaryResult { 2 };

    commands.add (map::CommandId::branchPickerAdd, [this] (juce::CommandID)
    {
        model->state.setProperty (Id::text.toJuceIdentifier(), juce::String {}, nullptr);
        model->state.setProperty (Id::mode.toJuceIdentifier(), static_cast<int> (map::EditorMode::branchName), nullptr);
    });

    inputCommands.add (map::CommandId::newBranchNameSubmit, [this] (juce::CommandID, std::string_view value)
    {
        const auto quotedValue { jam::String { value }.quoted() };
        const auto checkLine { TITGitProcessor::getLine ({ text::Git::checkBranchName, quotedValue }) };
        const auto createLine { TITGitProcessor::getLine ({ text::Git::createBranch, quotedValue }) };

        runGit ({ checkLine, createLine });
    });

    commands.add (map::CommandId::branchPickerEnter, [this] (juce::CommandID)
    {
        const auto branch { getSelectedBranch() };

        if (branch.isValid())
        {
            const jam::String name { branch.getProperty (Id::id.toJuceIdentifier()).toString() };
            const auto gitTree { getGitTree() };

            if (static_cast<int> (branch.getProperty (Id::isCurrent.toJuceIdentifier(), 0)) != 0)
            {
                model->state.setProperty (Id::mode.toJuceIdentifier(), static_cast<int> (map::EditorMode::menuConfig), nullptr);
            }
            else if (static_cast<int> (gitTree.getProperty (Id::workingTree.toJuceIdentifier())) == map::WorkingTree::dirty)
            {
                setConfirmation (map::CommandId::branchPickerEnter, map::Confirmation::branchSwitchDirty,
                                 { name }, {}, true);
            }
            else if (static_cast<bool> (gitTree.getProperty (Id::isDetached.toJuceIdentifier())))
            {
                runGit (TITGitProcessor::getReturnLines (gitTree, name));
            }
            else
            {
                runGit (jam::Strings { TITGitProcessor::getLine ({ text::Git::switchBranch, name.quoted() }) });
            }
        }
    });

    confirmedCommands.add (map::CommandId::branchPickerEnter, [this] (juce::CommandID, int result)
    {
        const auto branch { getSelectedBranch() };

        if (branch.isValid())
        {
            const jam::String name { branch.getProperty (Id::id.toJuceIdentifier()).toString() };
            const auto gitTree { getGitTree() };
            const auto switchLine { TITGitProcessor::getLine ({ text::Git::switchBranch, name.quoted() }) };

            if (result == primaryResult)
                runGit (TITGitProcessor::getDirtyLines (jam::Strings { switchLine }), TITGitProcessor::getDirtyMarkerLines (gitTree));
            else if (result == secondaryResult)
                runGit (TITGitProcessor::getDiscardLines (gitTree, jam::Strings { switchLine }));
        }
    });

    commands.add (map::CommandId::branchPickerMerge, [this] (juce::CommandID)
    {
        const auto branch { getSelectedBranch() };

        if (branch.isValid() and static_cast<int> (branch.getProperty (Id::isCurrent.toJuceIdentifier(), 0)) == 0)
        {
            const jam::String selected { branch.getProperty (Id::id.toJuceIdentifier()).toString() };
            const auto gitTree { getGitTree() };
            const jam::String current { gitTree.getProperty (Id::currentBranch.toJuceIdentifier()).toString() };
            const auto isDirty { static_cast<int> (gitTree.getProperty (Id::workingTree.toJuceIdentifier())) == map::WorkingTree::dirty };

            if (isDirty)
                setConfirmation (map::CommandId::branchPickerMerge, map::Confirmation::mergeBranchDirty, {}, {}, true);
            else
                setConfirmation (map::CommandId::branchPickerMerge, map::Confirmation::mergeBranch,
                                 {}, { selected, current });
        }
    });

    confirmedCommands.add (map::CommandId::branchPickerMerge, [this] (juce::CommandID, int result)
    {
        const auto branch { getSelectedBranch() };

        if (branch.isValid())
        {
            const jam::String name { branch.getProperty (Id::id.toJuceIdentifier()).toString() };
            const auto gitTree { getGitTree() };
            const auto mergeLine { TITGitProcessor::getLine ({ text::Git::merge, name.quoted() }) };
            const auto isDirty { static_cast<int> (gitTree.getProperty (Id::workingTree.toJuceIdentifier())) == map::WorkingTree::dirty };

            if (result == primaryResult)
                runGit (isDirty ? TITGitProcessor::getDirtyLines (jam::Strings { mergeLine }) : jam::Strings { mergeLine },
                        isDirty ? TITGitProcessor::getDirtyMarkerLines (gitTree) : jam::Strings {});
            else if (result == secondaryResult and isDirty)
                runGit (TITGitProcessor::getDiscardLines (gitTree, jam::Strings { mergeLine }));
        }
    });

    commands.add (map::CommandId::branchPickerRebase, [this] (juce::CommandID)
    {
        const auto branch { getSelectedBranch() };

        if (branch.isValid() and static_cast<int> (branch.getProperty (Id::isCurrent.toJuceIdentifier(), 0)) == 0)
        {
            if (static_cast<int> (branch.getProperty (Id::pushedCount.toJuceIdentifier(), 0)) > 0)
            {
                model->state.setProperty (Id::message.toJuceIdentifier(), juce::String::fromUTF8 (text::Footer::pushedCommits), nullptr);
            }
            else
            {
                const jam::String selected { branch.getProperty (Id::id.toJuceIdentifier()).toString() };
                const auto gitTree { getGitTree() };
                const jam::String current { gitTree.getProperty (Id::currentBranch.toJuceIdentifier()).toString() };
                const auto isDirty { static_cast<int> (gitTree.getProperty (Id::workingTree.toJuceIdentifier())) == map::WorkingTree::dirty };

                if (isDirty)
                    setConfirmation (map::CommandId::branchPickerRebase, map::Confirmation::rebaseBranchDirty, {}, {}, true);
                else
                    setConfirmation (map::CommandId::branchPickerRebase, map::Confirmation::rebaseBranch,
                                     {}, { current, selected });
            }
        }
    });

    confirmedCommands.add (map::CommandId::branchPickerRebase, [this] (juce::CommandID, int result)
    {
        const auto branch { getSelectedBranch() };

        if (branch.isValid())
        {
            const jam::String name { branch.getProperty (Id::id.toJuceIdentifier()).toString() };
            const auto gitTree { getGitTree() };
            const auto rebaseLine { TITGitProcessor::getLine ({ text::Git::rebase, name.quoted() }) };
            const auto isDirty { static_cast<int> (gitTree.getProperty (Id::workingTree.toJuceIdentifier())) == map::WorkingTree::dirty };

            if (result == primaryResult)
                runGit (isDirty ? TITGitProcessor::getDirtyLines (jam::Strings { rebaseLine }) : jam::Strings { rebaseLine },
                        isDirty ? TITGitProcessor::getDirtyMarkerLines (gitTree) : jam::Strings {});
            else if (result == secondaryResult and isDirty)
                runGit (TITGitProcessor::getDiscardLines (gitTree, jam::Strings { rebaseLine }));
        }
    });

    commands.add (map::CommandId::branchPickerDelete, [this] (juce::CommandID)
    {
        const auto branch { getSelectedBranch() };

        if (branch.isValid() and static_cast<int> (branch.getProperty (Id::isCurrent.toJuceIdentifier(), 0)) == 0)
        {
            const jam::String name { branch.getProperty (Id::id.toJuceIdentifier()).toString() };
            setConfirmation (map::CommandId::branchPickerDelete, map::Confirmation::branchDelete,
                             { name });
        }
    });

    confirmedCommands.add (map::CommandId::branchPickerDelete, [this] (juce::CommandID, int result)
    {
        const auto branch { getSelectedBranch() };

        if (result == primaryResult and branch.isValid())
        {
            const jam::String name { branch.getProperty (Id::id.toJuceIdentifier()).toString() };
            runGit (jam::Strings { TITGitProcessor::getLine ({ text::Git::deleteBranch, name.quoted() }) });
        }
    });
}

void TITProcessor::registerConflictCommands()
{
    commands.add (map::CommandId::conflictSpace, [this] (juce::CommandID)
    {
        const auto pane { static_cast<int> (model->state.getProperty (Id::focusedPane.toJuceIdentifier())) };

        if (pane != map::ConflictPane::files)
        {
            const auto conflict { model->state.getChildWithName (jam::Identifier::toType (Id::conflict).toJuceIdentifier()) };
            auto file { conflict.getChild (static_cast<int> (conflict.getProperty (Id::selectedIndex.toJuceIdentifier(), 0))) };
            const auto versionIndex { juce::jlimit (0, TITGitProcessor::numVersions - 1, pane - map::ConflictPane::base) };

            if (file.isValid())
            {
                const auto label { jam::String { file.getChild (versionIndex).getProperty (Id::value.toJuceIdentifier()).toString() }.upTo (jam::String::charToString (Chars::newline), false) };
                const jam::String filePath { file.getProperty (Id::value.toJuceIdentifier()).toString() };
                const auto toast { formatText (text::Footer::marked, { filePath, label }) };

                file.setProperty (Id::selectedIndex.toJuceIdentifier(), versionIndex, nullptr);
                file.setProperty (Id::attribute.toJuceIdentifier(), label.toJuceString(), nullptr);
                model->state.setProperty (Id::toastMessage.toJuceIdentifier(), toast.toJuceString(), nullptr);
                startTimer (confirmTimerId, confirmTimeoutMs);
            }
        }
    });

    commands.add (map::CommandId::conflictEnter, [this] (juce::CommandID)
    {
        const auto conflict { model->state.getChildWithName (jam::Identifier::toType (Id::conflict).toJuceIdentifier()) };
        const auto allMarked { conflict.getNumChildren() > 0
                               and std::all_of (conflict.begin(), conflict.end(), [] (const juce::ValueTree& file)
                               {
                                   return static_cast<int> (file.getProperty (Id::selectedIndex.toJuceIdentifier(), TITGitProcessor::noVersion)) != TITGitProcessor::noVersion;
                               }) };

        if (not allMarked)
            model->state.setProperty (Id::message.toJuceIdentifier(), juce::String::fromUTF8 (text::Footer::conflictMarkAll), nullptr);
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
        const auto isPinned { static_cast<int> (gitTree.getProperty (Id::operation.toJuceIdentifier())) == map::Operation::pinned };
        const auto isDirty { static_cast<int> (gitTree.getProperty (Id::workingTree.toJuceIdentifier())) == map::WorkingTree::dirty };
        const auto hasUpstream { static_cast<bool> (gitTree.getProperty (Id::hasUpstream.toJuceIdentifier())) };
        const auto ahead { static_cast<int> (gitTree.getProperty (Id::commitsAhead.toJuceIdentifier(), 0)) };

        if (not isPinned)
        {
            if (isDirty)
            {
                model->state.setProperty (Id::message.toJuceIdentifier(), juce::String::fromUTF8 (text::Footer::commitFirst), nullptr);
            }
            else if (hasUpstream and ahead <= 0)
            {
                model->state.setProperty (Id::message.toJuceIdentifier(), juce::String::fromUTF8 (text::Footer::noUnpushedCommits), nullptr);
            }
            else
            {
                git.readRebase (TITGitProcessor::getRebaseRange (gitTree));
                model->state.setProperty (Id::mode.toJuceIdentifier(), static_cast<int> (map::EditorMode::rebaseList), nullptr);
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
        const auto rebase { model->state.getChildWithName (jam::Identifier::toType (Id::rebase).toJuceIdentifier()) };

        if (rebase.getNumChildren() > 0)
        {
            const auto existingText { rebase.getChild (static_cast<int> (rebase.getProperty (Id::selectedIndex.toJuceIdentifier(), 0))).getProperty (Id::text.toJuceIdentifier()).toString() };
            model->state.setProperty (Id::text.toJuceIdentifier(), existingText, nullptr);
            model->state.setProperty (Id::mode.toJuceIdentifier(), static_cast<int> (map::EditorMode::rebaseReword), nullptr);
        }
    });

    inputCommands.add (map::CommandId::rewordSubmit, [this] (juce::CommandID, std::string_view value)
    {
        git.setRebaseMessage (value);
        model->state.setProperty (Id::mode.toJuceIdentifier(), static_cast<int> (map::EditorMode::rebaseList), nullptr);
    });

    commands.add (map::CommandId::rebaseApply, [this] (juce::CommandID)
    {
        const auto count { model->state.getChildWithName (jam::Identifier::toType (Id::rebase).toJuceIdentifier()).getNumChildren() };

        if (count > 0)
        {
            const jam::String countText { count };
            setConfirmation (map::CommandId::rebaseApply, map::Confirmation::rebaseInteractive,
                             {}, { countText });
        }
    });

    confirmedCommands.add (map::CommandId::rebaseApply, [this] (juce::CommandID, int result)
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
    commands.add (map::CommandId::setupWizardEnter, [this] (juce::CommandID)
    {
        const auto step { static_cast<int> (model->state.getProperty (Id::setupStep.toJuceIdentifier(), static_cast<int> (map::SetupStep::welcome))) };
        const auto env { static_cast<int> (getGitTree().getProperty (Id::gitEnvironment.toJuceIdentifier(), static_cast<int> (map::GitEnvironment::ready))) };

        static const auto stepActions ([]
        {
            jam::Function::Map<int, jam::Function::pointerCapacity, void (TITProcessor&, int)> map;

            map.add (map::SetupStep::welcome, [] (int, TITProcessor& self, int gitEnv)
            {
                if (gitEnv == map::GitEnvironment::needsSetup)
                {
                    self.model->state.setProperty (Id::setupStep.toJuceIdentifier(), static_cast<int> (map::SetupStep::email), nullptr);
                    self.model->state.setProperty (Id::mode.toJuceIdentifier(), static_cast<int> (map::EditorMode::email), nullptr);
                }
                else
                {
                    self.model->state.setProperty (Id::setupStep.toJuceIdentifier(), static_cast<int> (map::SetupStep::prerequisites), nullptr);
                }
            });

            map.add (map::SetupStep::prerequisites, [] (int, TITProcessor& self, int gitEnv)
            {
                if (gitEnv == map::GitEnvironment::needsSetup)
                {
                    self.model->state.setProperty (Id::setupStep.toJuceIdentifier(), static_cast<int> (map::SetupStep::email), nullptr);
                    self.model->state.setProperty (Id::mode.toJuceIdentifier(), static_cast<int> (map::EditorMode::email), nullptr);
                }
                else
                {
                    self.git.update();
                }
            });

            map.add (map::SetupStep::displayKey, [] (int, TITProcessor& self, int)
            {
                self.model->state.setProperty (Id::setupStep.toJuceIdentifier(), static_cast<int> (map::SetupStep::complete), nullptr);
            });

            map.add (map::SetupStep::complete, [] (int, TITProcessor& self, int)
            {
                self.model->state.setProperty (Id::mode.toJuceIdentifier(), static_cast<int> (map::EditorMode::startup), nullptr);
                self.git.update();
            });

            map.add (map::SetupStep::error, [] (int, TITProcessor& self, int)
            {
                self.model->state.setProperty (Id::message.toJuceIdentifier(), juce::String {}, nullptr);
                self.model->state.setProperty (Id::setupStep.toJuceIdentifier(), static_cast<int> (map::SetupStep::email), nullptr);
                self.model->state.setProperty (Id::text.toJuceIdentifier(), juce::String {}, nullptr);
                self.model->state.setProperty (Id::mode.toJuceIdentifier(), static_cast<int> (map::EditorMode::email), nullptr);
            });

            return map;
        }());

        if (stepActions.contains (step))
            stepActions.get (step, *this, env);
    });

    inputCommands.add (map::CommandId::emailSubmit, [this] (juce::CommandID, std::string_view value)
    {
        model->state.setProperty (Id::message.toJuceIdentifier(), juce::String {}, nullptr);
        model->state.setProperty (Id::setupStep.toJuceIdentifier(), static_cast<int> (map::SetupStep::generate), nullptr);
        model->state.setProperty (Id::mode.toJuceIdentifier(), static_cast<int> (map::EditorMode::setupWizard), nullptr);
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
    const auto mode { static_cast<int> (model->state.getProperty (Id::mode.toJuceIdentifier())) };
    const auto isBusy { static_cast<bool> (model->state.getProperty (Id::isRunning.toJuceIdentifier()))
                        or static_cast<bool> (model->state.getProperty (Id::isUpdating.toJuceIdentifier())) };
    const auto hasRemote { static_cast<int> (getGitTree().getProperty (Id::remote.toJuceIdentifier())) == map::Remote::hasRemote };

    if (isEnabled and not isBusy and hasRemote and autoUpdateModes.contains (mode))
    {
        const auto now { juce::Time::currentTimeMillis() };
        const auto lastActivity { static_cast<juce::int64> (model->state.getProperty (Id::lastActivity.toJuceIdentifier(), juce::int64 { 0 })) };
        const auto intervalMinutes { juce::jmax (minUpdateInterval, static_cast<int> (config->getPreference (Id::updateInterval))) };

        if (now - lastActivity >= idleThresholdMs and now - lastAutoUpdateMs >= static_cast<juce::int64> (intervalMinutes) * msPerMinute)
        {
            lastAutoUpdateMs = now;
            git.update();
        }
    }
}