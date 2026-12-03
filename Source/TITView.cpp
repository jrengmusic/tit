#include "TITView.h"
#include "ConfigModel.h"

TITView::TITView (TITProcessor& processorToUse)
    : jam::TerminalView (processorToUse, std::make_unique<TITStyle> (processorToUse.getModel().state))
    , consolePane (*TITModel::getInstance(), state.getChildWithName (jam::Format::toType (Id::console)))
    , consoleView (state.getChildWithName (jam::Format::toType (Id::console)),
                   processorToUse.getConsoleGetters(),
                   processorToUse.getConsoleEvents())
    , inputView (*TITModel::getInstance())
    , remoteInputView (*TITModel::getInstance(), Id::remoteUrl)
    , historyView (*TITModel::getInstance(), processorToUse.getPatchGetters(), processorToUse.getPatchEvents())
    , branchView (*TITModel::getInstance())
    , conflictView (*TITModel::getInstance(),
                    { processorToUse.getVersionGetters (0), processorToUse.getVersionGetters (1), processorToUse.getVersionGetters (2) },
                    { processorToUse.getVersionEvents (0), processorToUse.getVersionEvents (1), processorToUse.getVersionEvents (2) })
    , rebaseView (*TITModel::getInstance())
    , setupWizardView (*TITModel::getInstance())
{
    jam::Registry::Registration registration;
    registration.components = [] (jam::Registry& registry)
    {
        registry.registerComponent<juce::Label> (Id::label);
        registry.registerComponent<Spinner> (Id::spinner);
        registry.registerComponent<Separator> (Id::separator);
        registry.registerComponent<MenuView> (Id::menu);
        registry.registerComponent<BannerView> (Id::banner);
    };

    initialiseRegistry (registration);
    registerEvents();
    commandManager->registerAllCommandsForTarget (this);
    setKeys();
    watchDirectory (ConfigModel::getConfigFile ({}));

    if (const auto layout { jam::HtmlDocument::getOrCreate (juce::Identifier { files::panelLayout }) }; layout != nullptr)
    {
        panel = jam::ViewPanel::create (state, *layout);
        addAndMakeVisible (*panel);
    }

    if (const auto layout { jam::HtmlDocument::getOrCreate (juce::Identifier { files::viewLayout }) }; layout != nullptr)
    {
        editor = jam::ViewPanel::create (state, *layout);
        addAndMakeVisible (*editor);
    }

    consoleView.setMode (map::EditorMode::reader);
    consolePane.addAndMakeVisible (consoleView);
    addChildComponent (consolePane);
    addChildComponent (inputView);
    addChildComponent (remoteInputView);
    addChildComponent (historyView);
    addChildComponent (branchView);
    addChildComponent (conflictView);
    addChildComponent (rebaseView);
    addChildComponent (setupWizardView);

    const auto git { state.getChildWithName (jam::Format::toType (Id::git)) };
    setHeaderRowsVisible (static_cast<int> (git.getProperty (Id::operation)) != map::Operation::notRepo);
}

void TITView::paint (juce::Graphics& g)
{
    g.fillAll (findColour (map::ColourId::headerViewBackgroundColourId));

    if (not isSpaceAvailable())
    {
        g.setColour (findColour (map::ColourId::headerViewTextColourId));
        g.drawText (juce::String::fromUTF8 (text::Footer::tooSmall), getLocalBounds(), juce::Justification::centred);
    }
}

