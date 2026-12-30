/**
 * @file Harness.h
 * @brief Timer-driven PTY and CLI integration test runner executing `cases.md` scenarios against `tit`.
 */
#pragma once
#include "BaselineStore.h"
#include "FixtureStage.h"

/**
 * @class Harness
 * @brief Drives CLI and interactive PTY test cases from `cases.md` through screen-settle, keystroke, resize, and golden comparison phases.
 *
 * Interactive TUI testing requires deterministic PTY dimensions, frame-settled screen capture, scripted keystrokes,
 * and resize round-trips without blocking the message loop needed by `jam::RunProcessor`'s `SerialContext`. `Harness`
 * steps a `50 ms` `jam::Timer` state machine (`Phase`) across every row of `cases.md`, normalizes captured screens and
 * repo states via `TextNormalizer`, and either records golden baselines or reports mismatches through `BaselineStore`.
 *
 * @code{.cpp}
 * Harness harness { titBinary, testDir, false, true,
 *                   [] (int passed, int total) { reportSummary (passed, total); } };
 * harness.start();
 * @endcode
 *
 * @see FixtureStage, BaselineStore, TextNormalizer
 */
class Harness : private jam::Timer
{
public:
    /** @brief Suite completion callback receiving `(passedCaseCount, totalCaseCount)`. */
    using CompletionCallback = jam::FixedSizeFunction<jam::Function::pointerCapacity * 4, void (int, int)>;

    /**
     * @brief Configures the test harness, initializes the `120x40` `RunProcessor` PTY model, and registers phase handlers.
     * @param titBinaryFile           Compiled `tit` executable under test.
     * @param testDirectoryFile       Directory containing `cases.md` and `baseline/`.
     * @param shouldRecord            `true` to overwrite `baseline/` snapshots; `false` to verify against them.
     * @param shouldStripDebugBanners `true` to strip debug build banners before comparison.
     * @param callback                Invoked once after the final row in `cases.md` finishes.
     */
    Harness (const jam::File& titBinaryFile,
             const jam::File& testDirectoryFile,
             bool shouldRecord,
             bool shouldStripDebugBanners,
             CompletionCallback callback);

    /** @brief Stops the phase timer and releases the PTY runner and temporary fixtures. */
    ~Harness() override;

    /** @brief Parses `cases.md` and arms the periodic timer starting at `Phase::startCase`. */
    void start();

    /** @brief Markdown manifest filename (`"cases.md"`) listing all test cases in `testDirectory`. */
    static constexpr std::string_view caseFileName { "cases.md" };

private:
    /** @brief State-machine phases stepped on each `50 ms` `timerCallback()` tick. */
    enum class Phase
    {
        idle,                 /**< Suite not started or already completed. */
        startCase,            /**< Stages the next case row or finishes the suite when `caseIndex == caseRows.size()`. */
        settleInitial,        /**< Waits for initial PTY output to stabilize across consecutive ticks. */
        sendKeys,             /**< Injects the next scripted keystroke token from `keySteps`. */
        waitAfterKey,         /**< Holds for `keyPauseTicks` after a keystroke before advancing or settling. */
        settleSmallResize,    /**< Waits for layout stabilization after shrinking the PTY to `60x15`. */
        settleRestoredResize, /**< Waits for layout stabilization after restoring the PTY to `120x40`. */
        settleFinal,          /**< Captures the final settled TUI screen before quitting/closing. */
        waitExit,             /**< Waits for `Id::shellExited` on the PTY child before collecting post-exit repo checks. */
        finishCase            /**< Normalizes outputs, records or compares baselines, cleans scratch files, and advances `caseIndex`. */
    };

