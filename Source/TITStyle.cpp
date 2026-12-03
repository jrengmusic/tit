#include "TITStyle.h"

static int getOperationColourId (const juce::ValueTree& git)
{
    static constexpr std::array colourIds {
        map::ColourId::headerViewNotRepoColourId, map::ColourId::headerViewReadyColourId, map::ColourId::headerViewMergingColourId,
        map::ColourId::headerViewConflictedColourId, map::ColourId::headerViewRebasingColourId, map::ColourId::headerViewTimeTravelColourId,
        map::ColourId::headerViewDirtyOperationColourId, map::ColourId::headerViewReadyColourId, map::ColourId::headerViewTimeTravelColourId
    };

    return colourIds.at (static_cast<size_t> (static_cast<int> (git.getProperty (Id::operation))));
}

static int getTimelineColourId (const juce::ValueTree& git)
{
    static constexpr std::array colourIds {
        map::ColourId::headerViewDimmedColourId, map::ColourId::headerViewInSyncColourId, map::ColourId::headerViewAheadColourId,
        map::ColourId::headerViewBehindColourId, map::ColourId::headerViewBehindColourId
    };

    if (static_cast<int> (git.getProperty (Id::operation)) == map::Operation::timeTraveling)
        return map::ColourId::headerViewWarningColourId;

    return colourIds.at (static_cast<size_t> (static_cast<int> (git.getProperty (Id::timeline))));
}

static int getHeaderColourId (const juce::ValueTree& git, const juce::Identifier& rowType, bool isRight)
{
    static const auto headerColours ([]
    {
        jam::Function::Map<juce::Identifier, jam::Function::pointerCapacity, int (const juce::ValueTree&, bool)> map;

        map.add (jam::Format::toType (Id::directory), [] (const juce::Identifier&, const juce::ValueTree& g, bool right)
        {
            return right ? getOperationColourId (g) : static_cast<int> (map::ColourId::headerViewLabelColourId);
        });

        map.add (jam::Format::toType (Id::remote), [] (const juce::Identifier&, const juce::ValueTree& g, bool right)
        {
            if (right)
                return static_cast<int> (static_cast<bool> (g.getProperty (Id::isTitTimeTravel))
                                             ? map::ColourId::headerViewWarningColourId
                                             : map::ColourId::headerViewAccentColourId);

            return static_cast<int> (g.getProperty (Id::remoteUrl).toString().isNotEmpty()
                                         ? map::ColourId::headerViewAccentColourId
                                         : map::ColourId::headerViewDimmedColourId);
        });

        map.add (jam::Format::toType (Id::workingTree), [] (const juce::Identifier&, const juce::ValueTree& g, bool right)
        {
            const auto isRepo { static_cast<int> (g.getProperty (Id::operation)) != map::Operation::notRepo };
            const auto isDirty { static_cast<int> (g.getProperty (Id::workingTree)) == map::WorkingTree::dirty };
            const auto isLfsWarning { static_cast<bool> (g.getProperty (Id::isUsingLfs)) and not static_cast<bool> (g.getProperty (Id::isLfsReady)) };

            if (right)
                return static_cast<int> (isRepo and isLfsWarning ? map::ColourId::headerViewWarningColourId
                                                                 : map::ColourId::headerViewDimmedColourId);

            return static_cast<int> (not isRepo ? map::ColourId::headerViewTextColourId
                                                : (isDirty ? map::ColourId::headerViewDirtyColourId : map::ColourId::headerViewCleanColourId));
        });

        map.add (jam::Format::toType (Id::timeline), [] (const juce::Identifier&, const juce::ValueTree& g, bool right)
        {
            return right ? static_cast<int> (map::ColourId::headerViewDimmedColourId) : getTimelineColourId (g);
        });

        auto description = [] (const juce::Identifier&, const juce::ValueTree&, bool right)
        {
            return static_cast<int> (right ? map::ColourId::headerViewDimmedColourId : map::ColourId::headerViewTextColourId);
        };

        map.add (jam::Format::toType (Id::workingTreeDescription), description);
        map.add (jam::Format::toType (Id::timelineDescription), description);

        map.add (jam::Format::toType (Id::footer), [] (const juce::Identifier&, const juce::ValueTree&, bool)
        {
            return static_cast<int> (map::ColourId::footerViewTextColourId);
        });

        return map;
    }());

    return headerColours.contains (rowType) ? headerColours.get (rowType, git, isRight) : static_cast<int> (juce::Label::textColourId);
}

