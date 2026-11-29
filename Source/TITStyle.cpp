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
    static const auto resolvers ([]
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

    return resolvers.contains (rowType) ? resolvers.get (rowType, git, isRight) : static_cast<int> (juce::Label::textColourId);
}

TITStyle::TITStyle (juce::ValueTree stateToUse)
    : state (stateToUse)
{
}

void TITStyle::drawLabel (juce::Graphics& g, juce::Label& label)
{
    const auto* row { label.getParentComponent() };
    const auto rowType { row != nullptr ? juce::Identifier { row->getComponentID() } : juce::Identifier {} };
    const auto backgroundId { rowType == jam::Format::toType (Id::footer)
                                  ? static_cast<int> (map::ColourId::footerViewBackgroundColourId)
                                  : static_cast<int> (juce::Label::backgroundColourId) };

    g.fillAll (label.findColour (backgroundId));

    if (not label.isBeingEdited())
    {
        const auto git { state.getChildWithName (jam::Format::toType (Id::git)) };
        const auto colourId { row != nullptr ? getHeaderColourId (git, rowType, label.getComponentID() == Id::right.toString())
                                             : static_cast<int> (juce::Label::textColourId) };

        g.setColour (label.findColour (colourId));
        g.setFont (getLabelFont (label));
        g.drawText (label.getText(), label.getLocalBounds(), label.getJustificationType(), true);
    }
}