#include "ViewerPane.h"

ViewerPane::ViewerPane (jam::Model& modelToUse, juce::ValueTree parentState, jam::UUID uuid,
                        jam::Registry::Getters& patchGetters, jam::Registry::Events& patchEvents)
    : jam::PaneComponent (modelToUse, parentState, jam::Format::toType (Id::history), uuid)
    , consoleView (modelToUse.state.getChildWithName (jam::Format::toType (Id::patch)), patchGetters, patchEvents)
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

void ViewerPane::paint (juce::Graphics& g)
{
    jam::PaneComponent::paint (g);

    auto inner { getContentBounds() };
    const auto file { TITModel::getActiveFile (model.state) };
    const auto oldPath { file.isValid() ? file.getProperty (Id::oldPath).toString() : juce::String {} };

    if (oldPath.isNotEmpty() and inner.getHeight() > 1)
    {
        const auto renameBanner { inner.removeFromTop (1) };

        g.setColour (findColour (map::ColourId::paneComponentFocusedOutlineColourId));
        g.drawText (oldPath + text::Reading::renamedArrow + file.getProperty (Id::id).toString(),
                    renameBanner, juce::Justification::centredLeft, true);
    }

    const auto stub { model.state.getChildWithName (jam::Format::toType (Id::metadataStub)) };
    const auto& style { static_cast<const jam::StyleCustom&> (getLookAndFeel()) };
    const auto cardHeight { style.getMetric (Id::metadataCardHeight) };

    if (static_cast<bool> (stub.getProperty (Id::isActive, false)) and inner.getHeight() >= cardHeight)
    {
        const auto cardWidth { juce::jmin (inner.getWidth(), style.getMetric (Id::menuWidth)) };
        const auto card { inner.withSizeKeepingCentre (cardWidth, cardHeight) };
        g.fillRect (card);
        g.setColour (findColour (map::ColourId::paneComponentFocusedOutlineColourId));
        g.drawRect (card, 1);

        auto textArea { card.reduced (2, 1) };

        g.setColour (findColour (map::ColourId::markdownTableHeaderColourId));
        g.drawText (stub.getProperty (Id::badge).toString(), textArea.removeFromTop (1), juce::Justification::centred, true);
        g.setColour (findColour (map::ColourId::popupMenuTextColourId));
        g.drawText (stub.getProperty (Id::path).toString(), textArea.removeFromTop (1), juce::Justification::centred, true);
        g.setColour (findColour (map::ColourId::paneComponentOutlineColourId));
        g.drawText (stub.getProperty (Id::fileType).toString() + "  " + stub.getProperty (Id::sizeInfo).toString(),
                    textArea.removeFromTop (1), juce::Justification::centred, true);
    }
}

void ViewerPane::resized()
{
    jam::PaneComponent::resized();

    auto inner { getContentBounds() };
    const auto file { TITModel::getActiveFile (model.state) };

    if (file.isValid() and file.getProperty (Id::oldPath).toString().isNotEmpty() and inner.getHeight() > 1)
        inner.removeFromTop (1);

    consoleView.setBounds (inner);
    splitEditor.setBounds (inner);

    if (static_cast<int> (model.state.getProperty (Id::viewerWidth, 0)) != inner.getWidth())
        model.state.setProperty (Id::viewerWidth, inner.getWidth(), nullptr);
}

void ViewerPane::focusGained (juce::Component::FocusChangeType cause)
{
    jam::PaneComponent::focusGained (cause);

    if (splitEditor.isVisible())
        splitEditor.grabKeyboardFocus();
    else if (consoleView.isVisible())
        consoleView.grabKeyboardFocus();
}

void ViewerPane::mouseDown (const juce::MouseEvent& event)
{
    jam::PaneComponent::mouseDown (event);

    if (event.y < getContentBounds().getY() and event.mods.isLeftButtonDown())
    {
        const auto commit { TITModel::getActiveCommit (model.state) };

        if (commit.isValid())
            model.state.setProperty (Id::clipboardText, commit.getProperty (Id::shortHash).toString(), nullptr);
    }
}

void ViewerPane::registerEvents()
{
    navigation.add (map::CommandId::historyNextHunk, [this] (int) { jumpToPattern ("@@", 1); });
    navigation.add (map::CommandId::historyPrevHunk, [this] (int) { jumpToPattern ("@@", -1); });
    navigation.add (map::CommandId::historyNextMatch, [this] (int) { jumpToPattern (model.state.getProperty (Id::filterText).toString(), 1); });
    navigation.add (map::CommandId::historyPrevMatch, [this] (int) { jumpToPattern (model.state.getProperty (Id::filterText).toString(), -1); });

    events.add (Id::isActive, [this] (const juce::Identifier&, juce::ValueTree&) { setEditors(); });

    events.add (Id::splitPreviewText, [this] (const juce::Identifier&, juce::ValueTree&)
    {
        const auto text { model.state.getProperty (Id::splitPreviewText).toString() };

        if (text.isNotEmpty())
        {
            const auto utf8 { text.toStdString() };
            auto document { std::make_unique<jam::AnsiDocument>() };

            document->addLines (utf8.data(), static_cast<int> (utf8.size()));
            jam::Array<std::unique_ptr<jam::Document>> documents;
            documents.add (std::move (document));
            splitEditor.setDocuments (std::move (documents));
            splitEditor.setDefaultMode (map::EditorMode::reader);
            splitEditor.setMode (map::EditorMode::reader);
        }

        setEditors();
    });

    events.add (Id::navigationSeq, [this] (const juce::Identifier&, juce::ValueTree&)
    {
        if (static_cast<int> (model.state.getProperty (Id::focusedPane)) == map::Pane::text)
        {
            const auto cmd { static_cast<int> (model.state.getProperty (Id::navigationCommand, 0)) };

            if (navigation.contains (cmd))
                navigation.get (cmd);
        }
    });
}

void ViewerPane::valueTreePropertyChanged (juce::ValueTree& tree, const juce::Identifier& property)
{
    if (events.contains (property))
        events.get (property, tree);
}

void ViewerPane::setEditors()
{
    const auto isStub { static_cast<bool> (model.state.getChildWithName (jam::Format::toType (Id::metadataStub)).getProperty (Id::isActive, false)) };
    const auto hasSplit { model.state.getProperty (Id::splitPreviewText).toString().isNotEmpty() };

    consoleView.setVisible (not isStub and not hasSplit);
    splitEditor.setVisible (not isStub and hasSplit);
    repaint();
}

void ViewerPane::jumpToPattern (const juce::String& needle, int direction)
{
    if (needle.isNotEmpty())
    {
        const auto lines { juce::StringArray::fromLines (model.state.getProperty (Id::splitPreviewText).toString()) };

        if (lines.size() > 0)
        {
            const auto step { direction > 0 ? 1 : -1 };
            const auto total { lines.size() };

            for (int offset { 1 }; offset <= total; ++offset)
            {
                const auto candidate { (offset * step + total) % total };

                if (lines[candidate].containsIgnoreCase (needle))
                {
                    if (auto* viewed { splitEditor.getViewedComponent() }; viewed != nullptr)
                        if (auto* viewport { viewed->findParentComponentOfClass<juce::Viewport>() }; viewport != nullptr)
                            viewport->setViewPosition (viewport->getViewPositionX(), candidate);
                    break;
                }
            }
        }
    }
}
