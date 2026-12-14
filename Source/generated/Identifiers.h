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

extern const jam::Identifier help;
extern const jam::Identifier tit;
extern const jam::Identifier numKeyPresses;
extern const jam::Identifier git;
extern const jam::Identifier gitEnvironment;
extern const jam::Identifier operation;
extern const jam::Identifier workingTree;
extern const jam::Identifier timeline;
extern const jam::Identifier commitsAhead;
extern const jam::Identifier commitsBehind;
extern const jam::Identifier remote;
extern const jam::Identifier currentBranch;
extern const jam::Identifier currentHash;
extern const jam::Identifier hasUpstream;
extern const jam::Identifier isDetached;
extern const jam::Identifier isTitTimeTravel;
extern const jam::Identifier isUsingLfs;
extern const jam::Identifier isLfsReady;
extern const jam::Identifier isRunning;
extern const jam::Identifier exitCode;
extern const jam::Identifier console;
extern const jam::Identifier shortcut;
extern const jam::Identifier emoji;
extern const jam::Identifier commandLines;
extern const jam::Identifier isQuitConfirmActive;
extern const jam::Identifier isClearConfirmActive;
extern const jam::Identifier remoteUrl;
extern const jam::Identifier pullMergeDiverged;
extern const jam::Identifier history;
extern const jam::Identifier reading;
extern const jam::Identifier selectedIndex;
extern const jam::Identifier isCacheReady;
extern const jam::Identifier numRecords;
extern const jam::Identifier patch;
extern const jam::Identifier numCommits;
extern const jam::Identifier argumentPrefix;
extern const jam::Identifier argumentSuffix;
extern const jam::Identifier historyLoading;
extern const jam::Identifier titStash;
extern const jam::Identifier originalBranch;
extern const jam::Identifier originalHead;
extern const jam::Identifier pinOriginalHead;
extern const jam::Identifier headHash;
extern const jam::Identifier isMerging;
extern const jam::Identifier isRebasing;
extern const jam::Identifier mergeName;
extern const jam::Identifier commitDate;
extern const jam::Identifier conflict;
extern const jam::Identifier branches;
extern const jam::Identifier isCurrent;
extern const jam::Identifier pushedCount;
extern const jam::Identifier rebase;
extern const jam::Identifier hasOriginalStash;
extern const jam::Identifier base;
extern const jam::Identifier ours;
extern const jam::Identifier theirs;
extern const jam::Identifier timeTravelHistory;
extern const jam::Identifier timeTravelFilesHistory;
extern const jam::Identifier preferences;
extern const jam::Identifier autoUpdate;
extern const jam::Identifier updateInterval;
extern const jam::Identifier historyCount;
extern const jam::Identifier isUpdating;
extern const jam::Identifier isRemoteReachable;
extern const jam::Identifier lastActivity;
extern const jam::Identifier setupStep;
extern const jam::Identifier clonePath;
extern const jam::Identifier remoteHead;
extern const jam::Identifier isLfsBinaryAvailable;
extern const jam::Identifier configAddRemote;
extern const jam::Identifier minColumns;
extern const jam::Identifier menuWidth;
extern const jam::Identifier bannerPadding;
extern const jam::Identifier bannerSmallRasterSize;
extern const jam::Identifier bannerLargeRasterSize;
extern const jam::Identifier minRows;
extern const jam::Identifier publicKey;
extern const jam::Identifier branchListWidthRatio;
extern const jam::Identifier conflictListWidthRatio;
extern const jam::Identifier rebaseActionWidth;
extern const jam::Identifier rebaseShaWidth;
extern const jam::Identifier setupContentPadding;
extern const jam::Identifier timelineShaWidth;
extern const jam::Identifier timelineShaGap;
extern const jam::Identifier metadataCardHeight;
extern const jam::Identifier modalSeparatorLength;
extern const jam::Identifier editorVerticalPadding;
extern const jam::Identifier bannerRows;
extern const jam::Identifier descriptionIndent;
extern const jam::Identifier spinner;
extern const jam::Identifier header;
extern const jam::Identifier separator;
extern const jam::Identifier workingTreeDescription;
extern const jam::Identifier timelineDescription;
extern const jam::Identifier footer;
extern const jam::Identifier isEnabled;
extern const jam::Identifier banner;
extern const jam::Identifier confirmation;
extern const jam::Identifier yes;
extern const jam::Identifier no;
extern const jam::Identifier cancel;
extern const jam::Identifier minLeftWidth;
extern const jam::Identifier minRightWidth;
extern const jam::Identifier minSplitDiffWidth;
extern const jam::Identifier shortHash;
extern const jam::Identifier parents;
extern const jam::Identifier author;
extern const jam::Identifier isoDate;
extern const jam::Identifier relativeDate;
extern const jam::Identifier refs;
extern const jam::Identifier subject;
extern const jam::Identifier hasBody;
extern const jam::Identifier filesChanged;
extern const jam::Identifier insertions;
extern const jam::Identifier deletions;
extern const jam::Identifier isUnsaved;
extern const jam::Identifier oldPath;
extern const jam::Identifier historyState;
extern const jam::Identifier isZoomed;
extern const jam::Identifier isCompareMode;
extern const jam::Identifier compareTarget;
extern const jam::Identifier isAllFilesMode;
extern const jam::Identifier isFullFileMode;
extern const jam::Identifier isSplitDiff;
extern const jam::Identifier isIgnoreWhitespace;
extern const jam::Identifier fileHistoryPath;
extern const jam::Identifier activeModal;
extern const jam::Identifier filterText;
extern const jam::Identifier isFilterLocked;
extern const jam::Identifier toastMessage;
extern const jam::Identifier metadataStub;
extern const jam::Identifier allFiles;
extern const jam::Identifier isActive;
extern const jam::Identifier fileType;
extern const jam::Identifier sizeInfo;
extern const jam::Identifier previewCommand;
extern const jam::Identifier viewerWidth;
extern const jam::Identifier splitPreviewText;
extern const jam::Identifier clipboardText;
extern const jam::Identifier modalMaxWidth;
extern const jam::Identifier modalMaxHeight;
extern const jam::Identifier modalMargin;
extern const jam::Identifier modalPaddingHorizontal;
extern const jam::Identifier modalPaddingVertical;
extern const jam::Identifier listRowPaddingRight;
extern const jam::Identifier listRowMarginRight;
extern const jam::Identifier commitRowMarginRight;
extern const jam::Identifier metadataCardPaddingHorizontal;
extern const jam::Identifier metadataCardPaddingVertical;
extern const jam::Identifier inputGapRows;
extern const jam::Identifier setupContentPaddingVertical;
extern const jam::Identifier treeIndent;
extern const jam::Identifier searchRows;
extern const jam::Identifier singleLineInputRows;
extern const jam::Identifier splitStep;
extern const jam::Identifier historyMatrix;
extern const jam::Identifier branchMatrix;
extern const jam::Identifier conflictMatrix;
extern const jam::Identifier navigationCommand;
extern const jam::Identifier navigationSeq;
extern const jam::Identifier commitFiles;
extern const jam::Identifier isLoaded;
extern const jam::Identifier chain;
extern const jam::Identifier quit;

