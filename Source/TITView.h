/**
 * @file TITView.h
 * @brief Root terminal view and `juce::ApplicationCommandTarget` for TIT.
 */

#pragma once
#include <JuceHeader.h>
#include "generated/Generated.h"
#include "TITProcessor.h"
#include "TITStyle.h"
#include "BannerView.h"
#include "BranchView.h"
#include "ConflictView.h"
#include "RebaseView.h"
#include "SetupWizardView.h"
#include "HistoryView.h"
#include "InputView.h"
#include "MenuView.h"
#include "Separator.h"
#include "Spinner.h"
/**
 * @class TITView
 * @brief Stateless root terminal view that hosts declarative `ViewPanel` layouts, central views
 *        (`jam::ConsoleView`, `InputView`, `HistoryView`, `BranchView`, `ConflictView`, `RebaseView`, `SetupWizardView`), and routes commands.
 * config/theme reloads, enforces the minimum terminal size gate, and opens scoped
 * `jam::MessageBox` dialogs reactively when `Id::mode` enters `map::EditorMode::confirmation`.
 */
class TITView
    : public jam::TerminalView
    , public juce::ApplicationCommandTarget
{
public:
    /**
     * @brief Constructs the root view and binds it to @p processorToUse.
     * @param processorToUse  The owning `TITProcessor` instance.
     */
    explicit TITView (TITProcessor& processorToUse);

    /** @brief Default destructor. */
    ~TITView() override = default;

    /**
     * @brief Paints the terminal background and the minimum-size warning when too small.
     * @param g  Target graphics context.
     */
    void paint (jam::Graphics& g) override;

    /** @brief Lays out the chrome `panel` and central `editor` panels within the terminal bounds. */
    void resized() override;

    /** @brief Relays out child views and `consoleView` content bounds when StyleSheet border insets change. */
    void styleSheetChanged() override;

    /**
     * @brief Forwards keyboard focus to the default focusable child component.
     * @param cause  Reason for the focus change.
     */
    void focusGained (jam::Component::FocusChangeType cause) override;

    /**
     * @brief Records the activity timestamp and delegates key handling to `jam::TerminalView`.
     * @param key  The key press event.
     * @return True when the key press was consumed.
     */
    bool keyPressed (const jam::KeyPress& key) override;

    /**
     * @brief Reloads `~/.config/tit/` files on `.md` edits and refreshes theme and key bindings.
     * @param file   The modified file.
     * @param event  The file watcher event type.
     */
    void fileChanged (const juce::File& file, jam::File::Watcher::Event event) override;

    /**
     * @brief Returns the next command target in the component hierarchy.
     * @return Next `juce::ApplicationCommandTarget`, or `nullptr`.
     */
    juce::ApplicationCommandTarget* getNextCommandTarget() override;

    /**
     * @brief Registers all `map::CommandId` entries with `juce::ApplicationCommandManager`.
     * @param commands  Array receiving the command IDs.
     */
    void getAllCommands (juce::Array<juce::CommandID>& commands) override;

    /**
     * @brief Populates name and active state for @p commandID from `TITProcessor::isCommandActive()`.
     * @param commandID  The command to describe.
     * @param result     Command info structure to populate.
     */
    void getCommandInfo (juce::CommandID commandID, juce::ApplicationCommandInfo& result) override;

    /**
     * @brief Delegates command execution to `TITProcessor::perform()`.
     * @param info  Command invocation details.
     * @return True when handled.
     */
    bool perform (const InvocationInfo& info) override;

private:
    /** @brief Returns true when the terminal meets `Id::minColumns` by `Id::minRows`. */
    bool isSpaceAvailable() const;

    /** @brief Registers `jam::Properties` property listeners for `Id::operation` and `Id::mode`. */
    void registerEvents();

    /** @brief Shows or hides the header rows based on whether a repository is open. */
    void setHeaderRowsVisible (bool shouldBeVisible);

    /** @brief Synchronizes central view visibility and keyboard focus with `Id::mode`. */
    void setActiveView();

    /** @brief Moves keyboard focus to the default focusable child component. */
    void focusDefaultChild();

    /** @brief Opens a scoped `jam::MessageBox` from the `Id::confirmation` subtree. */
    void showMessageBox();

    /** @brief Dispatches `jam::Properties` property changes through the `events` LUT. */
    void propertyChanged (jam::Properties& tree, const jam::Identifier& property) override;
    /** @brief Returns true when @p mode is a text-input `map::EditorMode`. */
    static bool isInputMode (int mode) noexcept;

    /** @brief Returns true when @p mode uses single-line `map::EditorMode::prompt` input. */
    static bool isSingleLineInputMode (int mode) noexcept;

    /** @brief Returns true when @p commandId submits `InputView` text. */
    static bool isSubmitCommand (juce::CommandID commandId) noexcept;

    jam::Function::Map<jam::Identifier, jam::Function::pointerCapacity, void (jam::Properties&)> events;
    jam::SharedInstance<map::CommandId> commandIds { std::in_place };
    std::unique_ptr<jam::ViewPanel> panel;
    std::unique_ptr<jam::ViewPanel> editor;
    jam::PaneComponent consolePane;
    jam::ConsoleView consoleView;
    InputView inputView;
    InputView remoteInputView;
    HistoryView historyView;
    BranchView branchView;
    ConflictView conflictView;
    RebaseView rebaseView;
    SetupWizardView setupWizardView;
    std::unique_ptr<jam::AlertWindow> messageBox;
    //==============================================================================
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (TITView)
};
