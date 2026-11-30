/**
 * @file TITRunProcessor.h
 * @brief Lock-free PTY execution chain streaming git command output into a `jam::TerminalSwap`.
 */

#pragma once
#include <JuceHeader.h>
#include "generated/Generated.h"
#include "TITModel.h"

/**
 * @class TITRunProcessor
 * @brief Runs one git command line in a `jam::TerminalTTY` and decodes its output into a swap buffer.
 */
class TITRunProcessor : private jam::AsyncUpdater,
                        private juce::AudioIODeviceCallback
{
public:
    /**
     * @brief Constructs a run chain bound to @p modelToUse under subtree @p typeToUse.
     * @param modelToUse  Owning `TITModel`.
     * @param typeToUse   Subtree identifier (`Id::console`, `Id::patch`, `Id::base`, `Id::ours`, or `Id::theirs`).
     */
    TITRunProcessor (TITModel& modelToUse, const juce::Identifier& typeToUse);

    /** @brief Stops the virtual device and releases PTY and swap resources. */
    ~TITRunProcessor() override;

    /** @brief Opens and starts the virtual device driving the TTY decoder. */
    void prepare();

    /** @brief Stops and closes the virtual device. */
    void releaseResources();

    /**
     * @brief Stops the virtual device, executes @p callback, and resumes if previously running.
     * @tparam Callback  Nullary callable executed while the device is stopped.
     * @param callback   Operation to perform safely off the device thread.
     */
    template <typename Callback>
    void restart (Callback&& callback)
    {
        const auto isPlaying { device.isPlaying() };

        device.stop();
        callback();

        if (isPlaying)
            start();
    }

    /** @brief Re-prepares the terminal buffer and swap for the current `winsize`. */
    void restart();

    /** @brief Resets the terminal buffer and swap history for the current `winsize`. */
    void clearHistory();

    /**
     * @brief Launches @p commandLine in the PTY, ensuring the terminal buffer is prepared first.
     * @param commandLine  Full git command line to execute.
     */
    void run (const juce::String& commandLine);

    /**
     * @brief Closes the active PTY session and returns its exit status.
     * @return Process exit code from `jam::TerminalTTY::close()`.
     */
    int close();

    /** @brief Getter registry exposing the swap, live slots FIFO, and model state to `ConsoleView`. */
    jam::Registry::Getters userInterfaceGetters;

    /** @brief Event bus receiving keyboard bytes to forward into the PTY stdin FIFO. */
    jam::Registry::Events chainEvents;
private:
    bool writePendingData();
    void start();
    void process() noexcept;
    void audioDeviceIOCallbackWithContext (const float* const*, int, float* const*, int, int, const juce::AudioIODeviceCallbackContext&) override;
    void audioDeviceAboutToStart (juce::AudioIODevice*) override;
    void audioDeviceStopped() override;
    void handleAsyncUpdate() override;
    void registerEvents();
    void registerUserInterfaceGetters();
    void registerChainEvents();
    void addInput (const char* bytes, int size);
    void setPendingInput();
    void prepare (jam::TerminalWinsize winsize);
    void resetBuffer (jam::TerminalWinsize winsize);
    jam::TerminalWinsize getWinsize() const;

    static std::unique_ptr<jam::TerminalTTY> createTTY();

    static constexpr int defaultHistoryCapacity { 10000 };

    TITModel& model;
    const juce::Identifier tag;
    const juce::Identifier terminalTag { jam::Format::toType (Id::terminal) };
    jam::Model state { terminalTag };
    std::unique_ptr<jam::Model::ParameterAttachment> winsizeAttachment;
    jam::TerminalProcessor::Events events;
    std::string pendingInput;
    size_t pendingInputOffset { 0 };
    jam::ByteFIFO input;
    jam::ByteFIFO images;
    juce::AbstractFifo liveSlots { jam::TerminalSwap::numLiveSlots };
    jam::VirtualDevice device { jam::VirtualDeviceType::virtualDeviceTypeName, jam::VirtualDeviceType::virtualDeviceTypeName };
    jam::AsyncUpdater::Work ttyResize;
    std::unique_ptr<jam::TerminalTTY> tty { createTTY() };
    jam::TerminalProcessor terminalProcessor;
    jam::TerminalBuffer terminalBuffer;
    jam::TerminalSwap swap;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (TITRunProcessor)
};