/**______________________________END OF NAMESPACE______________________________*/
}// namespace Id
namespace map
{
/*_____________________________________________________________________________*/

/** @brief The readiness of git and SSH on this machine. The first row is the default. */
struct GitEnvironment : public jam::Bimap<int>
{
    GitEnvironment() : jam::Bimap<int> { {
            { ready,      jam::String { "ready" } },
            { needsSetup, jam::String { "needsSetup" } },
            { missingGit, jam::String { "missingGit" } },
            { missingSsh, jam::String { "missingSsh" } },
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
            { clean, jam::String { "clean" } },
            { dirty, jam::String { "dirty" } },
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
            { none,     jam::String { "none" } },
            { inSync,   jam::String { "inSync" } },
            { ahead,    jam::String { "ahead" } },
            { behind,   jam::String { "behind" } },
            { diverged, jam::String { "diverged" } },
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
            { notRepo,        jam::String { "notRepo" } },
            { normal,         jam::String { "normal" } },
            { merging,        jam::String { "merging" } },
            { conflicted,     jam::String { "conflicted" } },
            { rebasing,       jam::String { "rebasing" } },
            { timeTraveling,  jam::String { "timeTraveling" } },
            { dirtyOperation, jam::String { "dirtyOperation" } },
            { rewinding,      jam::String { "rewinding" } },
            { pinned,         jam::String { "pinned" } },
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
            { noRemote,  jam::String { "noRemote" } },
            { hasRemote, jam::String { "hasRemote" } },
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
            { records, jam::String { "records" } },
            { text,    jam::String { "text" } },
            { files,   jam::String { "files" } },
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
            { none,          jam::String { "none" } },
            { commitInspect, jam::String { "commitInspect" } },
            { help,          jam::String { "help" } },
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
            { browse,  jam::String { "browse" } },
            { inspect, jam::String { "inspect" } },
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
            { files,  jam::String { "files" } },
            { base,   jam::String { "base" } },
            { ours,   jam::String { "ours" } },
            { theirs, jam::String { "theirs" } },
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
            { welcome,       jam::String { "welcome" } },
            { prerequisites, jam::String { "prerequisites" } },
            { email,         jam::String { "email" } },
            { generate,      jam::String { "generate" } },
            { displayKey,    jam::String { "displayKey" } },
            { complete,      jam::String { "complete" } },
            { error,         jam::String { "error" } },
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
struct CommandId : public jam::Bimap<int, jam::Identifier>
{
    CommandId() : jam::Bimap<int, jam::Identifier> { {
            { push,                    jam::Identifier { "push" } },
            { pushAutoSync,            jam::Identifier { "pushAutoSync" } },
            { finalizeMerge,           jam::Identifier { "finalizeMerge" } },
            { abortMerge,              jam::Identifier { "abortMerge" } },
            { rebaseContinue,          jam::Identifier { "rebaseContinue" } },
            { rebaseAbort,             jam::Identifier { "rebaseAbort" } },
            { commit,                  jam::Identifier { "commit" } },
            { commitPush,              jam::Identifier { "commitPush" } },
            { resetDiscardChanges,     jam::Identifier { "resetDiscardChanges" } },
            { forcePush,               jam::Identifier { "forcePush" } },
            { replaceLocal,            jam::Identifier { "replaceLocal" } },
            { pullMerge,               jam::Identifier { "pullMerge" } },
            { cancel,                  jam::Identifier { "cancel" } },
            { inputSubmit,             jam::Identifier { "inputSubmit" } },
            { history,                 jam::Identifier { "history" } },
            { incomingOutgoing,        jam::Identifier { "incomingOutgoing" } },
            { historyTab,              jam::Identifier { "historyTab" } },
            { functionHistory,         jam::Identifier { "functionHistory" } },
            { searchHistory,           jam::Identifier { "searchHistory" } },
            { searchSubmit,            jam::Identifier { "searchSubmit" } },
            { copyHash,                jam::Identifier { "copyHash" } },
            { copyFullHash,            jam::Identifier { "copyFullHash" } },
            { rewind,                  jam::Identifier { "rewind" } },
            { dirtyPullMerge,          jam::Identifier { "dirtyPullMerge" } },
            { dirtyContinue,           jam::Identifier { "dirtyContinue" } },
            { dirtyAbort,              jam::Identifier { "dirtyAbort" } },
            { timeTravel,              jam::Identifier { "timeTravel" } },
            { timeTravelReturn,        jam::Identifier { "timeTravelReturn" } },
            { pin,                     jam::Identifier { "pin" } },
            { unpin,                   jam::Identifier { "unpin" } },
            { addRemote,               jam::Identifier { "addRemote" } },
            { pullRebase,              jam::Identifier { "pullRebase" } },
            { conflictSpace,           jam::Identifier { "conflictSpace" } },
            { conflictEnter,           jam::Identifier { "conflictEnter" } },
            { branchPicker,            jam::Identifier { "branchPicker" } },
            { branchPickerEnter,       jam::Identifier { "branchPickerEnter" } },
            { branchPickerAdd,         jam::Identifier { "branchPickerAdd" } },
            { branchPickerMerge,       jam::Identifier { "branchPickerMerge" } },
            { branchPickerDelete,      jam::Identifier { "branchPickerDelete" } },
            { branchPickerRebase,      jam::Identifier { "branchPickerRebase" } },
            { newBranchNameSubmit,     jam::Identifier { "newBranchNameSubmit" } },
            { rebaseInteractive,       jam::Identifier { "rebaseInteractive" } },
            { rebaseSquash,            jam::Identifier { "rebaseSquash" } },
            { rebaseFixup,             jam::Identifier { "rebaseFixup" } },
            { rebaseReword,            jam::Identifier { "rebaseReword" } },
            { rebaseDrop,              jam::Identifier { "rebaseDrop" } },
            { rebaseMoveDown,          jam::Identifier { "rebaseMoveDown" } },
            { rebaseMoveUp,            jam::Identifier { "rebaseMoveUp" } },
            { rebaseApply,             jam::Identifier { "rebaseApply" } },
            { rewordSubmit,            jam::Identifier { "rewordSubmit" } },
            { config,                  jam::Identifier { "config" } },
            { preferences,             jam::Identifier { "preferences" } },
            { switchRemote,            jam::Identifier { "switchRemote" } },
            { removeRemote,            jam::Identifier { "removeRemote" } },
            { init,                    jam::Identifier { "init" } },
            { clone,                   jam::Identifier { "clone" } },
            { initHere,                jam::Identifier { "initHere" } },
            { initSubdir,              jam::Identifier { "initSubdir" } },
            { cloneHere,               jam::Identifier { "cloneHere" } },
            { cloneSubdir,             jam::Identifier { "cloneSubdir" } },
            { initialBranchNameSubmit, jam::Identifier { "initialBranchNameSubmit" } },
            { repositoryNameSubmit,    jam::Identifier { "repositoryNameSubmit" } },
            { repositoryUrlSubmit,     jam::Identifier { "repositoryUrlSubmit" } },
            { remoteUrlSubmit,         jam::Identifier { "remoteUrlSubmit" } },
            { emailSubmit,             jam::Identifier { "emailSubmit" } },
            { setupWizardEnter,        jam::Identifier { "setupWizardEnter" } },
            { preferencesAutoUpdate,   jam::Identifier { "preferencesAutoUpdate" } },
            { preferencesInterval,     jam::Identifier { "preferencesInterval" } },
            { preferencesIncrement,    jam::Identifier { "preferencesIncrement" } },
            { preferencesDecrement,    jam::Identifier { "preferencesDecrement" } },
            { preferencesIncrementTen, jam::Identifier { "preferencesIncrementTen" } },
            { preferencesDecrementTen, jam::Identifier { "preferencesDecrementTen" } },
            { historyFocusLeft,        jam::Identifier { "historyFocusLeft" } },
            { historyFocusRight,       jam::Identifier { "historyFocusRight" } },
            { historyFocusNext,        jam::Identifier { "historyFocusNext" } },
            { historyShrinkLeft,       jam::Identifier { "historyShrinkLeft" } },
            { historyGrowLeft,         jam::Identifier { "historyGrowLeft" } },
            { historyResetSplit,       jam::Identifier { "historyResetSplit" } },
            { historyZoom,             jam::Identifier { "historyZoom" } },
            { historyToggleAllFiles,   jam::Identifier { "historyToggleAllFiles" } },
            { historyToggleFullFile,   jam::Identifier { "historyToggleFullFile" } },
            { historyToggleSplitDiff,  jam::Identifier { "historyToggleSplitDiff" } },
            { historyToggleWhitespace, jam::Identifier { "historyToggleWhitespace" } },
            { historyToggleCompare,    jam::Identifier { "historyToggleCompare" } },
            { historyFileHistory,      jam::Identifier { "historyFileHistory" } },
            { historyCommitDetails,    jam::Identifier { "historyCommitDetails" } },
            { historyHelp,             jam::Identifier { "historyHelp" } },
            { historyCopyCommit,       jam::Identifier { "historyCopyCommit" } },
            { historyNextHunk,         jam::Identifier { "historyNextHunk" } },
            { historyPrevHunk,         jam::Identifier { "historyPrevHunk" } },
            { historyNextMatch,        jam::Identifier { "historyNextMatch" } },
            { historyPrevMatch,        jam::Identifier { "historyPrevMatch" } },
            { historyTop,              jam::Identifier { "historyTop" } },
            { historyBottom,           jam::Identifier { "historyBottom" } },
            { historyHalfPageDown,     jam::Identifier { "historyHalfPageDown" } },
            { historyHalfPageUp,       jam::Identifier { "historyHalfPageUp" } },
            { historyWindow,           jam::Identifier { "historyWindow" } },
            { amend,                   jam::Identifier { "amend" } },
            { editCommitMessage,       jam::Identifier { "editCommitMessage" } },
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
        historyWindow           = 0x4a0006c,
        amend                   = 0x4a0006d,
        editCommitMessage       = 0x4a0006e,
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
            { forcePush,                  jam::String { "forcePush" } },
            { hardReset,                  jam::String { "hardReset" } },
            { pullMerge,                  jam::String { "pullMerge" } },
            { pullMergeDiverged,          jam::String { "pullMergeDiverged" } },
            { discardChangesRemoteChoice, jam::String { "discardChangesRemoteChoice" } },
            { discardChangesLocal,        jam::String { "discardChangesLocal" } },
            { rewind,                     jam::String { "rewind" } },
            { dirtyPull,                  jam::String { "dirtyPull" } },
            { timeTravel,                 jam::String { "timeTravel" } },
            { timeTravelReturn,           jam::String { "timeTravelReturn" } },
            { stashNotFound,              jam::String { "stashNotFound" } },
            { timeTravelReturnDirty,      jam::String { "timeTravelReturnDirty" } },
            { timeTravelReturnDirtyStash, jam::String { "timeTravelReturnDirtyStash" } },
            { branchSwitchDirty,          jam::String { "branchSwitchDirty" } },
            { branchDelete,               jam::String { "branchDelete" } },
            { mergeBranch,                jam::String { "mergeBranch" } },
            { mergeBranchDirty,           jam::String { "mergeBranchDirty" } },
            { pin,                        jam::String { "pin" } },
            { pinDirty,                   jam::String { "pinDirty" } },
            { unpin,                      jam::String { "unpin" } },
            { unpinDirty,                 jam::String { "unpinDirty" } },
            { pullRebase,                 jam::String { "pullRebase" } },
            { rebaseBranch,               jam::String { "rebaseBranch" } },
            { rebaseBranchDirty,          jam::String { "rebaseBranchDirty" } },
            { rebaseInteractive,          jam::String { "rebaseInteractive" } },
            { removeRemote,               jam::String { "removeRemote" } },
            { branchMismatch,             jam::String { "branchMismatch" } },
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
/** @brief Terminal chain subtrees of TIT. */
struct Chain : public jam::Bimap<int, jam::Identifier>
{
    Chain() : jam::Bimap<int, jam::Identifier> { {
            { console, jam::Identifier { "console" } },
            { patch,   jam::Identifier { "patch" } },
            { base,    jam::Identifier { "base" } },
            { ours,    jam::Identifier { "ours" } },
            { theirs,  jam::Identifier { "theirs" } },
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
