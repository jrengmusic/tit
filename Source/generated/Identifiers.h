/*******************************************************************************
                        Codegen Annotated Source of Truth
————————————————————————————————————————————————————————————————————————————————

            ░░████████████░░████████████░░████████████░░████████████
            ░░████  ░░████░░████  ░░████░░████  ░░████    ░░████
            ░░████        ░░████  ░░████░░████            ░░████
            ░░████        ░░████████████░░████████████    ░░████
            ░░████        ░░████  ░░████        ░░████    ░░████
            ░░████  ░░████░░████  ░░████░░████  ░░████    ░░████
            ░░████████████░░████  ░░████░░████████████    ░░████

————————————————————————————————————————————————————————————————————————————————
                         FOR YOUR EYES ONLY, DO NOT EDIT
********************************************************************************/

/**
 * @file Identifiers.h
 * @brief TIT vocabulary.
 */

#pragma once

namespace Id
{
/*_____________________________________________________________________________*/

/** @brief TIT vocabulary — the words of the tit command line and of the state tree. */

extern const juce::Identifier help;
extern const juce::Identifier tit;
extern const juce::Identifier numKeyPresses;
extern const juce::Identifier git;
extern const juce::Identifier gitEnvironment;
extern const juce::Identifier operation;
extern const juce::Identifier workingTree;
extern const juce::Identifier timeline;
extern const juce::Identifier commitsAhead;
extern const juce::Identifier commitsBehind;
extern const juce::Identifier remote;
extern const juce::Identifier currentBranch;
extern const juce::Identifier currentHash;
extern const juce::Identifier hasUpstream;
extern const juce::Identifier isDetached;
extern const juce::Identifier isTitTimeTravel;
extern const juce::Identifier isUsingLfs;
extern const juce::Identifier isLfsReady;
extern const juce::Identifier isRunning;
extern const juce::Identifier exitCode;
extern const juce::Identifier console;
extern const juce::Identifier shortcut;
extern const juce::Identifier emoji;
extern const juce::Identifier commandLines;
extern const juce::Identifier isQuitConfirmActive;
extern const juce::Identifier isClearConfirmActive;
extern const juce::Identifier remoteUrl;
extern const juce::Identifier pullMergeDiverged;
extern const juce::Identifier history;
extern const juce::Identifier reading;
extern const juce::Identifier selectedIndex;
extern const juce::Identifier isCacheReady;
extern const juce::Identifier numRecords;
extern const juce::Identifier patch;
extern const juce::Identifier numCommits;
extern const juce::Identifier argumentPrefix;
extern const juce::Identifier argumentSuffix;
extern const juce::Identifier historyLoading;
extern const juce::Identifier titStash;
extern const juce::Identifier originalBranch;
extern const juce::Identifier originalHead;
extern const juce::Identifier pinOriginalHead;
extern const juce::Identifier headHash;
extern const juce::Identifier isMerging;
extern const juce::Identifier isRebasing;
extern const juce::Identifier mergeName;
extern const juce::Identifier commitDate;
extern const juce::Identifier conflict;
extern const juce::Identifier branches;
extern const juce::Identifier isCurrent;
extern const juce::Identifier pushedCount;
extern const juce::Identifier rebase;
extern const juce::Identifier hasOriginalStash;
extern const juce::Identifier base;
extern const juce::Identifier ours;
extern const juce::Identifier theirs;
extern const juce::Identifier timeTravelHistory;
extern const juce::Identifier timeTravelFilesHistory;
extern const juce::Identifier preferences;
extern const juce::Identifier autoUpdate;
extern const juce::Identifier updateInterval;
extern const juce::Identifier historyCount;
extern const juce::Identifier isUpdating;
extern const juce::Identifier isRemoteReachable;
extern const juce::Identifier lastActivity;
extern const juce::Identifier setupStep;
extern const juce::Identifier clonePath;
extern const juce::Identifier remoteHead;
extern const juce::Identifier isLfsBinaryAvailable;
extern const juce::Identifier configAddRemote;
extern const juce::Identifier minColumns;
extern const juce::Identifier menuWidth;
extern const juce::Identifier bannerPadding;
extern const juce::Identifier bannerSmallRasterSize;
extern const juce::Identifier bannerLargeRasterSize;
extern const juce::Identifier minRows;
extern const juce::Identifier publicKey;
extern const juce::Identifier listRowHeight;
extern const juce::Identifier branchListWidthRatio;
extern const juce::Identifier conflictListWidthRatio;
extern const juce::Identifier rebaseActionWidth;
extern const juce::Identifier rebaseShaWidth;
extern const juce::Identifier setupContentPadding;
extern const juce::Identifier timelineShaWidth;
extern const juce::Identifier timelineShaGap;
extern const juce::Identifier metadataCardHeight;
extern const juce::Identifier modalSeparatorLength;
extern const juce::Identifier editorVerticalPadding;
extern const juce::Identifier bannerRows;
extern const juce::Identifier descriptionIndent;
extern const juce::Identifier spinner;
extern const juce::Identifier spinnerInterval;
extern const juce::Identifier header;
extern const juce::Identifier separator;
extern const juce::Identifier workingTreeDescription;
extern const juce::Identifier timelineDescription;
extern const juce::Identifier footer;
extern const juce::Identifier isEnabled;
extern const juce::Identifier banner;
extern const juce::Identifier confirmation;
extern const juce::Identifier yes;
extern const juce::Identifier no;
extern const juce::Identifier cancel;
extern const juce::Identifier minLeftWidth;
extern const juce::Identifier minRightWidth;
extern const juce::Identifier minSplitDiffWidth;
extern const juce::Identifier shortHash;
extern const juce::Identifier parents;
extern const juce::Identifier author;
extern const juce::Identifier isoDate;
extern const juce::Identifier relativeDate;
extern const juce::Identifier refs;
extern const juce::Identifier subject;
extern const juce::Identifier hasBody;
extern const juce::Identifier filesChanged;
extern const juce::Identifier insertions;
extern const juce::Identifier deletions;
extern const juce::Identifier isUnsaved;
extern const juce::Identifier oldPath;
extern const juce::Identifier historyState;
extern const juce::Identifier isZoomed;
extern const juce::Identifier isCompareMode;
extern const juce::Identifier compareTarget;
extern const juce::Identifier isAllFilesMode;
extern const juce::Identifier isFullFileMode;
extern const juce::Identifier isSplitDiff;
extern const juce::Identifier isIgnoreWhitespace;
extern const juce::Identifier fileHistoryPath;
extern const juce::Identifier activeModal;
extern const juce::Identifier filterText;
extern const juce::Identifier isFilterLocked;
extern const juce::Identifier toastMessage;
extern const juce::Identifier metadataStub;
extern const juce::Identifier allFiles;
extern const juce::Identifier isActive;
extern const juce::Identifier fileType;
extern const juce::Identifier sizeInfo;
extern const juce::Identifier previewCommand;
extern const juce::Identifier viewerWidth;
extern const juce::Identifier splitPreviewText;
extern const juce::Identifier clipboardText;
extern const juce::Identifier modalMaxWidth;
extern const juce::Identifier modalMaxHeight;
extern const juce::Identifier modalMargin;
extern const juce::Identifier treeIndent;
extern const juce::Identifier searchRows;
extern const juce::Identifier singleLineInputRows;
extern const juce::Identifier splitStep;
extern const juce::Identifier historyMatrix;
extern const juce::Identifier branchMatrix;
extern const juce::Identifier conflictMatrix;
extern const juce::Identifier navigationCommand;
extern const juce::Identifier navigationSeq;
extern const juce::Identifier commitFiles;
extern const juce::Identifier isLoaded;
extern const juce::Identifier chain;
extern const juce::Identifier quit;

/**______________________________END OF NAMESPACE______________________________*/
}// namespace Id
namespace map
{
/*_____________________________________________________________________________*/

/** @brief The readiness of git and SSH on this machine. The first row is the default. */
struct GitEnvironment : public jam::Bimap<int>
{
    GitEnvironment() : jam::Bimap<int> { {
            { ready,      juce::String::fromUTF8 ("ready") },
            { needsSetup, juce::String::fromUTF8 ("needsSetup") },
            { missingGit, juce::String::fromUTF8 ("missingGit") },
            { missingSsh, juce::String::fromUTF8 ("missingSsh") },
    } } {}

