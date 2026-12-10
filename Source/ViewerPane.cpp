#include "ViewerPane.h"

ViewerPane::ViewerPane (jam::Model& modelToUse, juce::ValueTree parentState, jam::UUID uuid,
                        jam::TerminalProcessor::Getters& patchGetters, jam::Registry::Events& patchEvents)
    : jam::PaneComponent (modelToUse, parentState, jam::Identifier::toType (Id::history), uuid)
    , consoleView (modelToUse.state.getChildWithName (jam::Identifier::toType (Id::patch).toJuceIdentifier()), patchGetters, patchEvents)
{
    setWantsKeyboardFocus (true);
    consoleView.setMode (map::EditorMode::reader);
    splitEditor.setDefaultMode (map::EditorMode::reader);
    splitEditor.setMode (map::EditorMode::reader);
    addAndMakeVisible (consoleView);
    addChildComponent (splitEditor);
    registerEvents();
    model.state.addListener (this);
}

ViewerPane::~ViewerPane()
{
    model.state.removeListener (this);
}

void ViewerPane::paint (jam::Graphics& g)
{
    jam::PaneComponent::paint (g);

    auto inner { getContentBounds() };
    const auto file { TITModel::getActiveFile (model.state) };
    const jam::String oldPath { file.isValid() ? file.getProperty (Id::oldPath.toJuceIdentifier()).toString() : juce::String {} };

    if (oldPath.isNotEmpty() and inner.getHeight() > 1)
    {
        const auto renameBanner { inner.removeFromTop (1) };

        g.setColour (findColour (map::ColourId::paneComponentFocusedOutlineColourId));
        g.drawText (oldPath + text::Reading::renamedArrow + jam::String { file.getProperty (Id::id.toJuceIdentifier()).toString() },
                    renameBanner.toFloat(), juce::Justification::centredLeft, true);
    }

    const auto stub { model.state.getChildWithName (jam::Identifier::toType (Id::metadataStub).toJuceIdentifier()) };
    const auto& style { getStyle() };
    const auto cardHeight { style.getMetric<int> (Id::metadataCardHeight) };

    if (static_cast<bool> (stub.getProperty (Id::isActive.toJuceIdentifier(), false)) and inner.getHeight() >= cardHeight)
    {
        const auto cardWidth { jam::Math::min (inner.getWidth(), style.getMetric<int> (Id::menuWidth)) };
        const auto card { inner.withSizeKeepingCentre (cardWidth, cardHeight) };

        g.setColour (findColour (map::ColourId::alertWindowBackgroundColourId));
        g.fillRect (card);
        g.setColour (findColour (map::ColourId::paneComponentFocusedOutlineColourId));
        g.drawRect (card);

        auto textArea { card.reduced (style.getMetric<int> (Id::metadataCardPaddingHorizontal), style.getMetric<int> (Id::metadataCardPaddingVertical)) };

        g.setColour (findColour (map::ColourId::markdownTableHeaderColourId));
        g.drawText (jam::String { stub.getProperty (Id::badge.toJuceIdentifier()).toString() }, textArea.removeFromTop (1).toFloat(), juce::Justification::centred, true);
        g.setColour (findColour (map::ColourId::popupMenuTextColourId));
        g.drawText (jam::String { stub.getProperty (Id::path.toJuceIdentifier()).toString() }, textArea.removeFromTop (1).toFloat(), juce::Justification::centred, true);
        g.setColour (findColour (map::ColourId::paneComponentOutlineColourId));
        g.drawText (jam::String { stub.getProperty (Id::fileType.toJuceIdentifier()).toString() } + "  " + jam::String { stub.getProperty (Id::sizeInfo.toJuceIdentifier()).toString() },
                    textArea.removeFromTop (1).toFloat(), juce::Justification::centred, true);
    }
}

void ViewerPane::resized()
{
    jam::PaneComponent::resized();

    auto inner { getContentBounds() };
    const auto file { TITModel::getActiveFile (model.state) };

    if (file.isValid() and file.getProperty (Id::oldPath.toJuceIdentifier()).toString().isNotEmpty() and inner.getHeight() > 1)
        inner.removeFromTop (1);

    consoleView.setBounds (inner);
    splitEditor.setBounds (inner);

    if (static_cast<int> (model.state.getProperty (Id::viewerWidth.toJuceIdentifier(), 0)) != inner.getWidth())
        model.state.setProperty (Id::viewerWidth.toJuceIdentifier(), inner.getWidth(), nullptr);
}

