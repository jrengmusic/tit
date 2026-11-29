#include "TITView.h"

TITView::TITView (TITProcessor& processorToUse)
    : jam::TerminalView (processorToUse, std::make_unique<TITStyle> (processorToUse.getModel().state))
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
    watchDirectory (TITModel::getConfigFile ({}));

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

    if (editor != nullptr)
    if (editor != nullptr)
    {
        static constexpr int editorVerticalPadding { 1 };
        editor->setVisible (visible);
        editor->setBounds (area.reduced (0, editorVerticalPadding));
    }
}

void TITView::focusGained (FocusChangeType)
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
    return jam::TerminalView::keyPressed (key);
}

void TITView::fileChanged (const juce::File& file, jam::File::Watcher::Event event)
{
    if (file.hasFileExtension (Extensions::md))
    {
        TITModel::getInstance()->loadFromPath();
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
    static_cast<TITProcessor&> (processor).perform (info.commandID);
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
        else
        {
            messageBox = jam::MessageBox::showScopedYesNoBox (jam::Strings::getView (title),
                                                              jam::Strings::getView (description),
                                                              jam::Strings::getView (yes),
                                                              jam::Strings::getView (no),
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
        if (static_cast<int> (state.getProperty (Id::mode)) == map::EditorMode::confirmation)
            showMessageBox();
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

void TITView::valueTreePropertyChanged (juce::ValueTree& tree, const juce::Identifier& property)
{
    if (events.contains (property))
        events.get (property, tree);
}