    enum value : int
    {
        ready      = 0,
        needsSetup = 1,
        missingGit = 2,
        missingSsh = 3,
    };

    static GitEnvironment* getInstance() noexcept
    {
        return jam::SharedInstance<GitEnvironment>::getInstance();
    }
};
/** @brief The local file changes. The first row is the default. */
struct WorkingTree : public jam::Bimap<int>
{
    WorkingTree() : jam::Bimap<int> { {
            { clean, juce::String::fromUTF8 ("clean") },
            { dirty, juce::String::fromUTF8 ("dirty") },
    } } {}

    enum value : int
    {
        clean = 0,
        dirty = 1,
    };

    static WorkingTree* getInstance() noexcept
    {
        return jam::SharedInstance<WorkingTree>::getInstance();
    }
};
/** @brief The local branch against its remote. The first row means no comparison: no remote, no commit, or an operation that is not normal. */
struct Timeline : public jam::Bimap<int>
{
    Timeline() : jam::Bimap<int> { {
            { none,     juce::String::fromUTF8 ("none") },
            { inSync,   juce::String::fromUTF8 ("inSync") },
            { ahead,    juce::String::fromUTF8 ("ahead") },
            { behind,   juce::String::fromUTF8 ("behind") },
            { diverged, juce::String::fromUTF8 ("diverged") },
    } } {}