void ViewerPane::focusGained (jam::Component::FocusChangeType cause)
{
    jam::PaneComponent::focusGained (cause);

    if (splitEditor.isVisible())
        splitEditor.grabKeyboardFocus();
    else if (consoleView.isVisible())
        consoleView.grabKeyboardFocus();
}

void ViewerPane::mouseDown (const jam::MouseEvent& event)
{
    jam::PaneComponent::mouseDown (event);

    if (event.y < getContentBounds().getY() and event.mods.isLeftButtonDown())
    {
        const auto commit { TITModel::getActiveCommit (model.state) };

        if (commit.isValid())
            model.state.setProperty (Id::clipboardText.toJuceIdentifier(), commit.getProperty (Id::shortHash.toJuceIdentifier()).toString(), nullptr);
    }
}

void ViewerPane::registerEvents()
{
    navigation.add (map::CommandId::historyNextHunk, [this] (int) { jumpToPattern ("@@", 1); });
    navigation.add (map::CommandId::historyPrevHunk, [this] (int) { jumpToPattern ("@@", -1); });
    navigation.add (map::CommandId::historyNextMatch, [this] (int) { jumpToPattern (jam::String { model.state.getProperty (Id::filterText.toJuceIdentifier()).toString() }, 1); });
    navigation.add (map::CommandId::historyPrevMatch, [this] (int) { jumpToPattern (jam::String { model.state.getProperty (Id::filterText.toJuceIdentifier()).toString() }, -1); });

    events.add (Id::isActive, [this] (const jam::Identifier&, juce::ValueTree&) { setEditors(); });

    events.add (Id::splitPreviewText, [this] (const jam::Identifier&, juce::ValueTree&)
    {
        const jam::String text { model.state.getProperty (Id::splitPreviewText.toJuceIdentifier()).toString() };

        if (text.isNotEmpty())
        {
            auto document { std::make_unique<jam::AnsiDocument>() };

            document->addLines (text.data(), text.length());
            jam::Array<std::unique_ptr<jam::Document>> documents;
            documents.add (std::move (document));
            splitEditor.setDocuments (std::move (documents));
            splitEditor.setDefaultMode (map::EditorMode::reader);
            splitEditor.setMode (map::EditorMode::reader);
        }
        setEditors();
    });

    events.add (Id::navigationSeq, [this] (const jam::Identifier&, juce::ValueTree&)
    {
        if (static_cast<int> (model.state.getProperty (Id::focusedPane.toJuceIdentifier())) == map::Pane::text)
        {
            const auto cmd { static_cast<int> (model.state.getProperty (Id::navigationCommand.toJuceIdentifier(), 0)) };

            if (navigation.contains (cmd))
                navigation.get (cmd);
        }
    });
}

void ViewerPane::valueTreePropertyChanged (juce::ValueTree& tree, const juce::Identifier& property)
{
    if (const jam::Identifier changedProperty { property }; events.contains (changedProperty))
        events.get (changedProperty, tree);
}

void ViewerPane::setEditors()
{
    const auto isStub { static_cast<bool> (model.state.getChildWithName (jam::Identifier::toType (Id::metadataStub).toJuceIdentifier()).getProperty (Id::isActive.toJuceIdentifier(), false)) };
    const auto hasSplit { model.state.getProperty (Id::splitPreviewText.toJuceIdentifier()).toString().isNotEmpty() };

    consoleView.setVisible (not isStub and not hasSplit);
    splitEditor.setVisible (not isStub and hasSplit);
    repaint();
}

void ViewerPane::jumpToPattern (std::string_view needle, int direction)
{
    if (not needle.empty())
    {
        const auto lines { jam::Strings::fromLines (jam::String { model.state.getProperty (Id::splitPreviewText.toJuceIdentifier()).toString() }) };

        if (lines.size() > 0)
        {
            const auto step { direction > 0 ? 1 : -1 };
            const auto total { lines.size() };

            for (int offset { 1 }; offset <= total; ++offset)
            {
                const auto candidate { (offset * step + total) % total };

                if (lines.at (candidate).containsIgnoreCase (needle))
                {
                    if (auto* viewed { splitEditor.getViewedComponent() }; viewed != nullptr)
                        if (auto* viewport { viewed->findParentComponentOfClass<jam::Viewport>() }; viewport != nullptr)
                            viewport->setViewPosition (viewport->getViewPositionX(), candidate);
                    break;
                }
            }
        }
    }
}