void TITView::resized()
{
    const auto editorVerticalPadding { jam::StyleManager::getInstance()->getMetrics<int> (jam::CssDocument::getSheetType (files::styleSheet), Id::editorVerticalPadding) };
    auto area { getLocalBounds() };
    const auto visible { isSpaceAvailable() };

    if (panel != nullptr)
    {
        panel->setVisible (visible);
        panel->setBounds (area);

        if (visible)
        {
            if (auto* header { panel->findChildWithID (jam::Format::toType (Id::header).toString()) })
                area.removeFromTop (header->getHeight());

            if (auto* footer { panel->findChildWithID (jam::Format::toType (Id::footer).toString()) })
                area.removeFromBottom (footer->getHeight());
        }
    }

    const auto contentBounds { area.reduced (0, editorVerticalPadding) };

    if (editor != nullptr)
        editor->setBounds (contentBounds);

    const auto singleLineInputRows { lookAndFeel->getMetric (Id::singleLineInputRows) };
    const auto mode { static_cast<int> (state.getProperty (Id::mode)) };
    consolePane.setBounds (contentBounds);
    consoleView.setBounds (consolePane.getContentBounds());
    if (mode == map::EditorMode::initialBranchName)
    {
        static constexpr int numInitInputs { 2 };
        static constexpr int fieldGapRows { 1 };
        auto stacked { contentBounds.withSizeKeepingCentre (contentBounds.getWidth(), singleLineInputRows * numInitInputs + fieldGapRows) };

        inputView.setBounds (stacked.removeFromTop (singleLineInputRows));
        stacked.removeFromTop (fieldGapRows);
        remoteInputView.setBounds (stacked.removeFromTop (singleLineInputRows));
    }
    else
    {
        inputView.setBounds (isSingleLineInputMode (mode) ? contentBounds.withSizeKeepingCentre (contentBounds.getWidth(), singleLineInputRows) : contentBounds);
    }
    historyView.setBounds (contentBounds);
    branchView.setBounds (contentBounds);
    conflictView.setBounds (contentBounds);
    rebaseView.setBounds (contentBounds);
    setupWizardView.setBounds (contentBounds);
    setActiveView();
    repaint();
}

void TITView::lookAndFeelChanged()
{
    resized();
}

void TITView::focusGained (juce::Component::FocusChangeType)
{
    focusDefaultChild();
}

void TITView::focusDefaultChild()
{
    if (auto traverser { createKeyboardFocusTraverser() }; traverser != nullptr)
    {
        if (auto* target { traverser->getDefaultComponent (this) }; target != nullptr and target != this)
            target->grabKeyboardFocus();
    }
}
bool TITView::keyPressed (const juce::KeyPress& key)
{
    state.setProperty (Id::lastActivity, juce::Time::currentTimeMillis(), nullptr);

    if (static_cast<int> (state.getProperty (Id::mode)) == map::EditorMode::initialBranchName)
    {
        const auto code { key.getKeyCode() };

        if (code == juce::KeyPress::tabKey)
        {
            (inputView.hasKeyboardFocus (true) ? remoteInputView : inputView).grabKeyboardFocus();
            return true;
        }

        if (code == juce::KeyPress::downKey)
        {
            remoteInputView.grabKeyboardFocus();
            return true;
        }

        if (code == juce::KeyPress::upKey)
        {
            inputView.grabKeyboardFocus();
            return true;
        }
    }

    return jam::TerminalView::keyPressed (key);
}

void TITView::fileChanged (const juce::File& file, jam::File::Watcher::Event event)
{
    if (file.hasFileExtension (Extensions::md))
    {
        ConfigModel::getInstance()->loadFromPath();
        jam::TerminalView::fileChanged (file, event);
    }
}

juce::ApplicationCommandTarget* TITView::getNextCommandTarget()
{
    return findFirstTargetParentComponent();
}

void TITView::getAllCommands (juce::Array<juce::CommandID>& commands)
{
    jam::CommandManager::addCommands (commands, *commandIds);
}

void TITView::getCommandInfo (juce::CommandID commandID, juce::ApplicationCommandInfo& result)
{
    jam::CommandManager::setInfo (result, commandIds->get (commandID).toString());
    result.setActive (static_cast<TITProcessor&> (processor).isCommandActive (commandID));
}

bool TITView::perform (const InvocationInfo& info)
{
    auto& titProcessor { static_cast<TITProcessor&> (processor) };

    if (isSubmitCommand (info.commandID))
    {
        const auto text { inputView.getText() };
        titProcessor.performInput (info.commandID, jam::Strings::getView (text));
    }
    else
    {
        titProcessor.perform (info.commandID);
    }

    return true;
}