    enum value : int
    {
        none     = 0,
        inSync   = 1,
        ahead    = 2,
        behind   = 3,
        diverged = 4,
    };

    static Timeline* getInstance() noexcept
    {
        return jam::SharedInstance<Timeline>::getInstance();
    }
};
/** @brief The git operation in progress. The first row is the default. */
struct Operation : public jam::Bimap<int>
{
    Operation() : jam::Bimap<int> { {
            { notRepo,        juce::String::fromUTF8 ("notRepo") },
            { normal,         juce::String::fromUTF8 ("normal") },
            { merging,        juce::String::fromUTF8 ("merging") },
            { conflicted,     juce::String::fromUTF8 ("conflicted") },
            { rebasing,       juce::String::fromUTF8 ("rebasing") },
            { timeTraveling,  juce::String::fromUTF8 ("timeTraveling") },
            { dirtyOperation, juce::String::fromUTF8 ("dirtyOperation") },
            { rewinding,      juce::String::fromUTF8 ("rewinding") },
            { pinned,         juce::String::fromUTF8 ("pinned") },
    } } {}

    enum value : int
    {
        notRepo        = 0,
        normal         = 1,
        merging        = 2,
        conflicted     = 3,
        rebasing       = 4,
        timeTraveling  = 5,
        dirtyOperation = 6,
        rewinding      = 7,
        pinned         = 8,
    };

    static Operation* getInstance() noexcept
    {
        return jam::SharedInstance<Operation>::getInstance();
    }
};
/** @brief The presence of a remote. The first row is the default. */
struct Remote : public jam::Bimap<int>
{
    Remote() : jam::Bimap<int> { {
            { noRemote,  juce::String::fromUTF8 ("noRemote") },
            { hasRemote, juce::String::fromUTF8 ("hasRemote") },
    } } {}

    enum value : int
    {
        noRemote  = 0,
        hasRemote = 1,
    };

    static Remote* getInstance() noexcept
    {
        return jam::SharedInstance<Remote>::getInstance();
    }
};
/** @brief The panes of the history browser. */
struct Pane : public jam::Bimap<int>
{
    Pane() : jam::Bimap<int> { {
            { records, juce::String::fromUTF8 ("records") },
            { text,    juce::String::fromUTF8 ("text") },
            { files,   juce::String::fromUTF8 ("files") },
    } } {}

    enum value : int
    {
        records = 0,
        text    = 1,
        files   = 2,
    };

    static Pane* getInstance() noexcept
    {
        return jam::SharedInstance<Pane>::getInstance();
    }
};
/** @brief Modal overlays of the history explorer. */
struct HistoryModal : public jam::Bimap<int>
{
    HistoryModal() : jam::Bimap<int> { {
            { none,          juce::String::fromUTF8 ("none") },
            { commitInspect, juce::String::fromUTF8 ("commitInspect") },
            { help,          juce::String::fromUTF8 ("help") },
    } } {}

    enum value : int
    {
        none          = 0,
        commitInspect = 1,
        help          = 2,
    };

    static HistoryModal* getInstance() noexcept
    {
        return jam::SharedInstance<HistoryModal>::getInstance();
    }
};
/** @brief The active layout state of the History Explorer. */
struct HistoryState : public jam::Bimap<int>
{
    HistoryState() : jam::Bimap<int> { {
            { browse,  juce::String::fromUTF8 ("browse") },
            { inspect, juce::String::fromUTF8 ("inspect") },
    } } {}

