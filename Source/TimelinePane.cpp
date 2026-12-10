#include "TimelinePane.h"
#include "ListNavigation.h"
#include "TITStyle.h"

TimelinePane::TimelinePane (jam::Model& modelToUse, juce::ValueTree parentState, jam::UUID uuid)
    : jam::PaneComponent (modelToUse, parentState, jam::Identifier::toType (Id::history), uuid)
{
    setWantsKeyboardFocus (true);
    list.setWantsKeyboardFocus (false);
    list.getViewport().setScrollBarsShown (true, false);
    list.setColour (map::ColourId::listBoxBackgroundColourId, juce::Colours::transparentBlack);
    addAndMakeVisible (list);
    registerEvents();
    model.state.addListener (this);
    setContent();
}

TimelinePane::~TimelinePane()
{
    model.state.removeListener (this);
}

void TimelinePane::paint (jam::Graphics& g)
{
    jam::PaneComponent::paint (g);

    auto inner { getContentBounds() };
    const auto fileHistoryPath { model.state.getProperty (Id::fileHistoryPath.toJuceIdentifier()).toString() };

    if (fileHistoryPath.isNotEmpty() and inner.getHeight() > 1)
    {
        const auto banner { inner.removeFromTop (1) };
        const auto text { jam::String { text::Reading::fileHistoryBanner }.replace (text::Reading::hashPlaceholder, jam::String { fileHistoryPath }) };

        g.setColour (findColour (map::ColourId::paneComponentFocusedOutlineColourId));
        g.drawText (text, banner.toFloat(), juce::Justification::centredLeft, true);
    }

    if (filteredIndices.empty() and inner.getHeight() > 0)
    {
        const auto query { model.state.getProperty (Id::filterText.toJuceIdentifier()).toString() };
        const std::string_view emptyText { query.isEmpty() ? text::Reading::noCommitsYet : text::Reading::noCommitMatches };

        g.setColour (findColour (map::ColourId::paneComponentOutlineColourId));
        g.drawText (emptyText, inner.toFloat(), juce::Justification::centred, true);
    }
}

void TimelinePane::resized()
{
    jam::PaneComponent::resized();

    auto inner { getContentBounds() };

    if (model.state.getProperty (Id::fileHistoryPath.toJuceIdentifier()).toString().isNotEmpty() and inner.getHeight() > 1)
        inner.removeFromTop (1);

    list.setBounds (inner);
}

void TimelinePane::focusGained (jam::Component::FocusChangeType cause)
{
    jam::PaneComponent::focusGained (cause);
    if (static_cast<int> (model.state.getProperty (Id::focusedPane.toJuceIdentifier())) != map::Pane::records)
        model.state.setProperty (Id::focusedPane.toJuceIdentifier(), static_cast<int> (map::Pane::records), nullptr);
    list.repaint();
}

void TimelinePane::focusLost (jam::Component::FocusChangeType cause)
{
    jam::PaneComponent::focusLost (cause);
    list.repaint();
}

bool TimelinePane::keyPressed (const jam::KeyPress& key)
{
    if (const auto delta { ListNavigation::getRowDelta (key) }; delta != 0)
    {
        moveSelection (delta);
        return true;
    }

    if (not key.getModifiers().isAnyModifierKeyDown() and key.getKeyCode() == jam::KeyPress::returnKey)
    {
        model.state.setProperty (Id::focusedPane.toJuceIdentifier(), static_cast<int> (map::Pane::files), nullptr);
        return true;
    }

    return false;
}

int TimelinePane::getNumRows()
{
    return static_cast<int> (filteredIndices.size());
}