void TITView::showMessageBox()
{
    const auto confirmation { state.getChildWithName (jam::Format::toType (Id::confirmation)) };

    if (confirmation.isValid())
    {
        const auto title { confirmation.getProperty (Id::title).toString() };
        const auto description { confirmation.getProperty (Id::description).toString() };
        const auto yes { confirmation.getProperty (Id::yes).toString() };
        const auto no { confirmation.getProperty (Id::no).toString() };
        auto onFinished = [this] (int result)
        {
            static_cast<TITProcessor&> (processor).modalStateFinished (result);
            grabKeyboardFocus();
        };

        if (confirmation.hasProperty (Id::cancel))
        {
            const auto cancel { confirmation.getProperty (Id::cancel).toString() };
            messageBox = jam::MessageBox::showScopedYesNoCancelBox (jam::Strings::getView (title),
                                                                    jam::Strings::getView (description),
                                                                    jam::Strings::getView (yes),
                                                                    jam::Strings::getView (no),
                                                                    jam::Strings::getView (cancel),
                                                                    this,
                                                                    std::move (onFinished));
        }
        else if (confirmation.hasProperty (Id::no))
        {
            messageBox = jam::MessageBox::showScopedYesNoBox (jam::Strings::getView (title),
                                                              jam::Strings::getView (description),
                                                                    jam::Strings::getView (yes),
                                                                    jam::Strings::getView (no),
                                                                    this,
                                                                    std::move (onFinished));
        }
        else
        {
            messageBox = jam::MessageBox::showScopedAlert (jam::Strings::getView (title),
                                                           jam::Strings::getView (description),
                                                           jam::Strings::getView (yes),
                                                           this,
                                                           std::move (onFinished));
        }
    }
}

bool TITView::isSpaceAvailable() const
{
    return getLocalBounds().contains (juce::Rectangle<int> { lookAndFeel->getMetric (Id::minColumns),
                                                             lookAndFeel->getMetric (Id::minRows) });
}

void TITView::registerEvents()
{
    events.add (Id::operation, [this] (const juce::Identifier&, juce::ValueTree& tree)
    {
        if (tree.hasType (jam::Format::toType (Id::git)))
        {
            setHeaderRowsVisible (static_cast<int> (tree.getProperty (Id::operation)) != map::Operation::notRepo);
            resized();
        }
    });

    events.add (Id::mode, [this] (const juce::Identifier&, juce::ValueTree&)
    {
        const auto mode { static_cast<int> (state.getProperty (Id::mode)) };

        if (mode == map::EditorMode::confirmation)
        {
            showMessageBox();
        }
        else if (isInputMode (mode))
        {
            static const jam::HashMap<int, const char*> inputLabels {
                { map::EditorMode::input, text::Footer::commitMessage },
                { map::EditorMode::rebaseReword, text::Footer::rewordCommit },
                { map::EditorMode::branchName, text::Branch::newBranchName },
                { map::EditorMode::email, text::Setup::emailPrompt },
                { map::EditorMode::initialBranchName, text::Repository::initialBranchName },
                { map::EditorMode::repositoryName, text::Repository::repositoryName },
                { map::EditorMode::repositoryUrl, text::Repository::repositoryUrl },
                { map::EditorMode::remoteUrl, text::Repository::remoteUrl },
            };
            const auto command { static_cast<juce::CommandID> (static_cast<int> (state.getProperty (Id::command))) };
            const auto label { mode == map::EditorMode::remoteUrl and command == map::CommandId::switchRemote
                                   ? text::Repository::newRemoteUrl
                                   : inputLabels.at (mode) };

            inputView.setTopLeftLabel (juce::String::fromUTF8 (label));
            inputView.setDocument (state.getProperty (Id::text).toString(),
                                   isSingleLineInputMode (mode) ? map::EditorMode::prompt : map::EditorMode::insert);

            if (mode == map::EditorMode::initialBranchName)
            {
                remoteInputView.setTopLeftLabel (juce::String::fromUTF8 (text::Repository::remoteUrlOptional));
                remoteInputView.setDocument (state.getProperty (Id::remoteUrl).toString(), map::EditorMode::prompt);
            }

            resized();
        }
        else
        {
            if (mode == map::EditorMode::history or mode == map::EditorMode::branchPicker)
                state.setProperty (Id::focusedPane, static_cast<int> (map::Pane::records), nullptr);
            else if (mode == map::EditorMode::conflictResolve)
                state.setProperty (Id::focusedPane, static_cast<int> (map::ConflictPane::files), nullptr);

            setActiveView();
        }
    });
}