    /** @brief Populates `phaseSteps` mapping each `Phase` ordinal to its tick handler. */
    void registerPhaseSteps();
    /** @brief Populates `caseStarters` for non-interactive `cli` and one-shot `pty-cli` case types. */
    void registerCaseStarters();
    /** @brief Dispatches one tick of the active `phase` via `phaseSteps`. */
    void timerCallback() override;
    /** @brief Begins the case at `caseIndex` or stops the timer and invokes `onComplete` when all cases are done. */
    void stepStartCase();
    /** @brief Finalizes the current case via `finishCurrentCase()`. */
    void stepFinishCase();
    /** @brief Polls `Id::shellExited` up to `maxExitWaitTicks`, closes the PTY, and captures post-exit git checks. */
    void stepWaitExit();
    /** @brief Samples the initial PTY screen until settled (or dispatches `stepPtyCli()` for `pty-cli` cases). */
    void stepSettleInitial();
    /** @brief Transitions from initial settle into resize testing, scripted `sendKeys`, or final capture. @param screen Settled initial screen text. */
    void completeInitialSettle (const jam::String& screen);
    /** @brief Samples the `60x15` resized PTY screen until settled, records `screen-small.txt`, and restores `120x40`. */
    void stepSettleSmallResize();
    /** @brief Samples the restored `120x40` PTY screen until settled, then transitions to `sendKeys` or `settleFinal`. */
    void stepSettleRestoredResize();
    /** @brief Encodes and sends `keySteps[keyStepIndex]` into the PTY, then enters `waitAfterKey`. */
    void stepSendKeys();
    /** @brief Counts `keyPauseTicks` between scripted keystrokes before sending the next key or entering `settleFinal`. */
    void stepWaitAfterKey();
    /** @brief Waits for the final TUI frame to settle, records `screen.txt`, sends Ctrl-C/quit, and enters `waitExit`. */
    void stepSettleFinal();
    /** @brief Polls one-shot `pty-cli` execution until exit, capturing `screen.txt` and `exit.txt`. */
    void stepPtyCli();
    /** @brief Reads the current `cases.md` row, stages `FixtureStage`, and launches the selected case runner. */
    void beginCurrentCase();
    /** @brief Extracts `name`, `type`, `state`, `args`, `keys`, and `check` cells from `caseRows[caseIndex]`. */
    void readCaseRow();
    /** @brief Clears per-case keystroke, tick, screen-stability, and observed-entry state. */
    void resetCaseState();
    /** @brief Resets PTY geometry to `120x40`, clears history, and launches `tit` interactively in `caseRepoDirectory`. */
    void startInteractiveCase();
    /** @brief Runs `recordOrCompare()`, cleans the case scratch directory, increments `caseIndex`, and returns to `startCase`. */
    void finishCurrentCase();
    /** @brief Executes a headless `cli` test case synchronously via `ChildProcess` and records stdout, stderr, and exit code. */
    void runCliCase();
    /** @brief Starts `env` with `arguments` inside `workingDirectory` on `runProcessor`. @param arguments Formatted `env` CLI args. @param workingDirectory PTY initial cwd. */
    void launchPty (const jam::String& arguments, const jam::File& workingDirectory);
    /** @brief Pushes raw UTF-8/VT input `bytes` into `runProcessor`'s `Id::terminalInput` `write` chain event. @param bytes Raw key bytes. */
    void sendPtyBytes (std::string_view bytes);
    /** @brief Stores packed `(cols, rows, pixelWidth, pixelHeight)` onto `ptyModel` `Id::winsize` and restarts `runProcessor`. @param cols Columns. @param rows Rows. @param pixelWidth Width in px. @param pixelHeight Height in px. */
    void setWinsize (int cols, int rows, int pixelWidth, int pixelHeight);
    /** @brief Reads plain UTF-8 lines from `runProcessor` starting at `firstLineIndex`. @param firstLineIndex First scrollback line index. @return Joined newline-terminated screen snapshot. */
    jam::String readLiveScreen (int64_t firstLineIndex);
    /** @brief Compares `screen` against `lastScreen` and updates `stableTickCount` and `elapsedTicks`. @param screen Latest sampled screen text. */
    void setScreenSample (const jam::String& screen);
    /** @brief Returns `true` once `lastScreen` is non-empty and unchanged for `stableTicksRequired` ticks (or `maxSettleTicks` elapses). @return `true` when settled. */
    bool isScreenSettled() const noexcept;
    /** @brief Writes `observedEntries` to `baseline/<case>` in record mode or verifies zero mismatches in test mode. */
    void recordOrCompare();
    /** @brief Scrubs temporary paths, commit hashes, timestamps, version commits, and optional debug banners from `text`. @param text Raw captured output. @return Deterministic normalized text. */
    jam::String getNormalizedText (std::string_view text) const;