TITStyle::TITStyle (juce::ValueTree stateToUse)
    : state (stateToUse)
{
}

void TITStyle::drawBracketedShortcut (juce::Graphics& g,
                                      juce::Rectangle<int> area,
                                      const juce::String& text,
                                      juce::Colour bracketColour,
                                      juce::Colour textColour) const
{
    const auto cellWidth { juce::jmax (1.0f, getMonoMetrics().cellWidth) };
    const auto colon { text.indexOfChar (Chars::colon) };
    const auto closeBracket { text.indexOfChar (Chars::closeBracket) };
    const auto keyEnd { colon > 1 ? colon : closeBracket };

    if (keyEnd > 1 and text.startsWithChar (Chars::openBracket))
    {
        const auto openWidth { juce::jmin (area.getWidth(), juce::roundToInt (cellWidth)) };
        const auto key { text.substring (1, keyEnd) };
        const auto suffix { text.substring (keyEnd) };
        const auto keyWidth { juce::jmin (area.getWidth() - openWidth, juce::roundToInt (static_cast<float> (key.length()) * cellWidth)) };

        g.setFont (juce::Font { getMonoFont() });
        g.setColour (bracketColour);
        g.drawText (text.substring (0, 1), area.removeFromLeft (openWidth), juce::Justification::centredLeft, false);

        g.setFont (juce::Font { getMonoBoldFont() });
        g.setColour (findColour (map::ColourId::popupMenuShortcutTextColourId));
        g.drawText (key, area.removeFromLeft (keyWidth), juce::Justification::centredLeft, false);

        g.setFont (juce::Font { getMonoFont() });
        g.setColour (textColour);
        g.drawText (suffix, area, juce::Justification::centredLeft, true);
    }
    else
    {
        g.setFont (juce::Font { getMonoFont() });
        g.setColour (textColour);
        g.drawText (text, area, juce::Justification::centredLeft, true);
    }
}

void TITStyle::drawListRow (juce::Graphics& g,
                            juce::Rectangle<int> area,
                            const juce::String& text,
                            const juce::String& rightText,
                            int rightColourId,
                            bool isSelected,
                            bool isBold) const
{
    static constexpr int rightMargin { 2 };
    static constexpr int rightPadding { 1 };

    if (isSelected)
    {
        g.setColour (findColour (map::ColourId::popupMenuHighlightedBackgroundColourId));
        g.fillRect (area);
    }

    if (rightText.isNotEmpty() and area.getWidth() > rightText.length() + rightMargin)
    {
        const auto rightArea { area.removeFromRight (rightText.length() + rightPadding) };

        g.setFont (juce::Font { getMonoFont() });
        g.setColour (findColour (isSelected ? map::ColourId::popupMenuHighlightedTextColourId : rightColourId));
        g.drawText (rightText, rightArea, juce::Justification::centredRight, false);
    }

    g.setFont (juce::Font { isBold ? getMonoBoldFont() : getMonoFont() });
    g.setColour (findColour (isSelected ? map::ColourId::popupMenuHighlightedTextColourId
                                        : map::ColourId::popupMenuTextColourId));
    g.drawText (text, area, juce::Justification::centredLeft, true);
}