void TITView::setHeaderRowsVisible (bool shouldBeVisible)
{
    if (auto* header { panel != nullptr ? panel->findChildWithID (jam::Format::toType (Id::header).toString()) : nullptr })
    {
        for (const auto& rowId : { Id::workingTreeDescription, Id::timeline, Id::timelineDescription })
        {
            if (auto* row { header->findChildWithID (jam::Format::toType (rowId).toString()) })
                row->setVisible (shouldBeVisible);
        }
    }
}

void TITView::setActiveView()
{
    const auto visible { isSpaceAvailable() };
    const auto mode { static_cast<int> (state.getProperty (Id::mode)) };
    const auto showConsole { visible and mode == map::EditorMode::console };
    const auto showInput { visible and isInputMode (mode) };
    const auto showHistory { visible and (mode == map::EditorMode::history or mode == map::EditorMode::search) };
    const auto showBranch { visible and mode == map::EditorMode::branchPicker };
    const auto showConflict { visible and mode == map::EditorMode::conflictResolve };
    const auto showRebase { visible and mode == map::EditorMode::rebaseList };
    const auto showSetup { visible and mode == map::EditorMode::setupWizard };
    const auto showMenu { visible and not showConsole and not showInput and not showHistory
                          and not showBranch and not showConflict and not showRebase and not showSetup };

    consolePane.setVisible (showConsole);
    inputView.setVisible (showInput);
    remoteInputView.setVisible (showInput and mode == map::EditorMode::initialBranchName);
    historyView.setVisible (showHistory);
    branchView.setVisible (showBranch);
    conflictView.setVisible (showConflict);
    rebaseView.setVisible (showRebase);
    setupWizardView.setVisible (showSetup);

    if (editor != nullptr)
        editor->setVisible (showMenu);

    if (isShowing())
    {
        const std::array<std::pair<bool, juce::Component*>, 7> focusTargets { {
            { showConsole, &consoleView },
            { showInput, &inputView },
            { showHistory, &historyView },
            { showBranch, &branchView },
            { showConflict, &conflictView },
            { showRebase, &rebaseView },
            { showSetup, &setupWizardView },
        } };

        for (const auto& [isActive, target] : focusTargets)
        {
            if (isActive)
            {
                target->grabKeyboardFocus();
                return;
            }
        }

        if (showMenu)
            focusDefaultChild();
    }
}

bool TITView::isInputMode (int mode) noexcept
{
    return isSingleLineInputMode (mode) or mode == map::EditorMode::input or mode == map::EditorMode::rebaseReword;
}

bool TITView::isSingleLineInputMode (int mode) noexcept
{
    static const jam::HashMap<int, bool> singleLineModes {
        { map::EditorMode::branchName, true },
        { map::EditorMode::email, true },
        { map::EditorMode::initialBranchName, true },
        { map::EditorMode::repositoryName, true },
        { map::EditorMode::repositoryUrl, true },
        { map::EditorMode::remoteUrl, true },
    };

    return singleLineModes.contains (mode);
}

bool TITView::isSubmitCommand (juce::CommandID commandId) noexcept
{
    static const jam::HashMap<juce::CommandID, bool> submitCommands {
        { map::CommandId::inputSubmit, true },
        { map::CommandId::newBranchNameSubmit, true },
        { map::CommandId::rewordSubmit, true },
        { map::CommandId::emailSubmit, true },
        { map::CommandId::initialBranchNameSubmit, true },
        { map::CommandId::repositoryNameSubmit, true },
        { map::CommandId::repositoryUrlSubmit, true },
        { map::CommandId::remoteUrlSubmit, true },
    };

    return submitCommands.contains (commandId);
}

void TITView::valueTreePropertyChanged (juce::ValueTree& tree, const juce::Identifier& property)
{
    if (events.contains (property))
        events.get (property, tree);
}
