#include "TITStyle.h"
#include "TITModel.h"

static int getOperationColourId (const juce::ValueTree& git)
{
    static constexpr std::array colourIds {
        map::ColourId::headerViewNotRepoColourId, map::ColourId::headerViewReadyColourId, map::ColourId::headerViewMergingColourId,
        map::ColourId::headerViewConflictedColourId, map::ColourId::headerViewRebasingColourId, map::ColourId::headerViewTimeTravelColourId,
        map::ColourId::headerViewDirtyOperationColourId, map::ColourId::headerViewReadyColourId, map::ColourId::headerViewTimeTravelColourId
    };

    return colourIds.at (static_cast<size_t> (static_cast<int> (git.getProperty (Id::operation.toJuceIdentifier()))));
}

static int getTimelineColourId (const juce::ValueTree& git)
{
    static constexpr std::array colourIds {
        map::ColourId::headerViewDimmedColourId, map::ColourId::headerViewInSyncColourId, map::ColourId::headerViewAheadColourId,
        map::ColourId::headerViewBehindColourId, map::ColourId::headerViewBehindColourId
    };

    if (static_cast<int> (git.getProperty (Id::operation.toJuceIdentifier())) == map::Operation::timeTraveling)
        return map::ColourId::headerViewWarningColourId;

    return colourIds.at (static_cast<size_t> (static_cast<int> (git.getProperty (Id::timeline.toJuceIdentifier()))));
}

static int getHeaderColourId (const juce::ValueTree& git, const jam::Identifier& rowType, bool isRight)
{
    static const auto headerColours ([]
    {
        jam::Function::Map<jam::Identifier, jam::Function::pointerCapacity, int (const juce::ValueTree&, bool)> map;

        map.add (jam::Identifier::toType (Id::directory), [] (const jam::Identifier&, const juce::ValueTree& g, bool right)
        {
            return right ? getOperationColourId (g) : static_cast<int> (map::ColourId::headerViewLabelColourId);
        });

        map.add (jam::Identifier::toType (Id::remote), [] (const jam::Identifier&, const juce::ValueTree& g, bool right)
        {
            if (right)
                return static_cast<int> (static_cast<bool> (g.getProperty (Id::isTitTimeTravel.toJuceIdentifier()))
                                             ? map::ColourId::headerViewWarningColourId
                                             : map::ColourId::headerViewAccentColourId);

            return static_cast<int> (g.getProperty (Id::remoteUrl.toJuceIdentifier()).toString().isNotEmpty()
                                         ? map::ColourId::headerViewAccentColourId
                                         : map::ColourId::headerViewDimmedColourId);
        });

        map.add (jam::Identifier::toType (Id::workingTree), [] (const jam::Identifier&, const juce::ValueTree& g, bool right)
        {
            const auto isRepo { static_cast<int> (g.getProperty (Id::operation.toJuceIdentifier())) != map::Operation::notRepo };
            const auto isDirty { static_cast<int> (g.getProperty (Id::workingTree.toJuceIdentifier())) == map::WorkingTree::dirty };
            const auto isLfsWarning { static_cast<bool> (g.getProperty (Id::isUsingLfs.toJuceIdentifier())) and not static_cast<bool> (g.getProperty (Id::isLfsReady.toJuceIdentifier())) };

            if (right)
                return static_cast<int> (isRepo and isLfsWarning ? map::ColourId::headerViewWarningColourId
                                                                 : map::ColourId::headerViewDimmedColourId);

            return static_cast<int> (not isRepo ? map::ColourId::headerViewTextColourId
                                                : (isDirty ? map::ColourId::headerViewDirtyColourId : map::ColourId::headerViewCleanColourId));
        });

        map.add (jam::Identifier::toType (Id::timeline), [] (const jam::Identifier&, const juce::ValueTree& g, bool right)
        {
            return right ? static_cast<int> (map::ColourId::headerViewDimmedColourId) : getTimelineColourId (g);
        });

        auto description = [] (const jam::Identifier&, const juce::ValueTree&, bool right)
        {
            return static_cast<int> (right ? map::ColourId::headerViewDimmedColourId : map::ColourId::headerViewTextColourId);
        };

        map.add (jam::Identifier::toType (Id::workingTreeDescription), description);
        map.add (jam::Identifier::toType (Id::timelineDescription), description);

        map.add (jam::Identifier::toType (Id::footer), [] (const jam::Identifier&, const juce::ValueTree&, bool)
        {
            return static_cast<int> (map::ColourId::footerViewTextColourId);
        });

        return map;
    }());

    return headerColours.contains (rowType) ? headerColours.get (rowType, git, isRight) : static_cast<int> (map::ColourId::labelTextColourId);
}

