#include "ViewerPane.h"
#include "TITModel.h"

ViewerPane::ViewerPane (jam::Properties parentState, jam::UUID uuid,
                        jam::TerminalProcessor::Getters& patchGetters, jam::Registry::Events& patchEvents)
    : jam::PaneComponent (parentState, jam::Identifier::toType (Id::history), uuid)
    , consoleView (parentState.getRoot().getChildWithName (jam::Identifier::toType (Id::patch)), patchGetters, patchEvents)
{
    setWantsKeyboardFocus (true);
    consoleView.setMode (map::EditorMode::reader);
    splitEditor.setDefaultMode (map::EditorMode::reader);
    splitEditor.setMode (map::EditorMode::reader);
    addAndMakeVisible (consoleView);
    addChildComponent (splitEditor);
    registerEvents();
    getProperties().getRoot().addListener (this);
}

ViewerPane::~ViewerPane()
{
    getProperties().getRoot().removeListener (this);
}

void ViewerPane::paint (jam::Graphics& g)
{
    jam::PaneComponent::paint (g);

    const auto root { getProperties().getRoot() };
    auto inner { getContentBounds() };
    const auto file { TITModel::getActiveFile (root) };
    const auto oldPath { file.isValid() ? jam::PropertyConvert::toString (file.getProperty (Id::oldPath)) : jam::String {} };

    if (oldPath.isNotEmpty() and inner.getHeight() > 1)
    {
        const auto renameBanner { inner.removeFromTop (1) };

        g.setColour (findColour (map::ColourId::paneComponentFocusedOutlineColourId));
        g.drawText (oldPath + text::Reading::renamedArrow + jam::PropertyConvert::toString (file.getProperty (Id::id)),
                    renameBanner.toFloat(), jam::Justification::centredLeft, true);
    }

    paintMetadataStub (g, root, inner);
}

void ViewerPane::paintMetadataStub (jam::Graphics& g, const jam::Properties& root, jam::Rectangle<int> inner) const
{
    const auto stub { root.getChildWithName (jam::Identifier::toType (Id::metadataStub)) };
    const auto& style { getStyle() };
    const auto cardHeight { style.getMetric<int> (Id::metadataCardHeight) };

    if (jam::PropertyConvert::toBool (stub.getProperty (Id::isActive, false)) and inner.getHeight() >= cardHeight)
    {
        const auto cardWidth { std::min (inner.getWidth(), style.getMetric<int> (Id::menuWidth)) };
        const auto card { inner.withSizeKeepingCentre (cardWidth, cardHeight) };

        g.setColour (findColour (map::ColourId::alertWindowBackgroundColourId));
        g.fillRect (card);
        g.setColour (findColour (map::ColourId::paneComponentFocusedOutlineColourId));
        g.drawRect (card);

        auto textArea { card.reduced (style.getMetric<int> (Id::metadataCardPaddingHorizontal), style.getMetric<int> (Id::metadataCardPaddingVertical)) };

        g.setColour (findColour (map::ColourId::markdownTableHeaderColourId));
        g.drawText (jam::PropertyConvert::toString (stub.getProperty (Id::badge)), textArea.removeFromTop (1).toFloat(), jam::Justification::centred, true);
        g.setColour (findColour (map::ColourId::popupMenuTextColourId));
        g.drawText (jam::PropertyConvert::toString (stub.getProperty (Id::path)), textArea.removeFromTop (1).toFloat(), jam::Justification::centred, true);
        g.setColour (findColour (map::ColourId::paneComponentOutlineColourId));
        g.drawText (jam::PropertyConvert::toString (stub.getProperty (Id::fileType)) + text::Reading::metadataSeparator + jam::PropertyConvert::toString (stub.getProperty (Id::sizeInfo)),
                    textArea.removeFromTop (1).toFloat(), jam::Justification::centred, true);
    }
}