void TITStyle::drawCommitRow (juce::Graphics& g,
                              juce::Rectangle<int> area,
                              const juce::String& prefix,
                              int prefixWidth,
                              int prefixColourId,
                              const juce::String& sha,
                              int shaWidth,
                              const juce::String& subject,
                              const juce::String& rightText,
                              bool isSelected) const
{
    static constexpr int rightMargin { 4 };
    static constexpr int rightPadding { 1 };

    if (isSelected)
    {
        g.setColour (findColour (map::ColourId::popupMenuHighlightedBackgroundColourId));
        g.fillRect (area);
    }

    if (prefixWidth > 0)
    {
        const auto prefixArea { area.removeFromLeft (juce::jmin (prefixWidth, area.getWidth())) };

        g.setFont (juce::Font { getMonoBoldFont() });
        g.setColour (findColour (isSelected ? map::ColourId::popupMenuHighlightedTextColourId : prefixColourId));
        g.drawText (prefix, prefixArea, juce::Justification::centredLeft, false);
    }

    const auto shaArea { area.removeFromLeft (juce::jmin (shaWidth, area.getWidth())) };

    g.setFont (juce::Font { getMonoBoldFont() });
    g.setColour (findColour (isSelected ? map::ColourId::popupMenuHighlightedTextColourId
                                        : map::ColourId::consoleHashColourId));
    g.drawText (sha, shaArea, juce::Justification::centredLeft, false);

    g.setFont (juce::Font { getMonoFont() });

    if (rightText.isNotEmpty() and area.getWidth() > rightText.length() + rightMargin)
    {
        const auto rightArea { area.removeFromRight (rightText.length() + rightPadding) };

        g.setColour (findColour (isSelected ? map::ColourId::popupMenuHighlightedTextColourId
                                            : map::ColourId::paneComponentOutlineColourId));
        g.drawText (rightText, rightArea, juce::Justification::centredRight, false);
    }

    g.setColour (findColour (isSelected ? map::ColourId::popupMenuHighlightedTextColourId
                                        : map::ColourId::popupMenuTextColourId));
    g.drawText (subject, area, juce::Justification::centredLeft, true);
}

void TITStyle::drawTextLines (juce::Graphics& g,
                              juce::Rectangle<int> area,
                              const juce::StringArray& lines) const
{
    const auto rowHeight { getMetric (Id::listRowHeight) };

    for (int index { 0 }; index < lines.size() and area.getHeight() >= rowHeight; ++index)
    {
        const auto row { area.removeFromTop (rowHeight) };
        const bool isTitle { index == 0 };

        g.setFont (juce::Font { isTitle ? getMonoBoldFont() : getMonoFont() });
        g.setColour (findColour (isTitle ? map::ColourId::markdownTableHeaderColourId
                                         : map::ColourId::popupMenuTextColourId));
        g.drawText (lines[index], row, juce::Justification::centredLeft, true);
    }
}

void TITStyle::drawCommitHeader (juce::Graphics& g,
                                 juce::Rectangle<int> area,
                                 const juce::String& sha,
                                 const juce::String& text) const
{
    if (sha.isNotEmpty())
    {
        const auto shaArea { area.removeFromLeft (juce::jmin (sha.length() + 1, area.getWidth())) };

        g.setFont (juce::Font { getMonoBoldFont() });
        g.setColour (findColour (map::ColourId::consoleHashColourId));
        g.drawText (sha, shaArea, juce::Justification::centredLeft, false);
    }

    g.setFont (juce::Font { getMonoFont() });
    g.setColour (findColour (map::ColourId::popupMenuTextColourId));
    g.drawText (text, area, juce::Justification::centredLeft, true);
}

void TITStyle::drawLabel (juce::Graphics& g, juce::Label& label)
{
    const auto* row { label.getParentComponent() };
    const auto rowType { row != nullptr ? juce::Identifier { row->getComponentID() } : juce::Identifier {} };
    const auto isFooter { rowType == jam::Format::toType (Id::footer) };
    const auto backgroundId { isFooter ? static_cast<int> (map::ColourId::footerViewBackgroundColourId)
                                       : static_cast<int> (juce::Label::backgroundColourId) };

    g.fillAll (label.findColour (backgroundId));

    if (not label.isBeingEdited())
    {
        if (isFooter and label.getText().contains (juce::String::fromUTF8 (Chars::boxVertical)))
        {
            drawShortcutFooter (g, label);
        }
        else
        {
            const auto git { state.getChildWithName (jam::Format::toType (Id::git)) };
            const auto colourId { row != nullptr ? getHeaderColourId (git, rowType, juce::Identifier { label.getComponentID() } == Id::right)
                                                 : static_cast<int> (juce::Label::textColourId) };

            g.setColour (label.findColour (colourId));
            g.setFont (getLabelFont (label));
            g.drawText (label.getText(), label.getLocalBounds(), label.getJustificationType(), true);
        }
    }
}