    enum value : int
    {
        browse  = 0,
        inspect = 1,
    };

    static HistoryState* getInstance() noexcept
    {
        return jam::SharedInstance<HistoryState>::getInstance();
    }
};
/** @brief The panes of the conflict resolver. */
struct ConflictPane : public jam::Bimap<int>
{
    ConflictPane() : jam::Bimap<int> { {
            { files,  juce::String::fromUTF8 ("files") },
            { base,   juce::String::fromUTF8 ("base") },
            { ours,   juce::String::fromUTF8 ("ours") },
            { theirs, juce::String::fromUTF8 ("theirs") },
    } } {}

    enum value : int
    {
        files  = 0,
        base   = 1,
        ours   = 2,
        theirs = 3,
    };

    static ConflictPane* getInstance() noexcept
    {
        return jam::SharedInstance<ConflictPane>::getInstance();
    }
};
/** @brief The steps of the setup wizard. */
struct SetupStep : public jam::Bimap<int>
{
    SetupStep() : jam::Bimap<int> { {
            { welcome,       juce::String::fromUTF8 ("welcome") },
            { prerequisites, juce::String::fromUTF8 ("prerequisites") },
            { email,         juce::String::fromUTF8 ("email") },
            { generate,      juce::String::fromUTF8 ("generate") },
            { displayKey,    juce::String::fromUTF8 ("displayKey") },
            { complete,      juce::String::fromUTF8 ("complete") },
            { error,         juce::String::fromUTF8 ("error") },
    } } {}

    enum value : int
    {
        welcome       = 0,
        prerequisites = 1,
        email         = 2,
        generate      = 3,
        displayKey    = 4,
        complete      = 5,
        error         = 6,
    };

