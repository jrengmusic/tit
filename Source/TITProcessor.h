/**
 * @file TITProcessor.h
 * @brief Root application processor orchestrating `TITModel`, `TITGitProcessor`, menus, commands, and confirmations.
 */

#pragma once
#include <JuceHeader.h>
#include "generated/Generated.h"
#include "TITModel.h"
#include "TITGitProcessor.h"

/**
 * @class TITProcessor
 * @brief Owns `TITModel` and `TITGitProcessor`, projecting git state into header, footer, menu, and confirmation subtrees.
 *
 * Dispatches all `map::CommandId` commands via `jam::Function::Map`, manages the
 * two-press quit confirmation timeout via `juce::Timer`, and drives modal confirmation
 * flows through `Id::confirmation` without coupling to view widgets.
 */
class TITProcessor
    : public jam::TerminalAppProcessor
    , private juce::ValueTree::Listener
    , private juce::Timer
{
public:
    /** @brief Constructs the processor, registers events and commands, and attaches to `TITModel`. */
    TITProcessor();

    /** @brief Stops timers and releases terminal and model resources. */
    ~TITProcessor() override;

    /** @brief Cleans stale `.git/index.lock`, loads `~/.config/tit/`, prepares PTYs, and triggers initial git scan. */
    /** @brief Cleans stale `.git/index.lock`, loads `~/.config/tit/`, prepares PTYs, and triggers initial git scan. */
    void prepare() override;

    /** @brief Stops confirmation timers, detaches from `TITModel`, and releases terminal resources. */
    void releaseResources() override;

    /**
     * @brief Returns the active `TITModel` instance.
     * @return Reference to the owned `TITModel`.
     */
    jam::Model& getModel() noexcept override;

    /**
     * @brief Returns the console PTY getter registry for `ConsoleView`.
     * @return Reference to `TITGitProcessor::console`'s getter registry.
     */
    jam::Registry::Getters& getConsoleGetters() noexcept;

    /**
     * @brief Returns the console PTY event bus for `ConsoleView`.
     * @return Reference to `TITGitProcessor::console`'s event registry.
     */
    jam::Registry::Events& getConsoleEvents() noexcept;

    /**
     * @brief Returns the patch PTY getter registry for `ViewerPane`.
     * @return Reference to `TITGitProcessor::patch`'s getter registry.
     */
    jam::Registry::Getters& getPatchGetters() noexcept;

    /**
     * @brief Returns the patch PTY event bus for `ViewerPane`.
     * @return Reference to `TITGitProcessor::patch`'s event registry.
     */
    jam::Registry::Events& getPatchEvents() noexcept;

    /** @brief Requests an async file preview derived from `TITModel::state`. */
    void requestFilePreview();

    /**
     * @brief Copies @p value to the system clipboard and displays a 2-second footer toast.
     * @param value  Text string to copy to the clipboard.
     */
    void copyToClipboardWithToast (const juce::String& value);

    /** @brief Registers all History Explorer and input submit command handlers. */
    void registerHistoryCommands();

    /**
     * @brief Creates the root `TITView` and projects initial mode, header, footer, and menu state.
     * @return Newly constructed `TITView` component.
     */
    std::unique_ptr<juce::Component> createView() override;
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
    void runGit (const juce::StringArray& commandLines, const juce::StringArray& fallbackCommandLines = {});
    /** @brief Returns the `Id::git` child tree from `TITModel::state`. */
    juce::ValueTree getGitTree() const;

    /**
     * @brief Resolves overloaded shortcuts (such as `p` and `r`) to the concrete command for the current git state.
     * @param commandId  The raw `map::CommandId` invoked by the key sheet.
     * @return The resolved `map::CommandId`.
     */
    juce::CommandID getCommandId (juce::CommandID commandId) const;

    /** @brief Registers `ValueTree` property listeners on `TITModel::state`. */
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

    /** @brief Projects current `Id::git` state into the `#HEADER` subtree rows. */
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

    /** @brief Toggles the `Id::autoUpdate` user preference and persists `user.md`. */
    void setPreferenceAutoUpdate();

    /** @brief Cancels a running git operation or navigates back to the parent mode. */
    void cancelMode();

    /** @brief Loads the active commit's file list on demand when not yet cached. */
    void readSelectedCommitFiles();

    /** @brief Clears quit and clear confirmation flags when the timeout expires. */
    void timerCallback() override;

    /** @brief Reacts to `TITModel::state` property changes for git, preferences, and registered events. */
    void valueTreePropertyChanged (juce::ValueTree& tree, const juce::Identifier& property) override;

    /** @brief Refreshes the menu when `Id::preferences` is replaced on reload. */
    void valueTreeChildAdded (juce::ValueTree& parent, juce::ValueTree& child) override;

    static constexpr int confirmTimeoutMs { 2000 };
    static constexpr int defaultDescriptionIndent { 3 };
    static constexpr int defaultMinSplitDiffWidth { 100 };
    static constexpr int toastPreviewLength { 36 };
    jam::SharedInstance<TITModel> model { std::in_place };
    TITGitProcessor git;
    jam::Function::Map<juce::Identifier, jam::Function::pointerCapacity, void (juce::ValueTree&)> events;
    jam::Function::Map<juce::CommandID, jam::Function::pointerCapacity, void ()> commands;
    jam::Function::Map<juce::CommandID, jam::Function::pointerCapacity, void (const juce::String&)> inputHandlers;
    jam::Function::Map<juce::CommandID, jam::Function::pointerCapacity, void ()> confirmations;
    jam::Function::Map<juce::CommandID, jam::Function::pointerCapacity, void (int)> confirmedCommands;
    //==============================================================================
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (TITProcessor)
};
