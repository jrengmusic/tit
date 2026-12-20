#pragma once
#include "BaselineStore.h"
#include "FixtureStage.h"

class Harness : private jam::Timer
{
public:
    using CompletionCallback = jam::FixedSizeFunction<jam::Function::pointerCapacity * 4, void (int, int)>;

    Harness (const jam::File& titBinaryFile,
             const jam::File& testDirectoryFile,
             bool shouldRecord,
             bool shouldStripDebugBanners,
             CompletionCallback callback);

    ~Harness() override;

    void start();

    static constexpr std::string_view caseFileName { "cases.md" };

private:
    enum class Phase
    {
        idle,
        startCase,
        settleInitial,
        sendKeys,
        waitAfterKey,
        settleSmallResize,
        settleRestoredResize,
        settleFinal,
        waitExit,
        finishCase
    };

    void registerPhaseSteps();
    void registerCaseStarters();
    void timerCallback() override;
    void stepStartCase();
    void stepFinishCase();
    void stepWaitExit();
    void stepSettleInitial();
    void completeInitialSettle (const jam::String& screen);
    void stepSettleSmallResize();
    void stepSettleRestoredResize();
    void stepSendKeys();
    void stepWaitAfterKey();
    void stepSettleFinal();
    void stepPtyCli();
    void beginCurrentCase();
    void readCaseRow();
    void resetCaseState();
    void startInteractiveCase();
    void finishCurrentCase();
    void runCliCase();
    void launchPty (const jam::String& arguments, const jam::File& workingDirectory);
    void sendPtyBytes (std::string_view bytes);
    void setWinsize (int cols, int rows, int pixelWidth, int pixelHeight);
    jam::String readLiveScreen (int64_t firstLineIndex);
    void setScreenSample (const jam::String& screen);
    bool isScreenSettled() const noexcept;
    void recordOrCompare();
    jam::String getNormalizedText (std::string_view text) const;

    jam::File titBinary;
    jam::File testDirectory;
    FixtureStage fixtureStage;
    bool isRecordMode { false };
    bool isDebugBannerMode { false };
    CompletionCallback onComplete;

    jam::Identifier consoleTag;
    jam::Model ptyModel;
    std::unique_ptr<jam::RunProcessor> runProcessor;
    std::unique_ptr<jam::MarkdownDocument> caseDocument;
    jam::Array<const jam::Document::Element*> caseRows;
    jam::Function::Map<int, jam::Function::pointerCapacity, void()> phaseSteps;
    jam::Function::Map<jam::Identifier, jam::Function::pointerCapacity, void()> caseStarters;

    int caseIndex { 0 };
    int passedCount { 0 };
    Phase phase { Phase::idle };

    jam::String currentName;
    jam::String currentType;
    jam::String currentState;
    jam::String currentArgs;
    jam::String currentKeys;
    jam::String currentCheck;

    jam::Strings keySteps;
    int keyStepIndex { 0 };

    BaselineStore::Entries observedEntries;

    jam::String lastScreen;
    int stableTickCount { 0 };
    int elapsedTicks { 0 };
    int waitTicks { 0 };

    JAM_DECLARE_NON_COPYABLE (Harness)
};
