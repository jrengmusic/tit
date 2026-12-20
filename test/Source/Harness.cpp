#include "Harness.h"
#include "TextNormalizer.h"

static constexpr std::string_view consoleTagName { "console" };
static constexpr std::string_view baselineDirectoryName { "baseline" };
static constexpr std::string_view typeColumn { "type" };
static constexpr std::string_view stateColumn { "state" };
static constexpr std::string_view argsColumn { "args" };
static constexpr std::string_view keysColumn { "keys" };
static constexpr std::string_view checkColumn { "check" };
static constexpr std::string_view typeCli { "cli" };
static constexpr std::string_view typePtyCli { "pty-cli" };
static constexpr std::string_view typeFuzzy { "fuzzy" };
static constexpr std::string_view checkResize { "resize" };
static constexpr std::string_view exitEntryName { "exit.txt" };
static constexpr std::string_view stdoutEntryName { "stdout.txt" };
static constexpr std::string_view stderrEntryName { "stderr.txt" };
static constexpr std::string_view screenEntryName { "screen.txt" };
static constexpr std::string_view screenSmallEntryName { "screen-small.txt" };
static constexpr std::string_view enterToken { "<enter>" };
static constexpr std::string_view enterBytes { "\r" };
static constexpr std::string_view ctrlCBytes { "\x03" };

static constexpr int tickIntervalMs { 50 };
static constexpr int stableTicksRequired { 10 };
static constexpr int keyPauseTicks { 5 };
static constexpr int maxSettleTicks { 240 };
static constexpr int maxCliPtyTicks { 200 };
static constexpr int maxExitWaitTicks { 60 };
static constexpr int defaultCols { 120 };
static constexpr int defaultRows { 40 };
static constexpr int defaultPixelWidth { 960 };
static constexpr int defaultPixelHeight { 640 };
static constexpr int smallCols { 60 };
static constexpr int smallRows { 15 };
static constexpr int smallPixelWidth { 480 };
static constexpr int smallPixelHeight { 240 };

Harness::Harness (const jam::File& titBinaryFile,
                  const jam::File& testDirectoryFile,
                  bool shouldRecord,
                  bool shouldStripDebugBanners,
                  CompletionCallback callback)
    : titBinary (titBinaryFile)
    , testDirectory (testDirectoryFile)
    , fixtureStage (testDirectoryFile)
    , isRecordMode (shouldRecord)
    , isDebugBannerMode (shouldStripDebugBanners)
    , onComplete (std::move (callback))
    , consoleTag (jam::Identifier::toType (jam::Identifier { consoleTagName }))
    , ptyModel (consoleTag)
{
    ptyModel.addInt64 (consoleTag, Id::winsize, jam::TerminalWinsize { defaultCols, defaultRows, defaultPixelWidth, defaultPixelHeight }.pack());
    ptyModel.addInt (consoleTag, Id::shellExited, 0);
    ptyModel.addInt (consoleTag, Id::numShellExits, 0);
    runProcessor = std::make_unique<jam::RunProcessor> (ptyModel, jam::Identifier { consoleTagName });
    registerPhaseSteps();
    registerCaseStarters();
}

Harness::~Harness() = default;

void Harness::registerPhaseSteps()
{
    phaseSteps.add (static_cast<int> (Phase::startCase), [this] (const int&) { stepStartCase(); });
    phaseSteps.add (static_cast<int> (Phase::finishCase), [this] (const int&) { stepFinishCase(); });
    phaseSteps.add (static_cast<int> (Phase::waitExit), [this] (const int&) { stepWaitExit(); });
    phaseSteps.add (static_cast<int> (Phase::settleInitial), [this] (const int&) { stepSettleInitial(); });
    phaseSteps.add (static_cast<int> (Phase::settleSmallResize), [this] (const int&) { stepSettleSmallResize(); });
    phaseSteps.add (static_cast<int> (Phase::settleRestoredResize), [this] (const int&) { stepSettleRestoredResize(); });
    phaseSteps.add (static_cast<int> (Phase::sendKeys), [this] (const int&) { stepSendKeys(); });
    phaseSteps.add (static_cast<int> (Phase::waitAfterKey), [this] (const int&) { stepWaitAfterKey(); });
    phaseSteps.add (static_cast<int> (Phase::settleFinal), [this] (const int&) { stepSettleFinal(); });
}

