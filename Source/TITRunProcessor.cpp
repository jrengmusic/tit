#include "TITRunProcessor.h"

static constexpr int virtualBlockSize { 65536 };

TITRunProcessor::TITRunProcessor (TITModel& modelToUse, const juce::Identifier& typeToUse)
    : model (modelToUse)
    , tag (jam::Format::toType (typeToUse))
{
    state.stopTimer();

    for (const auto& id : { Id::firstLine, Id::endLine, Id::closedLine, Id::firstImage, Id::endImage })
        state.createAndAddParameter<jam::Parameter<int64_t>> (state.state, id, int64_t { 0 });

    for (const auto& id : { Id::lineIndex, Id::imageIndex })
        state.createAndAddParameter<jam::Parameter<int64_t>> (state.state, id, int64_t { jam::TerminalSwapFile::noExtent });

    state.createAndAddParameter<jam::Parameter<int64_t>> (state.state, Id::heldLine, int64_t { jam::TerminalSwap::noHeldLine });
    state.createAndAddParameter<jam::Parameter<int64_t>> (state.state, Id::heldImage, int64_t { jam::TerminalSwap::noHeldImage });

    winsizeAttachment = std::make_unique<jam::Model::ParameterAttachment> (*model.getParameter<jam::Parameter<int64_t>> (tag, Id::winsize),
                                                                          [this] (const juce::var&) { restart(); });
    registerEvents();
    registerUserInterfaceGetters();
    registerChainEvents();
    tty->onBytesReady = [this] (int numSamples) { device.clock (numSamples); };
    ttyResize.onWork = [this] { tty->setWinsize (getWinsize()); };
    ttyResize.open (device.getContext());
}

TITRunProcessor::~TITRunProcessor()
{
    releaseResources();
}

std::unique_ptr<jam::TerminalTTY> TITRunProcessor::createTTY()
{
#if JUCE_WINDOWS
    auto windowsTTY { std::make_unique<jam::TerminalWindowsTTY>() };
    windowsTTY->setInputMode = [] (int) {};
    windowsTTY->setOutputMode = [] (int) {};
    return windowsTTY;
#else
    return std::make_unique<jam::TerminalUnixTTY> (false);
#endif
}

void TITRunProcessor::prepare()
{
    static constexpr double virtualSampleRate { 48000.0 };

    device.stop();
    device.open ({}, {}, virtualSampleRate, tty->getDefaultBufferSize());
    start();
}

void TITRunProcessor::start()
{
    device.start (this);
    device.requestProcess();
}

void TITRunProcessor::releaseResources()
{
    device.stop();
    device.close();
}

void TITRunProcessor::restart()
{
    if (const auto winsize { getWinsize() }; winsize.isValid())
        restart ([this, winsize] { prepare (winsize); });
}
void TITRunProcessor::resetBuffer (jam::TerminalWinsize winsize)
{
    handleUpdateNow();
    terminalProcessor.reset (terminalBuffer, images, winsize, events);
    swap.setCapacity (defaultHistoryCapacity, events);
    handleUpdateNow();
}

void TITRunProcessor::clearHistory()
{
    if (const auto winsize { getWinsize() }; winsize.isValid())
        restart ([this, winsize] { resetBuffer (winsize); });
}

void TITRunProcessor::audioDeviceIOCallbackWithContext (const float* const*, int, float* const*, int, int, const juce::AudioIODeviceCallbackContext&)
{
    process();
}

void TITRunProcessor::audioDeviceAboutToStart (juce::AudioIODevice*)
{
    input.prepare (virtualBlockSize);
    images.prepare (virtualBlockSize);
    terminalProcessor.prepare (virtualBlockSize);

    if (const auto winsize { getWinsize() }; winsize.isValid())
        prepare (winsize);
}

void TITRunProcessor::audioDeviceStopped()
{
}