static void drawLabel (const jam::StyleSheet& style, jam::Graphics& g, const jam::Label& label)
{
    const auto* row { label.getParentComponent() };
    const auto rowType { row != nullptr ? jam::Identifier { row->getComponentID() } : jam::Identifier {} };
    const bool isFooter { rowType == jam::Identifier::toType (Id::footer) };

    g.fillAll (label.findColour (isFooter ? map::ColourId::footerViewBackgroundColourId : map::ColourId::labelBackgroundColourId));

    if (not label.isBeingEdited())
    {
        if (isFooter and label.getText().contains (Chars::boxVertical))
        {
            jam::StyleTerminal::drawShortcutFooter (style, g, label);
        }
        else
        {
            const auto git { TITModel::getInstance()->state.getChildWithName (jam::Identifier::toType (Id::git).toJuceIdentifier()) };
            const bool isRight { jam::Identifier { label.getComponentID() } == Id::right };

            jam::StyleTerminal::drawLabelText (style, g, label, label.findColour (getHeaderColourId (git, rowType, isRight)));
        }
    }
}

void TITStyle::registerStyle (jam::StyleSheet& style)
{
    style.registerPainter (Id::label, [] (const jam::Identifier&, const jam::StyleSheet& target, jam::Graphics& g, const jam::Label& label) { drawLabel (target, g, label); });
}

void TITStyle::drawBracketedShortcut (const jam::StyleSheet& style,
                                      jam::Graphics& g,
                                      juce::Rectangle<int> area,
                                      std::string_view text,
                                      juce::Colour bracketColour,
                                      juce::Colour textColour)
{
    const auto colon { text.find (static_cast<char> (Chars::colon)) };
    const auto closeBracket { text.find (static_cast<char> (Chars::closeBracket)) };
    const auto keyEnd { colon != std::string_view::npos and colon > 1 ? colon : closeBracket };

    if (keyEnd != std::string_view::npos and keyEnd > 1 and text.front() == static_cast<char> (Chars::openBracket))
    {
        const auto cellWidth { style.getMonoMetrics().cellWidth };
        const auto openWidth { jam::Math::min (area.getWidth(), jam::toInt (cellWidth)) };
        const auto key { text.substr (1, keyEnd - 1) };
        const auto keyWidth { jam::Math::min (area.getWidth() - openWidth, jam::toInt (static_cast<float> (jam::AttributedChar::getWidth (key)) * cellWidth)) };

        g.setFont (style.getMonoFont());
        g.setColour (bracketColour);
        g.drawText (text.substr (0, 1), area.removeFromLeft (openWidth), juce::Justification::centredLeft);

        g.setFont (style.getMonoBoldFont());
        g.setColour (style.findColour (map::ColourId::popupMenuShortcutTextColourId));
        g.drawText (key, area.removeFromLeft (keyWidth), juce::Justification::centredLeft);

        g.setFont (style.getMonoFont());
        g.setColour (textColour);
        g.drawText (text.substr (keyEnd), area.toFloat(), juce::Justification::centredLeft, true);
    }
    else
    {
        g.setFont (style.getMonoFont());
        g.setColour (textColour);
        g.drawText (text, area.toFloat(), juce::Justification::centredLeft, true);
    }
}

void TITStyle::drawListRow (const jam::StyleSheet& style,
                            jam::Graphics& g,
                            juce::Rectangle<int> area,
                            std::string_view text,
                            std::string_view rightText,
                            int rightColourId,
                            bool isSelected,
                            bool isBold)
{
    const auto rightMargin { style.getMetric<int> (Id::listRowMarginRight) };
    const auto rightPadding { style.getMetric<int> (Id::listRowPaddingRight) };
    const auto rightWidth { jam::AttributedChar::getWidth (rightText) };

    if (isSelected)
    {
        g.setColour (style.findColour (map::ColourId::popupMenuHighlightedBackgroundColourId));
        g.fillRect (area);
    }

    if (not rightText.empty() and area.getWidth() > rightWidth + rightMargin)
    {
        g.setFont (style.getMonoFont());
        g.setColour (style.findColour (isSelected ? static_cast<int> (map::ColourId::popupMenuHighlightedTextColourId) : rightColourId));
        g.drawText (rightText, area.removeFromRight (rightWidth + rightPadding), juce::Justification::centredRight);
    }

    g.setFont (isBold ? style.getMonoBoldFont() : style.getMonoFont());
    g.setColour (style.findColour (isSelected ? map::ColourId::popupMenuHighlightedTextColourId
                                              : map::ColourId::popupMenuTextColourId));
    g.drawText (text, area.toFloat(), juce::Justification::centredLeft, true);
}