    static SetupStep* getInstance() noexcept
    {
        return jam::SharedInstance<SetupStep>::getInstance();
    }
};
/** @brief Command-id to command-name map for TIT. */
struct CommandId : public jam::Bimap<int, juce::Identifier>
{
    CommandId() : jam::Bimap<int, juce::Identifier> { {
            { push,                    juce::Identifier { "push" } },
            { pushAutoSync,            juce::Identifier { "pushAutoSync" } },
            { finalizeMerge,           juce::Identifier { "finalizeMerge" } },
            { abortMerge,              juce::Identifier { "abortMerge" } },
            { rebaseContinue,          juce::Identifier { "rebaseContinue" } },
            { rebaseAbort,             juce::Identifier { "rebaseAbort" } },
            { commit,                  juce::Identifier { "commit" } },
            { commitPush,              juce::Identifier { "commitPush" } },
            { resetDiscardChanges,     juce::Identifier { "resetDiscardChanges" } },
            { forcePush,               juce::Identifier { "forcePush" } },
            { replaceLocal,            juce::Identifier { "replaceLocal" } },
            { pullMerge,               juce::Identifier { "pullMerge" } },
            { cancel,                  juce::Identifier { "cancel" } },
            { inputSubmit,             juce::Identifier { "inputSubmit" } },
            { history,                 juce::Identifier { "history" } },
            { viewChanges,             juce::Identifier { "viewChanges" } },
            { incomingOutgoing,        juce::Identifier { "incomingOutgoing" } },
            { historyTab,              juce::Identifier { "historyTab" } },
            { functionHistory,         juce::Identifier { "functionHistory" } },
            { searchHistory,           juce::Identifier { "searchHistory" } },
            { searchSubmit,            juce::Identifier { "searchSubmit" } },
            { copyHash,                juce::Identifier { "copyHash" } },
            { copyFullHash,            juce::Identifier { "copyFullHash" } },
            { rewind,                  juce::Identifier { "rewind" } },
            { dirtyPullMerge,          juce::Identifier { "dirtyPullMerge" } },
            { dirtyContinue,           juce::Identifier { "dirtyContinue" } },
            { dirtyAbort,              juce::Identifier { "dirtyAbort" } },
            { timeTravel,              juce::Identifier { "timeTravel" } },
            { timeTravelReturn,        juce::Identifier { "timeTravelReturn" } },
            { pin,                     juce::Identifier { "pin" } },
            { unpin,                   juce::Identifier { "unpin" } },
            { addRemote,               juce::Identifier { "addRemote" } },
            { pullRebase,              juce::Identifier { "pullRebase" } },
            { conflictSpace,           juce::Identifier { "conflictSpace" } },
            { conflictEnter,           juce::Identifier { "conflictEnter" } },
            { branchPicker,            juce::Identifier { "branchPicker" } },
            { branchPickerEnter,       juce::Identifier { "branchPickerEnter" } },
            { branchPickerAdd,         juce::Identifier { "branchPickerAdd" } },
            { branchPickerMerge,       juce::Identifier { "branchPickerMerge" } },
            { branchPickerDelete,      juce::Identifier { "branchPickerDelete" } },
            { branchPickerRebase,      juce::Identifier { "branchPickerRebase" } },
            { newBranchNameSubmit,     juce::Identifier { "newBranchNameSubmit" } },
            { rebaseInteractive,       juce::Identifier { "rebaseInteractive" } },
            { rebaseSquash,            juce::Identifier { "rebaseSquash" } },
            { rebaseFixup,             juce::Identifier { "rebaseFixup" } },
            { rebaseReword,            juce::Identifier { "rebaseReword" } },
            { rebaseDrop,              juce::Identifier { "rebaseDrop" } },
            { rebaseMoveDown,          juce::Identifier { "rebaseMoveDown" } },
            { rebaseMoveUp,            juce::Identifier { "rebaseMoveUp" } },
            { rebaseApply,             juce::Identifier { "rebaseApply" } },
            { rewordSubmit,            juce::Identifier { "rewordSubmit" } },
            { config,                  juce::Identifier { "config" } },
            { preferences,             juce::Identifier { "preferences" } },
            { switchRemote,            juce::Identifier { "switchRemote" } },
            { removeRemote,            juce::Identifier { "removeRemote" } },
            { init,                    juce::Identifier { "init" } },
            { clone,                   juce::Identifier { "clone" } },
            { initHere,                juce::Identifier { "initHere" } },
            { initSubdir,              juce::Identifier { "initSubdir" } },
            { cloneHere,               juce::Identifier { "cloneHere" } },
            { cloneSubdir,             juce::Identifier { "cloneSubdir" } },
            { initialBranchNameSubmit, juce::Identifier { "initialBranchNameSubmit" } },
            { repositoryNameSubmit,    juce::Identifier { "repositoryNameSubmit" } },
            { repositoryUrlSubmit,     juce::Identifier { "repositoryUrlSubmit" } },
            { remoteUrlSubmit,         juce::Identifier { "remoteUrlSubmit" } },
            { emailSubmit,             juce::Identifier { "emailSubmit" } },
            { setupWizardEnter,        juce::Identifier { "setupWizardEnter" } },
            { preferencesAutoUpdate,   juce::Identifier { "preferencesAutoUpdate" } },
            { preferencesInterval,     juce::Identifier { "preferencesInterval" } },
            { preferencesIncrement,    juce::Identifier { "preferencesIncrement" } },
            { preferencesDecrement,    juce::Identifier { "preferencesDecrement" } },
            { preferencesIncrementTen, juce::Identifier { "preferencesIncrementTen" } },
            { preferencesDecrementTen, juce::Identifier { "preferencesDecrementTen" } },
            { historyFocusLeft,        juce::Identifier { "historyFocusLeft" } },
            { historyFocusRight,       juce::Identifier { "historyFocusRight" } },
            { historyFocusNext,        juce::Identifier { "historyFocusNext" } },
            { historyShrinkLeft,       juce::Identifier { "historyShrinkLeft" } },
            { historyGrowLeft,         juce::Identifier { "historyGrowLeft" } },
            { historyResetSplit,       juce::Identifier { "historyResetSplit" } },
            { historyZoom,             juce::Identifier { "historyZoom" } },
            { historyToggleAllFiles,   juce::Identifier { "historyToggleAllFiles" } },
            { historyToggleFullFile,   juce::Identifier { "historyToggleFullFile" } },
            { historyToggleSplitDiff,  juce::Identifier { "historyToggleSplitDiff" } },
            { historyToggleWhitespace, juce::Identifier { "historyToggleWhitespace" } },
            { historyToggleCompare,    juce::Identifier { "historyToggleCompare" } },
            { historyFileHistory,      juce::Identifier { "historyFileHistory" } },
            { historyCommitDetails,    juce::Identifier { "historyCommitDetails" } },
            { historyHelp,             juce::Identifier { "historyHelp" } },
            { historyCopyCommit,       juce::Identifier { "historyCopyCommit" } },
            { historyNextHunk,         juce::Identifier { "historyNextHunk" } },
            { historyPrevHunk,         juce::Identifier { "historyPrevHunk" } },
            { historyNextMatch,        juce::Identifier { "historyNextMatch" } },
            { historyPrevMatch,        juce::Identifier { "historyPrevMatch" } },
            { historyTop,              juce::Identifier { "historyTop" } },
            { historyBottom,           juce::Identifier { "historyBottom" } },
            { historyHalfPageDown,     juce::Identifier { "historyHalfPageDown" } },
            { historyHalfPageUp,       juce::Identifier { "historyHalfPageUp" } },
    } } {}

