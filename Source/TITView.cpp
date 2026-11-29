#include "TITView.h"

TITView::TITView (TITProcessor& processorToUse)
    : jam::TerminalView (processorToUse, std::make_unique<TITStyle> (processorToUse.getModel().state))
{
    jam::Registry::Registration registration;
    registration.components = [] (jam::Registry& r)
    {
        r.registerComponent<juce::Label> (Id::label);
        r.registerComponent<Spinner> (Id::spinner);
        r.registerComponent<Separator> (Id::separator);
        r.registerComponent<MenuView> (Id::menu);
        r.registerComponent<BannerView> (Id::banner);
    };

    initialiseRegistry (registration);
    registerEvents();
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
    setRepoRows (static_cast<int> (git.getProperty (Id::operation)) != map::Operation::notRepo);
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
    {
        editor->setVisible (visible);
        editor->setBounds (area.reduced (0, 1));
    }

    repaint();
}

bool TITView::keyPressed (const juce::KeyPress& key)
{
    state.setProperty (Id::lastActivity, juce::Time::currentTimeMillis(), nullptr);

    if (auto* menu { editor != nullptr ? editor->findChildWithID (Id::menu.toString()) : nullptr };
        menu != nullptr and menu->keyPressed (key))
        return true;

    if (key.getTextCharacter() == '/')
    {
        state.setProperty (Id::mode, static_cast<int> (map::EditorMode::menuConfig), nullptr);
        return true;
    }

    if (key == juce::KeyPress::escapeKey)
    {
        const auto mode { static_cast<int> (state.getProperty (Id::mode)) };

        if (mode == map::EditorMode::menuPreferences)
            state.setProperty (Id::mode, static_cast<int> (map::EditorMode::menuConfig), nullptr);
        else if (mode == map::EditorMode::menuConfig or mode == map::EditorMode::menuInitializeLocation or mode == map::EditorMode::menuCloneLocation)
            state.setProperty (Id::mode, static_cast<int> (map::EditorMode::startup), nullptr);

        return true;
    }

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
            setRepoRows (static_cast<int> (tree.getProperty (Id::operation)) != map::Operation::notRepo);
            resized();
        }
    });
}

void TITView::setRepoRows (bool isRepo)
{
    if (auto* header { panel != nullptr ? panel->findChildWithID (jam::Format::toType (Id::header).toString()) : nullptr })
    {
        for (const auto& rowId : { Id::workingTreeDescription, Id::timeline, Id::timelineDescription })
        {
            if (auto* row { header->findChildWithID (jam::Format::toType (rowId).toString()) })
                row->setVisible (isRepo);
        }
    }
}

void TITView::valueTreePropertyChanged (juce::ValueTree& tree, const juce::Identifier& property)
{
    if (events.contains (property))
        events.get (property, tree);
}