jam::TerminalWinsize TITRunProcessor::getWinsize() const
{
    if (const auto winsize { jam::TerminalWinsize::unpack (model.getParameter<jam::Parameter<int64_t>> (tag, Id::winsize)->getValue()) }; winsize.isValid())
        return winsize;

    if (const auto* terminalWinsize { model.getParameter<jam::Parameter<int64_t>> (terminalTag, Id::winsize) }; terminalWinsize != nullptr)
        return jam::TerminalWinsize::unpack (terminalWinsize->getValue());

    return {};
}

void TITRunProcessor::prepare (jam::TerminalWinsize winsize)
{
    handleUpdateNow();
    terminalProcessor.setWinsize (winsize, terminalBuffer);
    handleUpdateNow();

    const auto blocksPerVblank { juce::jmax (1, static_cast<int> (std::ceil (device.getCurrentSampleRate() / virtualBlockSize / jam::CpuGraphicsEngine::getRefreshRateHz()))) };

    terminalBuffer.prepare (winsize.cols, winsize.rows, blocksPerVblank * virtualBlockSize + winsize.rows);
    swap.prepare (terminalBuffer.getNumBytes(), terminalBuffer.getNumRowBytes());
    terminalProcessor.reset (terminalBuffer, images, winsize, events);
    swap.setCapacity (defaultHistoryCapacity, events);
    handleUpdateNow();
}

void TITRunProcessor::process() noexcept
{
    tty->write (input);

    bool didProcess { false };

    while (terminalProcessor.process (*tty, terminalBuffer, swap, images, liveSlots, *jam::Colours::getInstance(), 0, events))
        didProcess = true;

    if (didProcess)
        triggerAsyncUpdate();
}

bool TITRunProcessor::writePendingData()
{
    const auto hasImages { images.getNumReady() > 0 };

    return swap.writeFromTerminalBuffer (terminalBuffer,
                                         images,
                                         events,
                                         *state.getRawParameterValue<int64_t> (terminalTag, Id::heldLine),
                                         *state.getRawParameterValue<int64_t> (terminalTag, Id::heldImage))
               > 0
           or hasImages;
}

void TITRunProcessor::handleAsyncUpdate()
{
    if (writePendingData())
        device.requestProcess();
}

void TITRunProcessor::registerEvents()
{
    events.add<int> (Id::shellExited, [this] (const juce::Identifier& key, int value)
    {
        const auto hasExited { value == 1 and model.getParameter<jam::Parameter<int>> (tag, key)->getValue() == 0 };

        model.storeValue (tag, key, value);

        if (hasExited)
            model.storeValue (tag, Id::numShellExits, model.getParameter<jam::Parameter<int>> (tag, Id::numShellExits)->getValue() + 1);
    });

    for (const auto& id : { Id::applicationCursor, Id::bracketedPaste, Id::mouseSgr, Id::cursorVisible, Id::alternateScreen, Id::isRecording, Id::syncOutput, Id::autoWrap, Id::originMode, Id::insertMode, Id::isWrapPending, Id::mouseTracking, Id::cursorShape, Id::keyboardFlags, Id::cursor, Id::numPrompts, Id::activeLink, Id::keyboardFlagsInactive, Id::numKeyboardModesNormal, Id::numKeyboardModesAlternate, Id::savedCursorNormal, Id::savedCursorAlternate })
        events.add<int> (id, [] (const juce::Identifier&, int) {});

    for (const auto& id : { Id::command, Id::preview, Id::title, Id::foregroundProcess, Id::cwd })
        events.add<const char*, int> (id, [] (const juce::Identifier&, const char*, int) {});

    for (const auto& id : { Id::firstLine, Id::endLine, Id::closedLine, Id::lineIndex, Id::firstImage, Id::endImage, Id::imageIndex })
    {
        auto& parameter { *state.getParameter<jam::Parameter<int64_t>> (terminalTag, id) };
        events.add<int64_t> (id, [&parameter] (const juce::Identifier&, int64_t value) { parameter.store (value); });
    }

    for (const auto& id : { Id::gridStart, Id::removedGridStart, Id::clipboard, Id::previewBox, Id::outputBlock, Id::scrollingRegion, Id::pen, Id::savedPenNormal, Id::savedPenAlternate, Id::keyboardModesNormal, Id::keyboardModesAlternate, Id::syncStart })
        events.add<int64_t> (id, [] (const juce::Identifier&, int64_t) {});
}