static int getKeywordColourId (int key)
{
    static const jam::HashMap<int, int> keywordColours {
        { map::ConsoleKeyword::tokenFatal,        map::ColourId::consoleErrorColourId   },
        { map::ConsoleKeyword::tokenError,        map::ColourId::consoleErrorColourId   },
        { map::ConsoleKeyword::tokenRejected,     map::ColourId::consoleErrorColourId   },
        { map::ConsoleKeyword::tokenConflict,     map::ColourId::consoleErrorColourId   },
        { map::ConsoleKeyword::tokenFailed,       map::ColourId::consoleErrorColourId   },
        { map::ConsoleKeyword::tokenAborted,      map::ColourId::consoleErrorColourId   },
        { map::ConsoleKeyword::tokenWarning,      map::ColourId::consoleWarningColourId },
        { map::ConsoleKeyword::tokenHint,         map::ColourId::consoleHintColourId    },
        { map::ConsoleKeyword::tokenDiverged,     map::ColourId::consoleWarningColourId },
        { map::ConsoleKeyword::tokenBehind,       map::ColourId::consoleWarningColourId },
        { map::ConsoleKeyword::tokenDone,         map::ColourId::consoleSuccessColourId },
        { map::ConsoleKeyword::tokenEverything,   map::ColourId::consoleSuccessColourId },
        { map::ConsoleKeyword::tokenSuccessfully, map::ColourId::consoleSuccessColourId },
        { map::ConsoleKeyword::tokenAlready,      map::ColourId::consoleSuccessColourId },
        { map::ConsoleKeyword::tokenRemote,       map::ColourId::consoleRemoteColourId  },
        { map::ConsoleKeyword::tokenHead,         map::ColourId::consoleRemoteColourId  },
        { map::ConsoleKeyword::tokenOrigin,       map::ColourId::consoleRemoteColourId  },
        { map::ConsoleKeyword::tokenBranch,       map::ColourId::consoleRemoteColourId  },
        { map::ConsoleKeyword::tokenTag,          map::ColourId::consoleRemoteColourId  },
        { map::ConsoleKeyword::tokenStash,        map::ColourId::consoleRemoteColourId  },
        { map::ConsoleKeyword::tokenCommit,       map::ColourId::consoleRemoteColourId  },
        { map::ConsoleKeyword::tokenMerge,        map::ColourId::consoleRemoteColourId  },
        { map::ConsoleKeyword::tokenRebase,       map::ColourId::consoleRemoteColourId  },
        { map::ConsoleKeyword::tokenPush,         map::ColourId::consoleRemoteColourId  },
        { map::ConsoleKeyword::tokenPull,         map::ColourId::consoleRemoteColourId  },
        { map::ConsoleKeyword::tokenFetch,        map::ColourId::consoleRemoteColourId  },
    };

    return keywordColours.contains (key) ? keywordColours.at (key) : jam::AttributedChar::colourIdNone;
}

int TITStyle::getTokenColourId (const jam::Document::Token& token)
{
    static const jam::HashMap<int, int> tokenColours {
        { ConsoleDocument::finishSuccess,  map::ColourId::consoleSuccessColourId     },
        { ConsoleDocument::finishFailure,  map::ColourId::consoleErrorColourId       },
        { ConsoleDocument::diffAdded,      map::ColourId::consoleDiffAddedColourId   },
        { ConsoleDocument::diffRemoved,    map::ColourId::consoleDiffRemovedColourId },
        { ConsoleDocument::diffHunk,       map::ColourId::consoleDiffHunkColourId    },
        { ConsoleDocument::hash,           map::ColourId::consoleHashColourId        },
        { map::SyntaxTokenType::number,    map::ColourId::consoleNumberColourId      },
        { map::SyntaxTokenType::string,    map::ColourId::consoleStringColourId      },
    };

    if (token.type == map::SyntaxTokenType::keyword and token.contains (Id::key))
        return getKeywordColourId (*token.get<int> (Id::key));

    return tokenColours.contains (token.type) ? tokenColours.at (token.type) : jam::AttributedChar::colourIdNone;
}

std::optional<jam::AttributedGraphics> TITStyle::getLineGraphics (const jam::Document::Element& line, float, float width, float) const
{
    if (static_cast<int> (state.getProperty (Id::mode)) == map::EditorMode::console)
        return getConsoleLineGraphics (line, width, &ConsoleDocument::parse, &TITStyle::getTokenColourId,
                                       [] (int colourId) { return colourId == map::ColourId::consoleHashColourId; });

    return {};
}