void Harness::registerCaseStarters()
{
    caseStarters.add (jam::Identifier { typeCli }, [this] (const jam::Identifier&)
    {
        runCliCase();
        phase = Phase::finishCase;
    });

    caseStarters.add (jam::Identifier { typePtyCli }, [this] (const jam::Identifier&)
    {
        setWinsize (defaultCols, defaultRows, defaultPixelWidth, defaultPixelHeight);
        runProcessor->clearHistory();
        launchPty (FixtureStage::getEnvCommandArguments (fixtureStage.getCaseHomeDirectory(), titBinary, currentArgs), fixtureStage.getCaseDirectory());
        phase = Phase::settleInitial;
    });
}

void Harness::start()
{
    const auto caseText { testDirectory.getChildFile (caseFileName).loadFileAsString() };
    caseDocument = jam::MarkdownDocument::parse (caseText);
    EXPECT (caseDocument != nullptr);
    const auto caseTables (caseDocument->getTables());
    EXPECT (not caseTables.isEmpty());
    caseRows = caseDocument->getTableRows (*caseTables.at (0));
    caseIndex = 0;
    passedCount = 0;
    phase = Phase::startCase;
    startTimer (tickIntervalMs);
}

void Harness::timerCallback()
{
    if (phase != Phase::idle)
        phaseSteps.get (static_cast<int> (phase));
}

void Harness::stepStartCase()
{
    if (caseIndex < caseRows.size())
        beginCurrentCase();
    else
    {
        stopTimer();
        phase = Phase::idle;
        fixtureStage.cleanSession();
        onComplete (passedCount, caseRows.size());
    }
}

void Harness::stepFinishCase()
{
    finishCurrentCase();
}

void Harness::stepWaitExit()
{
    runProcessor->chainEvents.at (Id::terminalInput).get (Id::vBlank);
    ++elapsedTicks;
    const bool hasExited { ptyModel.getParameters().load<int> (consoleTag, Id::shellExited) == 1 };

    if (hasExited or elapsedTicks >= maxExitWaitTicks)
    {
        runProcessor->close();
        fixtureStage.collectPostExit (currentType, currentCheck, observedEntries);
        phase = Phase::finishCase;
    }
}

void Harness::stepPtyCli()
{
    runProcessor->chainEvents.at (Id::terminalInput).get (Id::vBlank);
    ++elapsedTicks;
    const bool hasExited { ptyModel.getParameters().load<int> (consoleTag, Id::shellExited) == 1 };

    if (hasExited or elapsedTicks >= maxCliPtyTicks)
    {
        const auto screen { readLiveScreen (0) };
        const int exitCode { runProcessor->close() };
        observedEntries.set (jam::String { screenEntryName }, BaselineStore::getBlock (getNormalizedText (screen)));
        observedEntries.set (jam::String { exitEntryName }, BaselineStore::getBlock (jam::String { exitCode } + static_cast<char> (Chars::newline)));
        phase = Phase::finishCase;
    }
}

void Harness::completeInitialSettle (const jam::String& screen)
{
    if (currentCheck.compare (checkResize) == 0)
    {
        setWinsize (smallCols, smallRows, smallPixelWidth, smallPixelHeight);
        lastScreen.clear();
        stableTickCount = 0;
        elapsedTicks = 0;
        phase = Phase::settleSmallResize;
    }
    else if (currentType.compare (typeFuzzy) == 0 and not keySteps.isEmpty())
    {
        keyStepIndex = 0;
        phase = Phase::sendKeys;
    }
    else
    {
        observedEntries.set (jam::String { screenEntryName }, BaselineStore::getBlock (getNormalizedText (screen)));
        sendPtyBytes (ctrlCBytes);
        elapsedTicks = 0;
        phase = Phase::waitExit;
    }
}

void Harness::stepSettleInitial()
{
    if (currentType.compare (typePtyCli) == 0)
        stepPtyCli();
    else
    {
        runProcessor->chainEvents.at (Id::terminalInput).get (Id::vBlank);
        ++elapsedTicks;
        const auto screen { readLiveScreen (runProcessor->getEndLine()) };
        setScreenSample (screen);

        if (isScreenSettled() or elapsedTicks >= maxSettleTicks)
            completeInitialSettle (screen);
    }
}

