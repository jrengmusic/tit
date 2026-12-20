#include "TITView.h"
#include "ConfigModel.h"

TITView::TITView (TITProcessor& processorToUse)
    : jam::TerminalView (processorToUse)
    , consolePane (getProperties().getChildWithName (jam::Identifier::toType (Id::console)))
    , consoleView (getProperties().getChildWithName (jam::Identifier::toType (Id::console)),
                   processorToUse.getConsoleGetters(),
                   processorToUse.getConsoleEvents())
    , inputView (getProperties())
    , remoteInputView (getProperties(), Id::remoteUrl)
    , historyView (getProperties(), processorToUse.getPatchGetters(), processorToUse.getPatchEvents())
    , branchView (getProperties())
    , conflictView (getProperties(),
                    { processorToUse.getVersionGetters (0), processorToUse.getVersionGetters (1) },
                    { processorToUse.getVersionEvents (0), processorToUse.getVersionEvents (1) })
    , rebaseView (getProperties())
    , setupWizardView (getProperties())
{
    TITStyle::registerStyle (getStyle());

    jam::Registry::Registration registration;
    registration.components = [] (jam::Registry& registry)
    {
        registry.registerComponent<jam::Label> (jam::Strings::getView (Id::label));
        registry.registerComponent<Spinner> (jam::Strings::getView (Id::spinner));
        registry.registerComponent<Separator> (jam::Strings::getView (Id::separator));
        registry.registerComponent<MenuView> (jam::Strings::getView (Id::menu));
        registry.registerComponent<BannerView> (jam::Strings::getView (Id::banner));
    };

    initialiseRegistry (registration);
    registerEvents();
    commandManager->registerAllCommandsForTarget (this);
    setKeys();
    watchDirectory (ConfigModel::getConfigFile ({}));

    static constexpr float terminalHostScale { 1.0f };

    if (const auto layout { jam::HtmlDocument::getOrCreate (files::panelLayout) }; layout != nullptr)
    {
        panel = jam::ViewPanel::create (getProperties(), *layout, terminalHostScale);
        panel->setEmUnit (terminalHostScale);
        addAndMakeVisible (*panel);
    }

    if (const auto layout { jam::HtmlDocument::getOrCreate (files::viewLayout) }; layout != nullptr)
    {
        editor = jam::ViewPanel::create (getProperties(), *layout, terminalHostScale);
        editor->setEmUnit (terminalHostScale);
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

    const auto git { getProperties().getChildWithName (jam::Identifier::toType (Id::git)) };
    setHeaderRowsVisible (jam::PropertyConvert::toInt (git.getProperty (Id::operation)) != map::Operation::notRepo);
}

void TITView::paint (jam::Graphics& g)
{
    g.fillAll (findColour (map::ColourId::headerViewBackgroundColourId));

    if (not isSpaceAvailable())
    {
        g.setColour (findColour (map::ColourId::headerViewTextColourId));
        g.drawText (text::Footer::tooSmall, getLocalBounds(), jam::Justification::centred);
    }
}

void TITView::resized()
{
    const auto editorVerticalPadding { getStyle().getMetric<int> (Id::editorVerticalPadding) };
    auto area { getLocalBounds() };
    const auto visible { isSpaceAvailable() };

    if (panel != nullptr)
    {
        panel->setVisible (visible);
        panel->setBounds (area);

        if (visible)
        {
            if (auto* header { panel->getTargetComponent()->findChildWithID (jam::Identifier::toType (Id::header).toString()) })
                area.removeFromTop (header->getHeight());

            if (auto* footer { panel->getTargetComponent()->findChildWithID (jam::Identifier::toType (Id::footer).toString()) })
                area.removeFromBottom (footer->getHeight());
        }
    }

    const auto contentBounds { area.reduced (0, editorVerticalPadding) };

    if (editor != nullptr)
        editor->setBounds (contentBounds);

    const auto singleLineInputRows { getStyle().getMetric<int> (Id::singleLineInputRows) };
    const auto mode { jam::PropertyConvert::toInt (getProperties().getProperty (Id::mode)) };
    consolePane.setBounds (contentBounds);
    consoleView.setBounds (consolePane.getContentBounds());
    if (mode == map::EditorMode::initialBranchName)
    {
        static constexpr int numInitInputs { 2 };
        const auto fieldGapRows { getStyle().getMetric<int> (Id::inputGapRows) };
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

void TITView::styleSheetChanged()
{
    resized();
}

void TITView::focusGained (jam::Component::FocusChangeType)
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

bool TITView::keyPressed (const jam::KeyPress& key)
{
    auto root { getProperties() };
    root.setProperty (Id::lastActivity, static_cast<int64_t> (jam::Time::currentTimeMillis()));

    if (jam::PropertyConvert::toInt (root.getProperty (Id::mode)) == map::EditorMode::initialBranchName)
    {
        const auto code { key.getKeyCode() };

        if (code == jam::KeyPress::tabKey)
        {
            (inputView.hasKeyboardFocus (true) ? remoteInputView : inputView).grabKeyboardFocus();
            return true;
        }

        if (code == jam::KeyPress::downKey)
        {
            remoteInputView.grabKeyboardFocus();
            return true;
        }

        if (code == jam::KeyPress::upKey)
        {
            inputView.grabKeyboardFocus();
            return true;
        }
    }

    return jam::TerminalView::keyPressed (key);
}

void TITView::fileChanged (const jam::File& file, jam::File::Watcher::Event event)
{
    if (file.hasFileExtension (Extensions::md))
    {
        auto* config { ConfigModel::getInstance() };
        EXPECT (config != nullptr);

        if (config != nullptr)
            config->loadFromPath();
        jam::TerminalView::fileChanged (file, event);
    }
}

jam::CommandTarget* TITView::getNextCommandTarget()
{
    return findParentComponentOfClass<jam::CommandTarget>();
}

jam::Array<jam::CommandID> TITView::getAllCommands() const
{
    jam::Array<jam::CommandID> commands;
    jam::CommandManager::addCommands (commands, *commandIds);
    return commands;
}

jam::CommandInfo TITView::getCommandInfo (jam::CommandID commandID) const
{
    jam::CommandInfo result { commandID };
    jam::CommandManager::setInfo (result, commandIds->get (commandID).toString());
    result.setActive (static_cast<TITProcessor&> (processor).isCommandActive (commandID));
    return result;
}

bool TITView::perform (const InvocationInfo& info)
{
    auto& titProcessor { static_cast<TITProcessor&> (processor) };

    if (isSubmitCommand (info.commandID))
    {
        const auto text { inputView.getText() };
        titProcessor.performInput (info.commandID, text);
    }
    else
    {
        titProcessor.perform (info.commandID);
    }

    return true;
}

void TITView::showMessageBox()
{
    const auto confirmation { getProperties().getChildWithName (jam::Identifier::toType (Id::confirmation)) };

    if (confirmation.isValid())
    {
        const auto title { jam::PropertyConvert::toString (confirmation.getProperty (Id::title)) };
        const auto description { jam::PropertyConvert::toString (confirmation.getProperty (Id::description)) };
        const auto yes { jam::PropertyConvert::toString (confirmation.getProperty (Id::yes)) };
        const auto no { jam::PropertyConvert::toString (confirmation.getProperty (Id::no)) };
        auto onFinished { [this] (int result)
        {
            static_cast<TITProcessor&> (processor).modalStateFinished (result);
            grabKeyboardFocus();
        } };

        if (confirmation.hasProperty (Id::cancel))
        {
            const auto cancel { jam::PropertyConvert::toString (confirmation.getProperty (Id::cancel)) };
            messageBox = jam::MessageBox::showScopedYesNoCancelBox (title,
                                                                    description,
                                                                    yes,
                                                                    no,
                                                                    cancel,
                                                                    *this,
                                                                    std::move (onFinished));
        }
        else if (confirmation.hasProperty (Id::no))
        {
            messageBox = jam::MessageBox::showScopedYesNoBox (title,
                                                              description,
                                                              yes,
                                                              no,
                                                              *this,
                                                              std::move (onFinished));
        }
        else
        {
            messageBox = jam::MessageBox::showScopedAlert (title,
                                                           description,
                                                           yes,
                                                           *this,
                                                           std::move (onFinished));
        }
    }
}

bool TITView::isSpaceAvailable() const
{
    return getLocalBounds().contains (jam::Rectangle<int> { getStyle().getMetric<int> (Id::minColumns),
                                                             getStyle().getMetric<int> (Id::minRows) });
}

void TITView::registerEvents()
{
    events.add (Id::operation, [this] (const jam::Identifier&, jam::Properties& tree)
    {
        if (tree.hasType (jam::Identifier::toType (Id::git)))
        {
            setHeaderRowsVisible (jam::PropertyConvert::toInt (tree.getProperty (Id::operation)) != map::Operation::notRepo);
            resized();
        }
    });

    events.add (Id::mode, [this] (const jam::Identifier&, jam::Properties&)
    {
        auto root { getProperties() };
        const auto mode { jam::PropertyConvert::toInt (root.getProperty (Id::mode)) };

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
            const auto command { static_cast<jam::CommandID> (jam::PropertyConvert::toInt (root.getProperty (Id::command))) };
            const auto label { mode == map::EditorMode::remoteUrl and command == map::CommandId::switchRemote
                                   ? text::Repository::newRemoteUrl
                                   : inputLabels.at (mode) };

            inputView.setTopLeftLabel (label);
            inputView.setDocument (jam::PropertyConvert::toString (root.getProperty (Id::text)),
                                   isSingleLineInputMode (mode) ? map::EditorMode::prompt : map::EditorMode::insert);

            if (mode == map::EditorMode::initialBranchName)
            {
                remoteInputView.setTopLeftLabel (text::Repository::remoteUrlOptional);
                remoteInputView.setDocument (jam::PropertyConvert::toString (root.getProperty (Id::remoteUrl)), map::EditorMode::prompt);
            }

            resized();
        }
        else
        {
            if (mode == map::EditorMode::history or mode == map::EditorMode::branchPicker)
                root.setProperty (Id::focusedPane, static_cast<int> (map::Pane::records));
            else if (mode == map::EditorMode::conflictResolve)
                root.setProperty (Id::focusedPane, static_cast<int> (map::ConflictPane::oursFiles));

            setActiveView();
        }
    });
}

void TITView::setHeaderRowsVisible (bool shouldBeVisible)
{
    if (auto* header { panel != nullptr ? panel->getTargetComponent()->findChildWithID (jam::Identifier::toType (Id::header).toString()) : nullptr })
    {
        for (const auto& rowId : { Id::workingTreeDescription, Id::timeline, Id::timelineDescription })
        {
            if (auto* row { header->findChildWithID (jam::Identifier::toType (rowId).toString()) })
                row->setVisible (shouldBeVisible);
        }
    }
}

void TITView::setActiveView()
{
    const auto visible { isSpaceAvailable() };
    const auto mode { jam::PropertyConvert::toInt (getProperties().getProperty (Id::mode)) };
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
        const std::array<std::pair<bool, jam::Component*>, 7> focusTargets { {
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

bool TITView::isSubmitCommand (jam::CommandID commandId) noexcept
{
    static const jam::HashMap<jam::CommandID, bool> submitCommands {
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

void TITView::propertyChanged (jam::Properties& tree, const jam::Identifier& property)
{
    if (events.contains (property))
        events.get (property, tree);
}