    enum value : int
    {
        push                    = 0x4a00001,
        pushAutoSync            = 0x4a00002,
        finalizeMerge           = 0x4a00003,
        abortMerge              = 0x4a00004,
        rebaseContinue          = 0x4a00005,
        rebaseAbort             = 0x4a00006,
        commit                  = 0x4a00007,
        commitPush              = 0x4a00008,
        resetDiscardChanges     = 0x4a00009,
        forcePush               = 0x4a0000a,
        replaceLocal            = 0x4a0000b,
        pullMerge               = 0x4a0000c,
        cancel                  = 0x4a00013,
        inputSubmit             = 0x4a00014,
        history                 = 0x4a00015,
        viewChanges             = 0x4a00017,
        incomingOutgoing        = 0x4a00018,
        historyTab              = 0x4a0001b,
        functionHistory         = 0x4a0001c,
        searchHistory           = 0x4a0001d,
        searchSubmit            = 0x4a0001e,
        copyHash                = 0x4a0001f,
        copyFullHash            = 0x4a00020,
        rewind                  = 0x4a00021,
        dirtyPullMerge          = 0x4a00022,
        dirtyContinue           = 0x4a00023,
        dirtyAbort              = 0x4a00024,
        timeTravel              = 0x4a00025,
        timeTravelReturn        = 0x4a00026,
        pin                     = 0x4a00027,
        unpin                   = 0x4a00028,
        addRemote               = 0x4a00029,
        pullRebase              = 0x4a0002a,
        conflictSpace           = 0x4a0002b,
        conflictEnter           = 0x4a0002c,
        branchPicker            = 0x4a0002d,
        branchPickerEnter       = 0x4a0002e,
        branchPickerAdd         = 0x4a0002f,
        branchPickerMerge       = 0x4a00030,
        branchPickerDelete      = 0x4a00031,
        branchPickerRebase      = 0x4a00032,
        newBranchNameSubmit     = 0x4a00033,
        rebaseInteractive       = 0x4a00034,
        rebaseSquash            = 0x4a00035,
        rebaseFixup             = 0x4a00036,
        rebaseReword            = 0x4a00037,
        rebaseDrop              = 0x4a00038,
        rebaseMoveDown          = 0x4a00039,
        rebaseMoveUp            = 0x4a0003a,
        rebaseApply             = 0x4a0003b,
        rewordSubmit            = 0x4a0003c,
        config                  = 0x4a0003d,
        preferences             = 0x4a0003e,
        switchRemote            = 0x4a0003f,
        removeRemote            = 0x4a00040,
        init                    = 0x4a00041,
        clone                   = 0x4a00042,
        initHere                = 0x4a00043,
        initSubdir              = 0x4a00044,
        cloneHere               = 0x4a00045,
        cloneSubdir             = 0x4a00046,
        initialBranchNameSubmit = 0x4a00047,
        repositoryNameSubmit    = 0x4a00048,
        repositoryUrlSubmit     = 0x4a00049,
        remoteUrlSubmit         = 0x4a0004a,
        emailSubmit             = 0x4a0004b,
        setupWizardEnter        = 0x4a0004c,
        preferencesAutoUpdate   = 0x4a0004d,
        preferencesInterval     = 0x4a0004e,
        preferencesIncrement    = 0x4a00050,
        preferencesDecrement    = 0x4a00051,
        preferencesIncrementTen = 0x4a00052,
        preferencesDecrementTen = 0x4a00053,
        historyFocusLeft        = 0x4a00054,
        historyFocusRight       = 0x4a00055,
        historyFocusNext        = 0x4a00056,
        historyShrinkLeft       = 0x4a00057,
        historyGrowLeft         = 0x4a00058,
        historyResetSplit       = 0x4a00059,
        historyZoom             = 0x4a0005a,
        historyToggleAllFiles   = 0x4a0005b,
        historyToggleFullFile   = 0x4a0005c,
        historyToggleSplitDiff  = 0x4a0005d,
        historyToggleWhitespace = 0x4a0005e,
        historyToggleCompare    = 0x4a0005f,
        historyFileHistory      = 0x4a00060,
        historyCommitDetails    = 0x4a00061,
        historyHelp             = 0x4a00062,
        historyCopyCommit       = 0x4a00063,
        historyNextHunk         = 0x4a00064,
        historyPrevHunk         = 0x4a00065,
        historyNextMatch        = 0x4a00066,
        historyPrevMatch        = 0x4a00067,
        historyTop              = 0x4a00068,
        historyBottom           = 0x4a00069,
        historyHalfPageDown     = 0x4a0006a,
        historyHalfPageUp       = 0x4a0006b,
    };