void Harness::stepSettleSmallResize()
{
    runProcessor->chainEvents.at (Id::terminalInput).get (Id::vBlank);
    ++elapsedTicks;
    const auto screen { readLiveScreen (runProcessor->getEndLine()) };
    setScreenSample (screen);

    if (isScreenSettled() or elapsedTicks >= maxSettleTicks)
    {
        observedEntries.set (jam::String { screenSmallEntryName }, BaselineStore::getBlock (getNormalizedText (screen)));
        setWinsize (defaultCols, defaultRows, defaultPixelWidth, defaultPixelHeight);
        lastScreen.clear();
        stableTickCount = 0;
        elapsedTicks = 0;
        phase = Phase::settleRestoredResize;
    }
}

void Harness::stepSettleRestoredResize()
{
    runProcessor->chainEvents.at (Id::terminalInput).get (Id::vBlank);
    ++elapsedTicks;
    const auto screen { readLiveScreen (runProcessor->getEndLine()) };
    setScreenSample (screen);

    if (isScreenSettled() or elapsedTicks >= maxSettleTicks)
    {
        observedEntries.set (jam::String { screenEntryName }, BaselineStore::getBlock (getNormalizedText (screen)));
        sendPtyBytes (ctrlCBytes);
        elapsedTicks = 0;
        phase = Phase::waitExit;
    }
}

void Harness::stepSendKeys()
{
    runProcessor->chainEvents.at (Id::terminalInput).get (Id::vBlank);
    ++elapsedTicks;

    if (keyStepIndex < keySteps.size())
    {
        const auto step { keySteps.at (keyStepIndex) };
        ++keyStepIndex;
        sendPtyBytes (step.compare (enterToken) == 0 ? enterBytes : std::string_view { step });
        waitTicks = 0;
        phase = Phase::waitAfterKey;
    }
    else
    {
        lastScreen.clear();
        stableTickCount = 0;
        elapsedTicks = 0;
        phase = Phase::settleFinal;
    }
}

void Harness::stepWaitAfterKey()
{
    runProcessor->chainEvents.at (Id::terminalInput).get (Id::vBlank);
    ++elapsedTicks;
    ++waitTicks;

    if (waitTicks >= keyPauseTicks)
        phase = Phase::sendKeys;
}

void Harness::stepSettleFinal()
{
    runProcessor->chainEvents.at (Id::terminalInput).get (Id::vBlank);
    ++elapsedTicks;
    const auto screen { readLiveScreen (runProcessor->getEndLine()) };
    setScreenSample (screen);

    if (isScreenSettled() or elapsedTicks >= maxSettleTicks)
    {
        observedEntries.set (jam::String { screenEntryName }, BaselineStore::getBlock (getNormalizedText (screen)));
        sendPtyBytes (ctrlCBytes);
        elapsedTicks = 0;
        phase = Phase::waitExit;
    }
}

void Harness::readCaseRow()
{
    const auto& row { *caseRows.at (caseIndex) };
    currentName = caseDocument->getTableValue (row, Id::name);
    currentType = caseDocument->getTableValue (row, jam::Identifier { typeColumn });
    currentState = caseDocument->getTableValue (row, jam::Identifier { stateColumn });
    currentArgs = caseDocument->getTableValue (row, jam::Identifier { argsColumn });
    currentKeys = caseDocument->getTableValue (row, jam::Identifier { keysColumn });
    currentCheck = caseDocument->getTableValue (row, jam::Identifier { checkColumn });
}

void Harness::resetCaseState()
{
    observedEntries.clear();
    keySteps.clear();
    keyStepIndex = 0;
    lastScreen.clear();
    stableTickCount = 0;
    elapsedTicks = 0;
    waitTicks = 0;
}

void Harness::startInteractiveCase()
{
    fixtureStage.stageRepository (currentState, currentCheck);

    if (currentKeys.isNotEmpty())
    {
        static constexpr std::string_view commaDelimiter { "," };
        keySteps = jam::Strings::fromTokens (currentKeys, commaDelimiter, std::string_view {});
    }

    setWinsize (defaultCols, defaultRows, defaultPixelWidth, defaultPixelHeight);
    runProcessor->clearHistory();
    launchPty (FixtureStage::getEnvCommandArguments (fixtureStage.getCaseHomeDirectory(), titBinary, currentArgs), fixtureStage.getCaseRepoDirectory());
    phase = Phase::settleInitial;
}