void TimelinePane::paintListBoxItem (int rowNumber, jam::Graphics& g, int width, int height, bool rowIsSelected)
{
    if (rowNumber >= 0 and rowNumber < static_cast<int> (filteredIndices.size()))
    {
        const auto& style { getStyle() };
        const auto source { model.state.getChildWithName (juce::Identifier { model.state.getProperty (Id::source.toJuceIdentifier()).toString() }) };
        const auto commit { source.getChild (filteredIndices.at (static_cast<size_t> (rowNumber))) };
        const auto isUnsaved { static_cast<int> (commit.getProperty (Id::isUnsaved.toJuceIdentifier(), 0)) != 0 };
        const auto headHash { model.state.getChildWithName (jam::Identifier::toType (Id::git).toJuceIdentifier()).getProperty (Id::headHash.toJuceIdentifier()).toString() };
        const auto isHead { not isUnsaved and headHash.isNotEmpty() and commit.getProperty (Id::id.toJuceIdentifier()).toString().compare (headHash) == 0 };
        const jam::String sha { commit.getProperty (Id::shortHash.toJuceIdentifier()).toString() };
        const jam::String subject { commit.getProperty (Id::subject.toJuceIdentifier()).toString() };
        const jam::String relDate { commit.getProperty (Id::relativeDate.toJuceIdentifier()).toString() };
        const auto rightTag { relDate.isNotEmpty() ? jam::String::charToString (Chars::openParen) + relDate + static_cast<char> (Chars::closeParen) : jam::String {} };
        const auto gap { list.getViewport().isVerticalScrollBarShown() ? style.getScrollBarContentGap() : 0 };
        const auto shaWidth { jam::Math::max (style.getMetric<int> (Id::timelineShaWidth), jam::AttributedChar::getWidth (sha)) + style.getMetric<int> (Id::timelineShaGap) };
        const auto displaySubject { isHead ? subject + static_cast<char> (Chars::space) + static_cast<char> (Chars::openBracket) + text::Reading::currentBadge + static_cast<char> (Chars::closeBracket) : jam::String { subject } };

        TITStyle::drawCommitRow (style, g, { 0, 0, jam::Math::max (0, width - gap), height },
                             {}, 0, 0, sha, shaWidth, displaySubject, rightTag,
                             rowIsSelected and hasKeyboardFocus (true));
    }
}

void TimelinePane::selectedRowsChanged (int lastRowSelected)
{
    if (lastRowSelected >= 0 and lastRowSelected < static_cast<int> (filteredIndices.size()))
    {
        auto source { model.state.getChildWithName (juce::Identifier { model.state.getProperty (Id::source.toJuceIdentifier()).toString() }) };

        source.setProperty (Id::selectedIndex.toJuceIdentifier(), filteredIndices.at (static_cast<size_t> (lastRowSelected)), nullptr);
    }
}

void TimelinePane::listBoxItemClicked (int row, const jam::MouseEvent& event)
{
    list.selectRow (row);

    if (event.mods.isPopupMenu())
        model.state.setProperty (Id::activeModal.toJuceIdentifier(), static_cast<int> (map::HistoryModal::commitInspect), nullptr);
}

void TimelinePane::returnKeyPressed (int)
{
    model.state.setProperty (Id::focusedPane.toJuceIdentifier(), static_cast<int> (map::Pane::files), nullptr);
}

void TimelinePane::registerEvents()
{
    navigation.add (map::CommandId::historyTop, [this] (int) { if (not filteredIndices.empty()) list.selectRow (0); });
    navigation.add (map::CommandId::historyBottom, [this] (int) { if (not filteredIndices.empty()) list.selectRow (static_cast<int> (filteredIndices.size()) - 1); });
    navigation.add (map::CommandId::historyHalfPageDown, [this] (int) { moveSelection (jam::Math::max (1, list.getHeight() / 2)); });
    navigation.add (map::CommandId::historyHalfPageUp, [this] (int) { moveSelection (-jam::Math::max (1, list.getHeight() / 2)); });

    events.add (Id::filterText, [this] (const jam::Identifier&, juce::ValueTree&)
    {
        if (static_cast<int> (model.state.getProperty (Id::focusedPane.toJuceIdentifier())) == map::Pane::records)
            setContent();
    });

    events.add (Id::source, [this] (const jam::Identifier&, juce::ValueTree&) { setContent(); });
    events.add (Id::fileHistoryPath, [this] (const jam::Identifier&, juce::ValueTree&)
    {
        resized();
        repaint();
    });

    events.add (Id::navigationSeq, [this] (const jam::Identifier&, juce::ValueTree&)
    {
        if (static_cast<int> (model.state.getProperty (Id::focusedPane.toJuceIdentifier())) == map::Pane::records)
        {
            const auto cmd { static_cast<int> (model.state.getProperty (Id::navigationCommand.toJuceIdentifier(), 0)) };

            if (navigation.contains (cmd))
                navigation.get (cmd);
        }
    });

    events.add (Id::selectedIndex, [this] (const jam::Identifier&, juce::ValueTree& tree)
    {
        if (tree.getType() == juce::Identifier { model.state.getProperty (Id::source.toJuceIdentifier()).toString() })
        {
            if (filteredIndices.size() != static_cast<size_t> (tree.getNumChildren())
                and model.state.getProperty (Id::filterText.toJuceIdentifier()).toString().isEmpty())
                setContent();
        }
    });
}