void TITRunProcessor::registerUserInterfaceGetters()
{
    userInterfaceGetters[Id::textEditor].add<jam::TerminalSwap*&, juce::AbstractFifo*&, const jam::Model*&> (
        jam::Format::toType (Id::winsize),
        [this] (const juce::Identifier&, jam::TerminalSwap*& output, juce::AbstractFifo*& liveSlotsOutput, const jam::Model*& stateOutput)
        {
            state.flush();
            triggerAsyncUpdate();
            output = &swap;
            liveSlotsOutput = &liveSlots;
            stateOutput = &state;
            setPendingInput();
        });
}

void TITRunProcessor::registerChainEvents()
{
    chainEvents[Id::terminalInput].add<const char*, int> (Id::write, [this] (const juce::Identifier&, const char* bytes, int size)
    {
        addInput (bytes, size);
    });
}

void TITRunProcessor::addInput (const char* bytes, int size)
{
    const auto numBytes { pendingInput.empty() ? juce::jmin (input.getFreeSpace(), size) : 0 };

    if (numBytes > 0)
    {
        input.write (bytes, static_cast<size_t> (numBytes));
        input.flush();
    }

    pendingInput.append (bytes + numBytes, static_cast<size_t> (size - numBytes));
    setPendingInput();
}

void TITRunProcessor::setPendingInput()
{
    const auto numBytes { juce::jmin (input.getFreeSpace(), static_cast<int> (pendingInput.size() - pendingInputOffset)) };

    if (numBytes > 0)
    {
        input.write (pendingInput.data() + pendingInputOffset, static_cast<size_t> (numBytes));
        input.flush();
        pendingInputOffset += static_cast<size_t> (numBytes);

        if (pendingInputOffset == pendingInput.size())
        {
            pendingInput.clear();
            pendingInputOffset = 0;
        }
    }

    device.requestProcess();
}

void TITRunProcessor::addOutput (std::string_view text)
{
    if (not device.isOpen())
        prepare();

    restart ([this, text]
    {
        if (const auto winsize { getWinsize() }; winsize.isValid() and terminalBuffer.getNumBytes() == 0)
            prepare (winsize);

        terminalProcessor.write (text, terminalBuffer, swap, images, liveSlots, *jam::Colours::getInstance(), events);
    });

    triggerAsyncUpdate();
}

void TITRunProcessor::run (const juce::String& commandLine)
{
    if (not device.isOpen())
        prepare();

    restart ([this, &commandLine]
    {
        const auto winsize { getWinsize() };

        if (winsize.isValid() and terminalBuffer.getNumBytes() == 0)
            prepare (winsize);

        const auto tokens (juce::StringArray::fromTokens (commandLine, true));
        const auto vblankMilliseconds { juce::RelativeTime::seconds (1.0 / jam::CpuGraphicsEngine::getRefreshRateHz()).inMilliseconds() };

        tty->close();
        tty->open (device.getContext(), vblankMilliseconds, winsize.toCellRect(),
                   tokens[0].unquoted(), tokens.joinIntoString (juce::String::charToString (Chars::space), 1), model.state[Id::directory].toString());
        model.storeValue (tag, Id::shellExited, 0);
    });
}

int TITRunProcessor::close()
{
    int exitCode { EXIT_FAILURE };

    restart ([this, &exitCode] { exitCode = tty->close(); });

    return exitCode;
}