    static CommandId* getInstance() noexcept
    {
        return jam::SharedInstance<CommandId>::getInstance();
    }
};
/** @brief Confirmation dialogs of TIT. */
struct Confirmation : public jam::Bimap<int>
{
    Confirmation() : jam::Bimap<int> { {
            { forcePush,                  juce::String::fromUTF8 ("forcePush") },
            { hardReset,                  juce::String::fromUTF8 ("hardReset") },
            { pullMerge,                  juce::String::fromUTF8 ("pullMerge") },
            { pullMergeDiverged,          juce::String::fromUTF8 ("pullMergeDiverged") },
            { discardChangesRemoteChoice, juce::String::fromUTF8 ("discardChangesRemoteChoice") },
            { discardChangesLocal,        juce::String::fromUTF8 ("discardChangesLocal") },
            { rewind,                     juce::String::fromUTF8 ("rewind") },
            { dirtyPull,                  juce::String::fromUTF8 ("dirtyPull") },
            { timeTravel,                 juce::String::fromUTF8 ("timeTravel") },
            { timeTravelReturn,           juce::String::fromUTF8 ("timeTravelReturn") },
            { stashNotFound,              juce::String::fromUTF8 ("stashNotFound") },
            { timeTravelReturnDirty,      juce::String::fromUTF8 ("timeTravelReturnDirty") },
            { timeTravelReturnDirtyStash, juce::String::fromUTF8 ("timeTravelReturnDirtyStash") },
            { branchSwitchDirty,          juce::String::fromUTF8 ("branchSwitchDirty") },
            { branchDelete,               juce::String::fromUTF8 ("branchDelete") },
            { mergeBranch,                juce::String::fromUTF8 ("mergeBranch") },
            { mergeBranchDirty,           juce::String::fromUTF8 ("mergeBranchDirty") },
            { pin,                        juce::String::fromUTF8 ("pin") },
            { pinDirty,                   juce::String::fromUTF8 ("pinDirty") },
            { unpin,                      juce::String::fromUTF8 ("unpin") },
            { unpinDirty,                 juce::String::fromUTF8 ("unpinDirty") },
            { pullRebase,                 juce::String::fromUTF8 ("pullRebase") },
            { rebaseBranch,               juce::String::fromUTF8 ("rebaseBranch") },
            { rebaseBranchDirty,          juce::String::fromUTF8 ("rebaseBranchDirty") },
            { rebaseInteractive,          juce::String::fromUTF8 ("rebaseInteractive") },
            { removeRemote,               juce::String::fromUTF8 ("removeRemote") },
            { branchMismatch,             juce::String::fromUTF8 ("branchMismatch") },
    } } {}

    enum value : int
    {
        forcePush                  = 0,
        hardReset                  = 1,
        pullMerge                  = 2,
        pullMergeDiverged          = 3,
        discardChangesRemoteChoice = 4,
        discardChangesLocal        = 5,
        rewind                     = 6,
        dirtyPull                  = 7,
        timeTravel                 = 8,
        timeTravelReturn           = 9,
        stashNotFound              = 10,
        timeTravelReturnDirty      = 11,
        timeTravelReturnDirtyStash = 12,
        branchSwitchDirty          = 13,
        branchDelete               = 14,
        mergeBranch                = 15,
        mergeBranchDirty           = 16,
        pin                        = 17,
        pinDirty                   = 18,
        unpin                      = 19,
        unpinDirty                 = 20,
        pullRebase                 = 21,
        rebaseBranch               = 22,
        rebaseBranchDirty          = 23,
        rebaseInteractive          = 24,
        removeRemote               = 25,
        branchMismatch             = 26,
    };