void Harness::beginCurrentCase()
{
    readCaseRow();
    resetCaseState();
    fixtureStage.prepareCase (currentName);
    const jam::Identifier typeId { currentType };

    if (caseStarters.contains (typeId))
        caseStarters.get (typeId);
    else
        startInteractiveCase();
}

void Harness::finishCurrentCase()
{
    recordOrCompare();
    fixtureStage.cleanCase();
    ++caseIndex;
    phase = Phase::startCase;
}

void Harness::runCliCase()
{
    jam::Strings arguments;
    arguments.add (titBinary.getFullPathName());

    if (currentArgs.isNotEmpty())
    {
        for (const auto& token : jam::Strings::fromTokens (currentArgs, false))
            arguments.add (token);
    }

    jam::ChildProcess process;
    [[maybe_unused]] const auto isStarted { process.start (arguments, fixtureStage.getCaseDirectory(), fixtureStage.getIsolatedEnvironment()) };
    EXPECT (isStarted);
    const auto [outputBytes, errorBytes] { process.readAllProcessOutputs (jam::Span<const uint8_t> {}) };
    process.waitForProcessToFinish (jam::ChildProcess::waitForever);
    const int exitCode { static_cast<int> (process.getExitCode()) };
    const auto outputText { isDebugBannerMode ? TextNormalizer::getWithoutBanners (outputBytes.getView()) : jam::String { outputBytes.getView() } };
    const auto errorText { isDebugBannerMode ? TextNormalizer::getWithoutBanners (errorBytes.getView()) : jam::String { errorBytes.getView() } };

    observedEntries.set (jam::String { exitEntryName }, BaselineStore::getBlock (jam::String { exitCode } + static_cast<char> (Chars::newline)));
    observedEntries.set (jam::String { stdoutEntryName }, BaselineStore::getBlock (getNormalizedText (outputText)));
    observedEntries.set (jam::String { stderrEntryName }, BaselineStore::getBlock (getNormalizedText (errorText)));
}

void Harness::launchPty (const jam::String& arguments, const jam::File& workingDirectory)
{
    ptyModel.storeValue (consoleTag, Id::shellExited, 0);
    runProcessor->run (FixtureStage::getEnvExecutable(), arguments, workingDirectory.getFullPathName());
}

void Harness::sendPtyBytes (std::string_view bytes)
{
    runProcessor->chainEvents.at (Id::terminalInput).get (Id::write, bytes.data(), static_cast<int> (bytes.size()));
}

void Harness::setWinsize (int cols, int rows, int pixelWidth, int pixelHeight)
{
    ptyModel.setValue (consoleTag, Id::winsize, jam::TerminalWinsize { cols, rows, pixelWidth, pixelHeight }.pack());
}

jam::String Harness::readLiveScreen (int64_t firstLineIndex)
{
    jam::String screen;
    runProcessor->applyLines (firstLineIndex, [&screen] (std::string_view line)
    {
        screen += line;
        screen.pushBack (static_cast<char> (Chars::newline));
    });
    return isDebugBannerMode ? TextNormalizer::getWithoutBanners (screen) : screen;
}

void Harness::setScreenSample (const jam::String& screen)
{
    if (screen.isNotEmpty())
    {
        if (screen.compare (lastScreen) == 0)
            ++stableTickCount;
        else
        {
            lastScreen = screen;
            stableTickCount = 1;
        }
    }
    else
    {
        stableTickCount = 0;
        lastScreen.clear();
    }
}

bool Harness::isScreenSettled() const noexcept
{
    return stableTickCount >= stableTicksRequired;
}

jam::String Harness::getNormalizedText (std::string_view text) const
{
    return TextNormalizer::getNormalized (text,
                                          fixtureStage.getCaseHomeDirectory(),
                                          fixtureStage.getCaseDirectory(),
                                          fixtureStage.getLongHashes(),
                                          fixtureStage.getShortHashes());
}

void Harness::recordOrCompare()
{
    const auto caseBaseline { testDirectory.getChildFile (baselineDirectoryName).getChildFile (currentName) };

    if (isRecordMode)
    {
        BaselineStore::setBaseline (caseBaseline, observedEntries);
        ++passedCount;
    }
    else
    {
        const auto mismatches (BaselineStore::getMismatches (observedEntries, BaselineStore::getBaseline (caseBaseline, ""), currentName));

        if (mismatches.isEmpty())
            ++passedCount;
        else
        {
            for (const auto& line : mismatches)
                printf ("%s\n", line.c_str());
        }
    }
}
