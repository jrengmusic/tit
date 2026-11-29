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
    const std::array<juce::String, 5> texts {
        juce::String::fromUTF8 (text::Header::noRemoteDescription),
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

static juce::String getFooterHint (const juce::ValueTree& state)
{
    static const jam::HashMap<int, std::array<const char*, 2>> hints {
        { map::EditorMode::console, { text::Footer::consoleRunning, text::Footer::consoleComplete } },
        { map::EditorMode::history, { text::Footer::history, text::Footer::readingText } },
        { map::EditorMode::conflictResolve, { text::Footer::conflictFiles, text::Footer::conflictVersion } },
        { map::EditorMode::branchPicker, { text::Footer::branchPickerOther, text::Footer::branchPickerCurrent } },
        { map::EditorMode::confirmation, { text::Footer::confirmation, text::Footer::confirmation } },
        { map::EditorMode::input, { text::Footer::input, text::Footer::input } },
        { map::EditorMode::branchName, { text::Footer::input, text::Footer::input } },
        { map::EditorMode::rebaseReword, { text::Footer::input, text::Footer::input } },
        { map::EditorMode::rebaseList, { text::Footer::rebaseList, text::Footer::rebaseList } },
        { map::EditorMode::menuPreferences, { text::Footer::preferences, text::Footer::preferences } },
        { map::EditorMode::email, { text::Footer::input, text::Footer::input } },
        { map::EditorMode::initialBranchName, { text::Footer::input, text::Footer::input } },
        { map::EditorMode::repositoryName, { text::Footer::input, text::Footer::input } },
        { map::EditorMode::repositoryUrl, { text::Footer::input, text::Footer::input } },
        { map::EditorMode::remoteUrl, { text::Footer::input, text::Footer::input } },
    };

    const auto mode { static_cast<int> (state.getProperty (Id::mode)) };
    const auto pane { static_cast<int> (state.getProperty (Id::focusedPane)) };
    const auto branches { state.getChildWithName (jam::Format::toType (Id::branches)) };
    const jam::HashMap<int, bool> alternates {
        { map::EditorMode::console, not static_cast<bool> (state.getProperty (Id::isRunning)) },
        { map::EditorMode::history, pane == map::Pane::text },
        { map::EditorMode::conflictResolve, pane != map::ConflictPane::files },
        { map::EditorMode::branchPicker, static_cast<bool> (branches.getChild (static_cast<int> (branches.getProperty (Id::selectedIndex))).getProperty (Id::isCurrent)) },
    };

    if (hints.contains (mode)) return juce::String::fromUTF8 (hints.at (mode).at (alternates.contains (mode) and alternates.at (mode) ? 1 : 0));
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
    model->loadFromPath();
    jam::TerminalAppProcessor::prepare();
    git.prepare();
    model->state.setProperty (Id::directory, directory.getFullPathName(), nullptr);
    git.update();
}

void TITProcessor::releaseResources()
{
    model->removeListener (this);
    jam::TerminalAppProcessor::releaseResources();
}

static void addMenuItem (juce::ValueTree& menuTree, const jam::ConfigDocument& menuDoc,
                         const char* key, bool isEnabled = true, const juce::String& labelOverride = {})
{
    if (const auto* row { menuDoc.getConfigRow (Id::menu, juce::Identifier { key }) }; row != nullptr)
    {
        const auto emoji { menuDoc.getTableValue (*row, Id::emoji) };
        const auto label { labelOverride.isNotEmpty() ? labelOverride : menuDoc.getTableValue (*row, Id::value) };
        const auto shortcut { menuDoc.getTableValue (*row, Id::shortcut) };
        const auto space { juce::String::charToString (Chars::space) };
        const auto text { (emoji.isNotEmpty() ? emoji + space : juce::String { "  " }) + label };

        menuTree.appendChild (juce::ValueTree { jam::Format::toType (Id::item),
                                                { { Id::id, juce::String { key } },
                                                  { Id::text, text },
                                                  { Id::shortcut, shortcut },
                                                  { Id::isEnabled, isEnabled } } },
                              nullptr);
    }
}

static void addMenuSeparator (juce::ValueTree& menuTree)
{
    if (menuTree.getNumChildren() > 0)
        menuTree.appendChild (juce::ValueTree { jam::Format::toType (Id::separator) }, nullptr);
}

static void buildNormalMenu (juce::ValueTree& menuTree, const jam::ConfigDocument& menuDoc, const juce::ValueTree& state)
{
    const auto git { state.getChildWithName (jam::Format::toType (Id::git)) };
    const auto isDirty { static_cast<int> (git.getProperty (Id::workingTree)) == map::WorkingTree::dirty };
    const auto hasRemote { static_cast<int> (git.getProperty (Id::remote)) == map::Remote::hasRemote };
    const auto timeline { static_cast<int> (git.getProperty (Id::timeline)) };
    const auto isCacheReady { static_cast<bool> (state.getProperty (Id::isCacheReady)) };

    if (isDirty)
    {
        addMenuItem (menuTree, menuDoc, "commit");

        if (hasRemote)
            addMenuItem (menuTree, menuDoc, "commit push");

        addMenuItem (menuTree, menuDoc, "view changes");
        addMenuItem (menuTree, menuDoc, "reset discard changes");
    }

    if (hasRemote)
    {
        if (timeline == map::Timeline::ahead)
        {
            if (not isDirty)
            {
                addMenuItem (menuTree, menuDoc, "push");
                addMenuItem (menuTree, menuDoc, "force push");
            }

            addMenuItem (menuTree, menuDoc, "incoming outgoing");
        }
        else if (timeline == map::Timeline::behind)
        {
            if (not isDirty)
            {
                addMenuItem (menuTree, menuDoc, "pull merge");
                addMenuItem (menuTree, menuDoc, "pull rebase");
            }
            else
            {
                addMenuItem (menuTree, menuDoc, "dirty pull merge");
            }

            addMenuItem (menuTree, menuDoc, "replace local");
            addMenuItem (menuTree, menuDoc, "incoming outgoing");
        }
        else if (timeline == map::Timeline::diverged)
        {
            if (not isDirty)
            {
                addMenuItem (menuTree, menuDoc, "push auto sync");
                addMenuItem (menuTree, menuDoc, "pull merge diverged");
                addMenuItem (menuTree, menuDoc, "pull rebase");
            }
            else
            {
                addMenuItem (menuTree, menuDoc, "dirty pull merge");
            }

            addMenuItem (menuTree, menuDoc, "force push");
            addMenuItem (menuTree, menuDoc, "replace local");
            addMenuItem (menuTree, menuDoc, "incoming outgoing");
        }
    }

    addMenuSeparator (menuTree);
    addMenuItem (menuTree, menuDoc, isCacheReady ? "history" : "history loading", isCacheReady);
    addMenuItem (menuTree, menuDoc, isCacheReady ? "file history" : "file history loading", isCacheReady);

    if (not hasRemote)
    {
        addMenuSeparator (menuTree);
        addMenuItem (menuTree, menuDoc, "add remote");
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

void TITProcessor::registerEvents()
{
    events.add (Id::numShellExits, [this] (const juce::Identifier&, juce::ValueTree& tree)
    {
        if (tree.hasType (jam::Format::toType (Id::console)))
            git.applyShellExit();
    });

    events.add (Id::numRecords, [this] (const juce::Identifier&, juce::ValueTree&) { git.applyRecords(); });
    events.add (Id::directory, [this] (const juce::Identifier&, juce::ValueTree&) { setHeader(); });
    events.add (Id::isUpdating, [this] (const juce::Identifier&, juce::ValueTree&) { setHeader(); });
    events.add (Id::isCacheReady, [this] (const juce::Identifier&, juce::ValueTree&) { setMenu(); });

    events.add (Id::mode, [this] (const juce::Identifier&, juce::ValueTree&)
    {
        if (static_cast<int> (model->state.getProperty (Id::mode)) == map::EditorMode::startup)
            setModeFromOperation();

        setFooter();
        setMenu();
    });

    auto onFooter = [this] (const juce::Identifier&, juce::ValueTree&) { setFooter(); };

    for (const auto& property : { Id::isQuitConfirmActive, Id::isClearConfirmActive, Id::message,
                                  Id::isRunning, Id::focusedPane, Id::selectedIndex, Id::isRemoteReachable })
        events.add (property, onFooter);
}

void TITProcessor::setHeader()
{
    if (auto headerTree { model->state.getChildWithName (jam::Format::toType (Id::header)) }; headerTree.isValid())
    {
        const auto gitTree { model->state.getChildWithName (jam::Format::toType (Id::git)) };
        const auto isUpdating { static_cast<bool> (model->state.getProperty (Id::isUpdating)) };
        const auto isRepo { static_cast<int> (gitTree.getProperty (Id::operation)) != map::Operation::notRepo };
        const auto isDirty { static_cast<int> (gitTree.getProperty (Id::workingTree)) == map::WorkingTree::dirty };
        const auto style { jam::StyleManager::getInstance()->getConfig (jam::StyleManager::getStyleSheet()) };
        const auto indentCount { static_cast<int> (style.getProperty (jam::Format::toType (Id::descriptionIndent), 3)) };
        const auto space { juce::String::charToString (Chars::space) };
        const auto indent { juce::String::repeatedString (space, indentCount) };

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
    const auto gitTree { model->state.getChildWithName (jam::Format::toType (Id::git)) };
    auto text { getFooterHint (model->state) };

    if (static_cast<bool> (gitTree.getProperty (Id::isUsingLfs)) and not static_cast<bool> (gitTree.getProperty (Id::isLfsBinaryAvailable)))
        text = juce::String::fromUTF8 (text::Footer::lfsMissing);

    if (not static_cast<bool> (model->state.getProperty (Id::isRemoteReachable)))
        text = juce::String::fromUTF8 (text::Footer::remoteUnreachable);

    if (const auto message { model->state.getProperty (Id::message).toString() }; message.isNotEmpty())
        text = message;

    if (static_cast<bool> (model->state.getProperty (Id::isClearConfirmActive)))
        text = juce::String::fromUTF8 (text::Footer::clearConfirm);

    if (static_cast<bool> (model->state.getProperty (Id::isQuitConfirmActive)))
        text = juce::String::fromUTF8 (text::Footer::quitConfirm);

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

    const auto mode { static_cast<int> (model->state.getProperty (Id::mode)) };
    const auto isOperationMenu { mode == map::EditorMode::startup or mode == map::EditorMode::menuNotRepo or mode == map::EditorMode::menuNormal
                                 or mode == map::EditorMode::menuMerging or mode == map::EditorMode::menuRebasing
                                 or mode == map::EditorMode::menuTimeTraveling or mode == map::EditorMode::menuDirtyOperation
                                 or mode == map::EditorMode::menuPinned };

    if (isOperationMenu)
    {
        const auto operation { static_cast<int> (model->state.getChildWithName (jam::Format::toType (Id::git)).getProperty (Id::operation)) };
        model->state.setProperty (Id::mode, static_cast<int> (operationModes.at (static_cast<size_t> (operation))), nullptr);
    }
}

void TITProcessor::setMenu()
{
    const auto& menuDoc { *jam::ConfigDocument::getOrCreate (juce::Identifier { files::titcMenu }) };
    const auto mode { static_cast<int> (model->state.getProperty (Id::mode)) };

    static const auto builders ([]
    {
        jam::Function::Map<int, jam::Function::pointerCapacity, void (juce::ValueTree&, const jam::ConfigDocument&, const juce::ValueTree&)> map;

        map.add (map::EditorMode::menuNotRepo, [] (int, juce::ValueTree& m, const jam::ConfigDocument& d, const juce::ValueTree&)
        {
            addMenuItem (m, d, "init");
            addMenuItem (m, d, "clone");
        });

        map.add (map::EditorMode::menuNormal, [] (int, juce::ValueTree& m, const jam::ConfigDocument& d, const juce::ValueTree& s)
        {
            buildNormalMenu (m, d, s);
        });

        map.add (map::EditorMode::menuMerging, [] (int, juce::ValueTree& m, const jam::ConfigDocument& d, const juce::ValueTree&)
        {
            addMenuItem (m, d, "finalize merge");
            addMenuItem (m, d, "abort merge");
        });

        map.add (map::EditorMode::menuRebasing, [] (int, juce::ValueTree& m, const jam::ConfigDocument& d, const juce::ValueTree&)
        {
            addMenuItem (m, d, "rebase continue");
            addMenuItem (m, d, "rebase abort");
        });

        map.add (map::EditorMode::menuTimeTraveling, [] (int, juce::ValueTree& m, const jam::ConfigDocument& d, const juce::ValueTree& s)
        {
            const auto git { s.getChildWithName (jam::Format::toType (Id::git)) };
            const auto isCacheReady { static_cast<bool> (s.getProperty (Id::isCacheReady)) };
            const auto branch { git.getProperty (Id::originalBranch).toString() };
            const auto returnLabel { branch.isNotEmpty() ? juce::String { "Return to " } + branch : juce::String { "Return to branch" } };

            addMenuItem (m, d, isCacheReady ? "time travel history" : "history loading", isCacheReady);
            addMenuItem (m, d, isCacheReady ? "time travel files history" : "file history loading", isCacheReady);
            addMenuItem (m, d, "time travel return", true, returnLabel);
        });

        map.add (map::EditorMode::menuDirtyOperation, [] (int, juce::ValueTree& m, const jam::ConfigDocument& d, const juce::ValueTree&)
        {
            addMenuItem (m, d, "dirty continue");
            addMenuItem (m, d, "dirty abort");
        });

        map.add (map::EditorMode::menuPinned, [] (int, juce::ValueTree& m, const jam::ConfigDocument& d, const juce::ValueTree& s)
        {
            const auto git { s.getChildWithName (jam::Format::toType (Id::git)) };
            const auto isDirty { static_cast<int> (git.getProperty (Id::workingTree)) == map::WorkingTree::dirty };
            const auto isCacheReady { static_cast<bool> (s.getProperty (Id::isCacheReady)) };

            addMenuItem (m, d, isCacheReady ? "history" : "history loading", isCacheReady);
            addMenuItem (m, d, isCacheReady ? "file history" : "file history loading", isCacheReady);

            if (isDirty)
                addMenuItem (m, d, "reset discard changes");

            addMenuItem (m, d, "unpin");
        });

        map.add (map::EditorMode::menuConfig, [] (int, juce::ValueTree& m, const jam::ConfigDocument& d, const juce::ValueTree& s)
        {
            const auto hasRemote { static_cast<int> (s.getChildWithName (jam::Format::toType (Id::git)).getProperty (Id::remote)) == map::Remote::hasRemote };

            if (hasRemote)
            {
                addMenuItem (m, d, "switch remote");
                addMenuItem (m, d, "remove remote");
            }
            else
            {
                addMenuItem (m, d, "config add remote");
            }

            addMenuSeparator (m);
            addMenuItem (m, d, "branch picker");
            addMenuItem (m, d, "preferences");
            addMenuSeparator (m);
            addMenuItem (m, d, "cancel");
        });

        map.add (map::EditorMode::menuPreferences, [] (int, juce::ValueTree& m, const jam::ConfigDocument& d, const juce::ValueTree& s)
        {
            const auto prefs { s.getChildWithName (jam::Format::toType (Id::preferences)) };
            const auto autoUpdate { static_cast<bool> (prefs.getProperty (jam::Format::toType (Id::autoUpdate))) ? "ON" : "OFF" };
            const auto interval { prefs.getProperty (jam::Format::toType (Id::updateInterval)).toString() + " min" };
            const auto theme { prefs.getProperty (jam::Format::toType (Id::theme)).toString() };

            addMenuItem (m, d, "preferences auto update", true, juce::String { "Auto-update: " } + autoUpdate);
            addMenuItem (m, d, "preferences interval", true, juce::String { "Update Interval: " } + interval);
            addMenuItem (m, d, "preferences theme", true, juce::String { "Theme: " } + theme);
        });

        map.add (map::EditorMode::menuInitializeLocation, [] (int, juce::ValueTree& m, const jam::ConfigDocument& d, const juce::ValueTree&)
        {
            addMenuItem (m, d, "init here");
            addMenuItem (m, d, "init subdir");
        });

        map.add (map::EditorMode::menuCloneLocation, [] (int, juce::ValueTree& m, const jam::ConfigDocument& d, const juce::ValueTree&)
        {
            addMenuItem (m, d, "clone here");
            addMenuItem (m, d, "clone subdir");
        });

        return map;
    }());

    juce::ValueTree menuTree { jam::Format::toType (Id::menu) };

    if (builders.contains (mode))
        builders.get (mode, menuTree, menuDoc, model->state);

    menuTree.setProperty (Id::selectedIndex, 0, nullptr);
    model->state.removeChild (model->state.getChildWithName (jam::Format::toType (Id::menu)), nullptr);
    model->state.appendChild (menuTree, nullptr);
}

void TITProcessor::valueTreePropertyChanged (juce::ValueTree& tree, const juce::Identifier& property)
{
    if (events.contains (property))
        events.get (property, tree);
    else if (tree.hasType (jam::Format::toType (Id::git)))
    {
        setModeFromOperation();
        setHeader();
        setFooter();
        setMenu();
    }
}

void TITProcessor::valueTreeChildAdded (juce::ValueTree& parent, juce::ValueTree&)
{
    if (parent.hasType (jam::Format::toType (Id::header)))
        setHeader();
}