    static Confirmation* getInstance() noexcept
    {
        return jam::SharedInstance<Confirmation>::getInstance();
    }
};
/** @brief Git console keyword set. */
struct ConsoleKeyword : public jam::Bimap<int>
{
    ConsoleKeyword() : jam::Bimap<int> { {
            { tokenFatal,        juce::String::fromUTF8 ("fatal") },
            { tokenError,        juce::String::fromUTF8 ("error") },
            { tokenRejected,     juce::String::fromUTF8 ("rejected") },
            { tokenConflict,     juce::String::fromUTF8 ("CONFLICT") },
            { tokenFailed,       juce::String::fromUTF8 ("Failed") },
            { tokenAborted,      juce::String::fromUTF8 ("Aborted") },
            { tokenWarning,      juce::String::fromUTF8 ("warning") },
            { tokenHint,         juce::String::fromUTF8 ("hint") },
            { tokenDiverged,     juce::String::fromUTF8 ("diverged") },
            { tokenBehind,       juce::String::fromUTF8 ("behind") },
            { tokenDone,         juce::String::fromUTF8 ("Done") },
            { tokenEverything,   juce::String::fromUTF8 ("Everything") },
            { tokenSuccessfully, juce::String::fromUTF8 ("Successfully") },
            { tokenAlready,      juce::String::fromUTF8 ("Already") },
            { tokenRemote,       juce::String::fromUTF8 ("remote") },
            { tokenHead,         juce::String::fromUTF8 ("HEAD") },
            { tokenOrigin,       juce::String::fromUTF8 ("origin") },
            { tokenBranch,       juce::String::fromUTF8 ("branch") },
            { tokenTag,          juce::String::fromUTF8 ("tag") },
            { tokenStash,        juce::String::fromUTF8 ("stash") },
            { tokenCommit,       juce::String::fromUTF8 ("commit") },
            { tokenMerge,        juce::String::fromUTF8 ("merge") },
            { tokenRebase,       juce::String::fromUTF8 ("rebase") },
            { tokenPush,         juce::String::fromUTF8 ("push") },
            { tokenPull,         juce::String::fromUTF8 ("pull") },
            { tokenFetch,        juce::String::fromUTF8 ("fetch") },
    } } {}

    enum value : int
    {
        tokenFatal        = 0,
        tokenError        = 1,
        tokenRejected     = 2,
        tokenConflict     = 3,
        tokenFailed       = 4,
        tokenAborted      = 5,
        tokenWarning      = 6,
        tokenHint         = 7,
        tokenDiverged     = 8,
        tokenBehind       = 9,
        tokenDone         = 10,
        tokenEverything   = 11,
        tokenSuccessfully = 12,
        tokenAlready      = 13,
        tokenRemote       = 14,
        tokenHead         = 15,
        tokenOrigin       = 16,
        tokenBranch       = 17,
        tokenTag          = 18,
        tokenStash        = 19,
        tokenCommit       = 20,
        tokenMerge        = 21,
        tokenRebase       = 22,
        tokenPush         = 23,
        tokenPull         = 24,
        tokenFetch        = 25,
    };

    static ConsoleKeyword* getInstance() noexcept
    {
        return jam::SharedInstance<ConsoleKeyword>::getInstance();
    }
};
/** @brief Terminal chain subtrees of TIT. */
struct Chain : public jam::Bimap<int, juce::Identifier>
{
    Chain() : jam::Bimap<int, juce::Identifier> { {
            { console, juce::Identifier { "console" } },
            { patch,   juce::Identifier { "patch" } },
            { base,    juce::Identifier { "base" } },
            { ours,    juce::Identifier { "ours" } },
            { theirs,  juce::Identifier { "theirs" } },
    } } {}

    enum value : int
    {
        console = 0,
        patch   = 1,
        base    = 2,
        ours    = 3,
        theirs  = 4,
    };

    static Chain* getInstance() noexcept
    {
        return jam::SharedInstance<Chain>::getInstance();
    }
};

/**______________________________END OF NAMESPACE______________________________*/
}// namespace map
