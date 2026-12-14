/**
 * @file TITProcessor.h
 * @brief Root application processor orchestrating `TITModel`, `TITGitProcessor`, menus, commands, and confirmations.
 */

#pragma once
#include <JuceHeader.h>
#include "generated/Generated.h"
#include "TITModel.h"
#include "ConfigModel.h"
#include "TITGitProcessor.h"

/**
 * @class TITProcessor
 * @brief Owns `TITModel` and `TITGitProcessor`, projecting git state into header, footer, menu, and confirmation subtrees.
 *
 * Dispatches all `map::CommandId` commands via `jam::Function::Map`, manages the
 * two-press quit confirmation timeout via `jam::Timer`, and drives modal confirmation
 * flows through `Id::confirmation` without coupling to view widgets.
 */
class TITProcessor
    : public jam::TerminalAppProcessor
    , private jam::Properties::Listener
    , private jam::AsyncUpdater
{
public:
    /** @brief Constructs the processor, registers events and commands, and attaches to `TITModel`. */
    TITProcessor();

    /** @brief Stops timers and releases terminal and model resources. */
    ~TITProcessor() override;
    /** @brief Initializes model parameters, loads disk configs, and registers all command and event listeners. */
    void prepare() override;

    /** @brief Stops confirmation timers, detaches from `TITModel`, and releases terminal resources. */
    void releaseResources() override;

    /**
     * @brief Returns the active `TITModel` instance.
     * @return Reference to the owned `TITModel`.
     */
    jam::Model& getModel() noexcept override;

    /**
     * @brief Returns the console PTY getter registry for `jam::ConsoleView`.
     * @return Reference to `TITGitProcessor::console`'s getter registry.
     */
    jam::TerminalProcessor::Getters& getConsoleGetters() noexcept;

    /**
     * @brief Returns the console PTY event bus for `jam::ConsoleView`.
     * @return Reference to `TITGitProcessor::console`'s event registry.
     */
    jam::Registry::Events& getConsoleEvents() noexcept;

    /**
     * @brief Returns the patch PTY getter registry for `ViewerPane`.
     * @return Reference to `TITGitProcessor::patch`'s getter registry.
     */
    jam::TerminalProcessor::Getters& getPatchGetters() noexcept;

    /**
     * @brief Returns the patch PTY event bus for `ViewerPane`.
     * @return Reference to `TITGitProcessor::patch`'s event registry.
     */
    jam::Registry::Events& getPatchEvents() noexcept;
    /**
     * @brief Returns the getter registry for conflict version pane @p index.
     * @param index  Zero-based conflict version index (`0` = base, `1` = ours, `2` = theirs).
     * @return Reference to the version PTY chain's getter registry.
     */
    jam::TerminalProcessor::Getters& getVersionGetters (int index) noexcept;

    /**
     * @brief Returns the event bus for conflict version pane @p index.
     * @param index  Zero-based conflict version index (`0` = base, `1` = ours, `2` = theirs).
     * @return Reference to the version PTY chain's event registry.
     */
    jam::Registry::Events& getVersionEvents (int index) noexcept;

    /** @brief Requests an async file preview derived from `TITModel::getProperties()`. */
    void requestFilePreview();

    /**
     * @brief Copies @p value to the system clipboard and displays a 2-second footer toast.
     * @param value  Text string to copy to the clipboard.
     */
    void copyToClipboardWithToast (std::string_view value);

    /** @brief Registers all History Explorer and input submit command handlers. */
    void registerHistoryCommands();

    /**
     * @brief Creates the root `TITView` and projects initial mode, header, footer, and menu state.
     * @return Newly constructed `TITView` component.
     */
    std::unique_ptr<jam::Component> createView() override;
    /**
     * @brief Reports whether @p commandId is currently executable in the active menu and git state.
     * @param commandId  The `map::CommandId` to query.
     * @return True when the command is active.
     */
    bool isCommandActive (juce::CommandID commandId) const;

    /**
     * @brief Executes or opens a confirmation dialog for @p commandId.
     * @param commandId  The `map::CommandId` to perform.
     */
    void perform (juce::CommandID commandId);

    /**
     * @brief Executes an input submission command with the text entered in `InputView`.
     * @param commandId  The submit `map::CommandId`.
     * @param text       Trimmed UTF-8 input text from `InputView`.
     */
    void performInput (juce::CommandID commandId, std::string_view text);

    /**
     * @brief Completes the active confirmation dialog and dispatches its confirmed command.
     * @param returnValue  Modal result (`1` = primary, `2` = secondary, `0` = cancel).
     */
    void modalStateFinished (int returnValue);

    /** @brief Handles quit requests with a running-operation guard and two-press confirmation window. */
    void systemRequestedQuit() override;

private:
    /** @brief Switches to `map::EditorMode::console` and executes @p commandLines via `TITGitProcessor::run()`. */
    void runGit (const jam::Strings& commandLines, const jam::Strings& fallbackCommandLines = {});
    /** @brief Returns the `Id::git` child tree from `TITModel::getProperties()`. */
    jam::Properties getGitTree() const;

    /**
     * @brief Resolves overloaded shortcuts (such as `p` and `r`) to the concrete command for the current git state.
     * @param commandId  The raw `map::CommandId` invoked by the key sheet.
     * @return The resolved `map::CommandId`.
     */
    juce::CommandID getCommandId (juce::CommandID commandId) const;

    /** @brief Registers `jam::Properties` property listeners on `TITModel::getProperties()`. */
    void registerEvents();

    /** @brief Registers all mode, confirmation, and confirmed command handlers. */
    void registerCommands();

    /** @brief Registers direct mode transitions, preference mutators, and non-destructive git commands. */
    void registerModeCommands();

    /** @brief Registers confirmation dialog builders for destructive or multi-choice commands. */
    void registerConfirmations();

    /** @brief Registers post-confirmation git command handlers keyed by `map::CommandId`. */
    void registerConfirmedCommands();

    /** @brief Stops the quit/clear confirmation timer and clears active confirmation flags. */
    void resetConfirmations();

    /** @brief Projects current `Id::git` state into the root header rows on `TITModel::getProperties()`. */
    void setHeader();

    /** @brief Projects priority-ordered footer text into `Id::footer`. */
    void setFooter();

    /** @brief Rebuilds the `Id::menu` subtree for the active `Id::mode`. */
    void setMenu();

    /** @brief Maps `Id::operation` to its corresponding menu `map::EditorMode`. */
    void setModeFromOperation();

    /**
     * @brief Populates `Id::confirmation` from `cast` LUTs and enters `map::EditorMode::confirmation`.
     * @param commandId        Command to dispatch when the dialog finishes.
     * @param dialog           Index in `map::Confirmation`.
     * @param titleArgs        Optional `%s` substitutions for the title template.
     * @param explanationArgs  Optional `%s` substitutions for the explanation template.
     * @param hasCancel        True for dual-action dialogs that require a third Cancel button.
     */
    void setConfirmation (juce::CommandID commandId, int dialog,
                          std::initializer_list<std::string_view> titleArgs = {},
                          std::initializer_list<std::string_view> explanationArgs = {},
                          bool hasCancel = false);

    /**
     * @brief Populates `Id::confirmation` for a single-button alert and enters `map::EditorMode::confirmation`.
     * @param title        Dialog title text.
     * @param description  Dialog message body.
     */
    void setAlert (std::string_view title, std::string_view description);

    /** @brief Toggles the `Id::autoUpdate` user preference and persists `settings.md`. */
    void setPreferenceAutoUpdate();
    /** @brief Adjusts `Id::updateInterval` by @p delta minutes, clamped to `[minUpdateInterval, 60]`. */
    void setInterval (int delta);

    /** @brief Cancels a running git operation or navigates back to the parent mode. */
    void cancelMode();

    /** @brief Loads the active commit's file list on demand when not yet cached. */
    void readSelectedCommitFiles();
    /** @brief Loads Base, Ours, and Theirs previews for the selected conflict file. */
    void readSelectedConflictVersions();

    /** @brief Registers branch picker commands (switch, create, merge, rebase, delete). */
    void registerBranchCommands();

    /** @brief Registers conflict resolution commands (mark version and apply resolution). */
    void registerConflictCommands();

    /** @brief Registers interactive rebase commands (pick, squash, fixup, reword, drop, reorder, execute). */
    void registerRebaseCommands();

    /** @brief Registers setup wizard progression and SSH key generation commands. */
    void registerSetupCommands();

    /** @brief Triggers a background fetch when auto-update is enabled and the user is idle. */
    void pollRemoteUpdate();

    /**
     * @brief Returns the three stage labels (`Base`, `Ours`, `Theirs`) for conflict version panes.
     * @return Three-element label array in stage order.
     */
    jam::Strings getConflictLabels() const;

    /**
     * @brief Returns the currently selected branch child from `Id::branches`.
     * @return Selected branch `jam::Properties`, or invalid when empty.
     */
    jam::Properties getSelectedBranch() const;

    /** @brief Refreshes header, footer, and menu projections after git state updates. */
    void handleAsyncUpdate() override;

    /**
     * @brief Dispatches `TITModel::getProperties()` property changes through the `events` LUT.
     * @param tree      Modified `jam::Properties`.
     * @param property  Identifier of the changed property.
     */
    void propertyChanged (jam::Properties& tree, const jam::Identifier& property) override;

    /**
     * @brief Reacts to new header rows and populated conflict file lists.
     * @param parent  Parent `jam::Properties`.
     * @param child   Added child `jam::Properties`.
     */
    void childAdded (jam::Properties& parent, jam::Properties& child) override;

    /** @brief Single-callback `jam::Timer` wrapper for processor timeouts and periodic polling. */
    class CallbackTimer final : public jam::Timer
    {
    public:
        explicit CallbackTimer (jam::FixedSizeFunction<jam::Function::pointerCapacity, void ()> callback);
        ~CallbackTimer() override;

    private:
        void timerCallback() override;

        jam::FixedSizeFunction<jam::Function::pointerCapacity, void ()> onTick;

        JAM_DECLARE_NON_COPYABLE (CallbackTimer)
    };
    static constexpr int confirmTimeoutMs { 2000 };
    static constexpr int pollIntervalMs { 10000 };
    static constexpr int idleThresholdMs { 30000 };
    static constexpr int64_t msPerMinute { 60000 };
    static constexpr int toastPreviewLength { 36 };
    static constexpr int minUpdateInterval { 1 };
    int64_t lastAutoUpdateMs { 0 };
    jam::SharedInstance<TITModel> model { std::in_place };
    jam::SharedInstance<ConfigModel> config { std::in_place, *model };
    TITGitProcessor git;
    jam::Function::Map<jam::Identifier, jam::Function::pointerCapacity, void (jam::Properties&)> events;
    jam::Function::Map<juce::CommandID, jam::Function::pointerCapacity, void ()> commands;
    jam::Function::Map<juce::CommandID, jam::Function::pointerCapacity, void (std::string_view)> inputCommands;
    jam::Function::Map<juce::CommandID, jam::Function::pointerCapacity, void ()> confirmations;
    jam::Function::Map<juce::CommandID, jam::Function::pointerCapacity, void (int)> confirmedCommands;
    CallbackTimer confirmTimer { [this] { resetConfirmations(); } };
    CallbackTimer autoUpdateTimer { [this] { pollRemoteUpdate(); } };
    //==============================================================================
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (TITProcessor)
};