void TITStyle::drawCommitRow (const jam::StyleSheet& style,
                              jam::Graphics& g,
                              juce::Rectangle<int> area,
                              std::string_view prefix,
                              int prefixWidth,
                              int prefixColourId,
                              std::string_view sha,
                              int shaWidth,
                              std::string_view subject,
                              std::string_view rightText,
                              bool isSelected)
{
    const auto rightMargin { style.getMetric<int> (Id::commitRowMarginRight) };
    const auto rightPadding { style.getMetric<int> (Id::listRowPaddingRight) };
    const auto rightWidth { jam::AttributedChar::getWidth (rightText) };

    if (isSelected)
    {
        g.setColour (style.findColour (map::ColourId::popupMenuHighlightedBackgroundColourId));
        g.fillRect (area);
    }

    if (prefixWidth > 0)
    {
        g.setFont (style.getMonoBoldFont());
        g.setColour (style.findColour (isSelected ? static_cast<int> (map::ColourId::popupMenuHighlightedTextColourId) : prefixColourId));
        g.drawText (prefix, area.removeFromLeft (jam::Math::min (prefixWidth, area.getWidth())), juce::Justification::centredLeft);
    }

    g.setFont (style.getMonoBoldFont());
    g.setColour (style.findColour (isSelected ? static_cast<int> (map::ColourId::popupMenuHighlightedTextColourId)
                                              : static_cast<int> (map::TerminalColourId::consoleHashColourId)));
    g.drawText (sha, area.removeFromLeft (jam::Math::min (shaWidth, area.getWidth())), juce::Justification::centredLeft);

    g.setFont (style.getMonoFont());

    if (not rightText.empty() and area.getWidth() > rightWidth + rightMargin)
    {
        g.setColour (style.findColour (isSelected ? map::ColourId::popupMenuHighlightedTextColourId
                                                  : map::ColourId::paneComponentOutlineColourId));
        g.drawText (rightText, area.removeFromRight (rightWidth + rightPadding), juce::Justification::centredRight);
    }

    g.setColour (style.findColour (isSelected ? map::ColourId::popupMenuHighlightedTextColourId
                                              : map::ColourId::popupMenuTextColourId));
    g.drawText (subject, area.toFloat(), juce::Justification::centredLeft, true);
}

void TITStyle::drawTextLines (const jam::StyleSheet& style,
                              jam::Graphics& g,
                              juce::Rectangle<int> area,
                              const jam::Strings& lines)
{
    const auto rowHeight { style.getMetric<int> (Id::listBoxRowHeight) };

    for (int index { 0 }; index < lines.size() and area.getHeight() >= rowHeight; ++index)
    {
        const bool isTitle { index == 0 };

        g.setFont (isTitle ? style.getMonoBoldFont() : style.getMonoFont());
        g.setColour (style.findColour (isTitle ? map::ColourId::markdownTableHeaderColourId
                                               : map::ColourId::popupMenuTextColourId));
        g.drawText (lines.getView (index), area.removeFromTop (rowHeight).toFloat(), juce::Justification::centredLeft, true);
    }
}

void TITStyle::drawCommitHeader (const jam::StyleSheet& style,
                                 jam::Graphics& g,
                                 juce::Rectangle<int> area,
                                 std::string_view sha,
                                 std::string_view text)
{
    if (not sha.empty())
    {
        g.setFont (style.getMonoBoldFont());
        g.setColour (style.findColour (map::TerminalColourId::consoleHashColourId));
        g.drawText (sha, area.removeFromLeft (jam::Math::min (jam::AttributedChar::getWidth (sha) + 1, area.getWidth())), juce::Justification::centredLeft);
    }

    g.setFont (style.getMonoFont());
    g.setColour (style.findColour (map::ColourId::popupMenuTextColourId));
    g.drawText (text, area.toFloat(), juce::Justification::centredLeft, true);
}

void TITStyle::drawModal (const jam::StyleSheet& style, jam::Graphics& g, juce::Rectangle<int> bounds, std::string_view title)
{
    const auto box { getModalBounds (style, bounds) };
    const auto paddingHorizontal { style.getMetric<int> (Id::modalPaddingHorizontal) };

    g.setColour (style.findColour (map::ColourId::alertWindowBackgroundColourId));
    g.fillRect (box);
    g.setColour (style.findColour (map::ColourId::paneComponentFocusedOutlineColourId));
    g.drawRect (box);

    const auto titleArea { juce::Rectangle<int> { box.getX() + paddingHorizontal, box.getY(), jam::Math::max (0, box.getWidth() - 2 * paddingHorizontal), 1 } };

    g.drawText (title, titleArea.toFloat(), juce::Justification::centred, true);
}

juce::Rectangle<int> TITStyle::getModalBounds (const jam::StyleSheet& style, juce::Rectangle<int> area)
{
    const auto margin { style.getMetric<int> (Id::modalMargin) };
    const auto width { jam::Math::min (style.getMetric<int> (Id::modalMaxWidth), jam::Math::max (1, area.getWidth() - 2 * margin)) };
    const auto height { jam::Math::min (style.getMetric<int> (Id::modalMaxHeight), jam::Math::max (1, area.getHeight() - 2 * margin)) };

    return area.withSizeKeepingCentre (width, height);
}