    /** @brief Path to the `tit` executable under test. */
    jam::File titBinary;
    /** @brief Root `test/` directory containing `cases.md` and `baseline/`. */
    jam::File testDirectory;
    /** @brief Scratch `HOME` and Git repository fixture manager. */
    FixtureStage fixtureStage;
    /** @brief `true` when updating golden files under `baseline/`; `false` when asserting parity. */
    bool isRecordMode { false };
    /** @brief `true` when debug banner glyph lines should be stripped before baseline comparison. */
    bool isDebugBannerMode { false };
    /** @brief Callback invoked once with `(passedCount, totalCount)` when the suite completes. */
    CompletionCallback onComplete;

    /** @brief Model subtree type tag (`Id::console`) bound to `ptyModel` and `runProcessor`. */
    jam::Identifier consoleTag;
    /** @brief Dedicated `Model` hosting `Id::winsize` and `Id::shellExited` parameters for `runProcessor`. */
    jam::Model ptyModel;
    /** @brief VirtualDevice-clocked PTY runner hosting interactive `tit` sessions. */
    std::unique_ptr<jam::RunProcessor> runProcessor;
    /** @brief Parsed `cases.md` document kept alive while `caseRows` pointers are traversed. */
    std::unique_ptr<jam::MarkdownDocument> caseDocument;
    /** @brief Ordered Markdown table row elements parsed from `cases.md`. */
    jam::Array<const jam::Document::Element*> caseRows;
    /** @brief Tick dispatch map keyed by `Phase` integer value. */
    jam::Function::Map<int, jam::Function::pointerCapacity, void()> phaseSteps;
    /** @brief Case-launch dispatch map keyed by `type` identifier (`cli`, `pty-cli`). */
    jam::Function::Map<jam::Identifier, jam::Function::pointerCapacity, void()> caseStarters;

    /** @brief Zero-based index of the active row in `caseRows`. */
    int caseIndex { 0 };
    /** @brief Running count of cases that matched their golden baseline (or were recorded). */
    int passedCount { 0 };
    /** @brief Current timer state-machine phase. */
    Phase phase { Phase::idle };

    /** @brief Active test case name read from `cases.md`. */
    jam::String currentName;
    /** @brief Active runner type (`state`, `cli`, `pty-cli`, `fuzzy`). */
    jam::String currentType;
    /** @brief Active `switch-state.sh` repository fixture state name. */
    jam::String currentState;
    /** @brief Optional CLI arguments for the active case. */
    jam::String currentArguments {};
    /** @brief Raw whitespace-delimited scripted key tokens for the active case. */
    jam::String currentKeys;
    /** @brief Optional pre/post verification check name (`resize`, `no-index-lock`, etc.). */
    jam::String currentCheck;

    /** @brief Tokenized keystroke steps parsed from `currentKeys`. */
    jam::Strings keySteps;
    /** @brief Index of the next keystroke token in `keySteps` to send. */
    int keyStepIndex { 0 };

    /** @brief Captured normalized output artifacts for the active case. */
    BaselineStore::Entries observedEntries;

    /** @brief Previous tick's live PTY screen text used for settle detection. */
    jam::String lastScreen;
    /** @brief Consecutive timer ticks during which `readLiveScreen()` matched `lastScreen`. */
    int stableTickCount { 0 };
    /** @brief Total timer ticks elapsed within the current settle or exit-wait phase. */
    int elapsedTicks { 0 };
    /** @brief Ticks elapsed during `Phase::waitAfterKey`. */
    int waitTicks { 0 };

    JAM_DECLARE_NON_COPYABLE (Harness)
};