void ViewerPane::resized()
{
    jam::PaneComponent::resized();

    auto root { getProperties().getRoot() };
    auto inner { getContentBounds() };
    const auto file { TITModel::getActiveFile (root) };

    if (file.isValid() and jam::PropertyConvert::toString (file.getProperty (Id::oldPath)).isNotEmpty() and inner.getHeight() > 1)
        inner.removeFromTop (1);

    consoleView.setBounds (inner);
    splitEditor.setBounds (inner);

    if (jam::PropertyConvert::toInt (root.getProperty (Id::viewerWidth, 0)) != inner.getWidth())
        root.setProperty (Id::viewerWidth, inner.getWidth());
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
        auto root { getProperties().getRoot() };
        const auto commit { TITModel::getActiveCommit (root) };

        if (commit.isValid())
            root.setProperty (Id::clipboardText, jam::PropertyConvert::toString (commit.getProperty (Id::shortHash)));
    }
}

void ViewerPane::registerEvents()
{
    static constexpr int forwardDirection { 1 };
    static constexpr int backwardDirection { -1 };

    navigation.add (map::CommandId::historyNextHunk, [this] (int) { jumpToPattern (text::Reading::diffHunkMarker, forwardDirection); });
    navigation.add (map::CommandId::historyPrevHunk, [this] (int) { jumpToPattern (text::Reading::diffHunkMarker, backwardDirection); });
    navigation.add (map::CommandId::historyNextMatch, [this] (int) { jumpToPattern (jam::PropertyConvert::toString (getProperties().getRoot().getProperty (Id::filterText)), forwardDirection); });
    navigation.add (map::CommandId::historyPrevMatch, [this] (int) { jumpToPattern (jam::PropertyConvert::toString (getProperties().getRoot().getProperty (Id::filterText)), backwardDirection); });

    events.add (Id::isActive, [this] (const jam::Identifier&, jam::Properties&) { setEditors(); });

    events.add (Id::splitPreviewText, [this] (const jam::Identifier&, jam::Properties& tree)
    {
        const auto text { jam::PropertyConvert::toString (tree.getProperty (Id::splitPreviewText)) };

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

    events.add (Id::navigationSeq, [this] (const jam::Identifier&, jam::Properties& tree)
    {
        if (jam::PropertyConvert::toInt (tree.getProperty (Id::focusedPane)) == map::Pane::text)
        {
            const auto cmd { jam::PropertyConvert::toInt (tree.getProperty (Id::navigationCommand, 0)) };

            if (navigation.contains (cmd))
                navigation.get (cmd);
        }
    });
}

void ViewerPane::propertyChanged (jam::Properties& tree, const jam::Identifier& property)
{
    if (events.contains (property))
        events.get (property, tree);
}

void ViewerPane::setEditors()
{
    const auto root { getProperties().getRoot() };
    const auto isStub { jam::PropertyConvert::toBool (root.getChildWithName (jam::Identifier::toType (Id::metadataStub)).getProperty (Id::isActive, false)) };
    const auto hasSplit { jam::PropertyConvert::toString (root.getProperty (Id::splitPreviewText)).isNotEmpty() };

    consoleView.setVisible (not isStub and not hasSplit);
    splitEditor.setVisible (not isStub and hasSplit);
    repaint();
}

void ViewerPane::jumpToPattern (std::string_view needle, int direction)
{
    if (not needle.empty())
    {
        const auto lines { jam::Strings::fromLines (jam::PropertyConvert::toString (getProperties().getRoot().getProperty (Id::splitPreviewText))) };

        if (lines.size() > 0)
        {
            auto* viewed { splitEditor.getViewedComponent() };
            auto* viewport { viewed != nullptr ? viewed->findParentComponentOfClass<jam::Viewport>() : nullptr };
            const int currentRow { viewport != nullptr ? viewport->getViewPositionY() : 0 };
            const auto step { direction > 0 ? 1 : -1 };
            const auto total { lines.size() };

            for (int offset { 1 }; offset <= total; ++offset)
            {
                const auto candidate { ((currentRow + offset * step) % total + total) % total };

                if (lines.at (candidate).containsIgnoreCase (needle))
                {
                    if (viewport != nullptr)
                        viewport->setViewPosition (viewport->getViewPositionX(), candidate);
                    break;
                }
            }
        }
    }
}