void TimelinePane::valueTreePropertyChanged (juce::ValueTree& tree, const juce::Identifier& property)
{
    if (const jam::Identifier changedProperty { property }; events.contains (changedProperty))
        events.get (changedProperty, tree);
}

void TimelinePane::setContent()
{
    const auto source { model.state.getChildWithName (juce::Identifier { model.state.getProperty (Id::source.toJuceIdentifier()).toString() }) };
    const auto query { jam::String { model.state.getProperty (Id::filterText.toJuceIdentifier()).toString() }.trim() };

    filteredIndices = getFilteredIndices (source, query, fuzzySlab);
    list.updateContent();

    if (not filteredIndices.empty())
        list.selectRow (jam::Math::clip (list.getSelectedRow(), 0, static_cast<int> (filteredIndices.size()) - 1));

    resized();
    repaint();
}

std::vector<int> TimelinePane::getFilteredIndices (const juce::ValueTree& source, std::string_view query, jam::Fuzzy::Slab& slab)
{
    const auto numCommits { source.getNumChildren() };
    const auto trimmedQuery { jam::String::trim (query) };
    std::vector<int> indices;

    if (trimmedQuery.empty())
    {
        indices.reserve (static_cast<size_t> (numCommits));

        for (int i { 0 }; i < numCommits; ++i)
            indices.push_back (i);

        return indices;
    }

    const auto isHex { isHexPrefixQuery (trimmedQuery) };
    const auto queryLower { jam::String { trimmedQuery }.toLowerCase() };
    const auto pattern { jam::Fuzzy::Pattern::parse (trimmedQuery, jam::Fuzzy::CaseMode::smart, true, jam::Fuzzy::Scheme::history) };
    std::vector<std::pair<int, int>> scored;

    for (int i { 0 }; i < numCommits; ++i)
    {
        const auto commit { source.getChild (i) };
        const auto hash { jam::String { commit.getProperty (Id::id.toJuceIdentifier()).toString() }.toLowerCase() };

        if (isHex and hash.startsWith (queryLower))
        {
            scored.push_back ({ shaBoost - i, i });
        }
        else
        {
            const auto haystack { jam::String { commit.getProperty (Id::shortHash.toJuceIdentifier()).toString() } + static_cast<char> (Chars::space)
                                 + jam::String { commit.getProperty (Id::subject.toJuceIdentifier()).toString() } + static_cast<char> (Chars::space)
                                 + jam::String { commit.getProperty (Id::author.toJuceIdentifier()).toString() } + static_cast<char> (Chars::space)
                                 + jam::String { commit.getProperty (Id::refs.toJuceIdentifier()).toString() } };
            const auto match { pattern.match (haystack, slab) };

            if (match.isMatch())
                scored.push_back ({ match.score, i });
        }
    }

    std::stable_sort (scored.begin(), scored.end(), [] (const auto& leftEntry, const auto& rightEntry)
    {
        const auto& [leftScore, leftIndex] { leftEntry };
        const auto& [rightScore, rightIndex] { rightEntry };
        return leftScore > rightScore;
    });
    indices.reserve (scored.size());

    for (const auto& [score, index] : scored)
        indices.push_back (index);

    return indices;
}

void TimelinePane::moveSelection (int delta)
{
    if (not filteredIndices.empty())
        list.selectRow (jam::Math::clip (list.getSelectedRow() + delta, 0, static_cast<int> (filteredIndices.size()) - 1));
}

bool TimelinePane::isHexPrefixQuery (std::string_view query) noexcept
{
    const auto len { static_cast<int> (query.size()) };

    if (len < minHexPrefix or len > maxHexPrefix)
        return false;

    return std::all_of (query.begin(), query.end(), [] (unsigned char ch) { return std::isxdigit (ch) != 0; });
}
