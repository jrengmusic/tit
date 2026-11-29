#pragma once
#include <JuceHeader.h>
#include "generated/Generated.h"
#include "TITModel.h"

class TITRunProcessor : private jam::AsyncUpdater,
                        private juce::AudioIODeviceCallback
{
public:
    TITRunProcessor (TITModel& modelToUse, const juce::Identifier& typeToUse);
    ~TITRunProcessor() override;

    void prepare();
    void releaseResources();

    template <typename Callback>
    void restart (Callback&& callback)
    {
        const auto isPlaying { device.isPlaying() };

        device.stop();
        callback();

        if (isPlaying)
            start();
    }

    void restart();
    void clearHistory();
    void run (const juce::String& commandLine);
    int close();

    jam::Registry::Getters userInterfaceGetters;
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
