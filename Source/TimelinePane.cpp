#include "TimelinePane.h"
#include "ListNavigation.h"
#include "TITStyle.h"

TimelinePane::TimelinePane (jam::Properties parentState, jam::UUID uuid)
    : jam::PaneComponent (parentState, jam::Identifier::toType (Id::history), uuid)
{
    setWantsKeyboardFocus (true);
    list.setWantsKeyboardFocus (false);
    list.getViewport().setScrollBarsShown (true, false);
    list.setColour (map::ColourId::listBoxBackgroundColourId, juce::Colours::transparentBlack);
    addAndMakeVisible (list);
    registerEvents();
    getProperties().getRoot().addListener (this);
    setContent();
}

TimelinePane::~TimelinePane()
{
    getProperties().getRoot().removeListener (this);
}

void TimelinePane::paint (jam::Graphics& g)
{
    jam::PaneComponent::paint (g);

    const auto root { getProperties().getRoot() };
    auto inner { getContentBounds() };
    const auto fileHistoryPath { jam::PropertyConvert::toString (root.getProperty (Id::fileHistoryPath)) };

    if (fileHistoryPath.isNotEmpty() and inner.getHeight() > 1)
    {
        const auto banner { inner.removeFromTop (1) };
        const auto text { jam::String { text::Reading::fileHistoryBanner }.replace (text::Reading::hashPlaceholder, fileHistoryPath) };

        g.setColour (findColour (map::ColourId::paneComponentFocusedOutlineColourId));
        g.drawText (text, banner.toFloat(), juce::Justification::centredLeft, true);
    }

    if (filteredIndices.empty() and inner.getHeight() > 0)
    {
        const auto query { jam::PropertyConvert::toString (root.getProperty (Id::filterText)) };
        const std::string_view emptyText { query.isEmpty() ? text::Reading::noCommitsYet : text::Reading::noCommitMatches };

        g.setColour (findColour (map::ColourId::paneComponentOutlineColourId));
        g.drawText (emptyText, inner.toFloat(), juce::Justification::centred, true);
    }
}

void TimelinePane::resized()
{
    jam::PaneComponent::resized();

    auto inner { getContentBounds() };

    if (jam::PropertyConvert::toString (getProperties().getRoot().getProperty (Id::fileHistoryPath)).isNotEmpty() and inner.getHeight() > 1)
        inner.removeFromTop (1);

    list.setBounds (inner);
}

void TimelinePane::focusGained (jam::Component::FocusChangeType cause)
{
    jam::PaneComponent::focusGained (cause);

    auto root { getProperties().getRoot() };

    if (jam::PropertyConvert::toInt (root.getProperty (Id::focusedPane)) != map::Pane::records)
        root.setProperty (Id::focusedPane, static_cast<int> (map::Pane::records));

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
        getProperties().getRoot().setProperty (Id::focusedPane, static_cast<int> (map::Pane::files));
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
        const auto root { getProperties().getRoot() };
        const auto source { root.getChildWithName (jam::Identifier { jam::PropertyConvert::toString (root.getProperty (Id::source)) }) };
        const auto commit { source.getChild (filteredIndices.at (static_cast<size_t> (rowNumber))) };
        const auto isUnsaved { jam::PropertyConvert::toInt (commit.getProperty (Id::isUnsaved, 0)) != 0 };
        const auto headHash { jam::PropertyConvert::toString (root.getChildWithName (jam::Identifier::toType (Id::git)).getProperty (Id::headHash)) };
        const auto isHead { not isUnsaved and headHash.isNotEmpty() and jam::PropertyConvert::toString (commit.getProperty (Id::id)).compare (headHash) == 0 };
        const auto sha { jam::PropertyConvert::toString (commit.getProperty (Id::shortHash)) };
        const auto subject { jam::PropertyConvert::toString (commit.getProperty (Id::subject)) };
        const auto relDate { jam::PropertyConvert::toString (commit.getProperty (Id::relativeDate)) };
        const auto rightTag { relDate.isNotEmpty() ? jam::String::charToString (Chars::openParen) + relDate + static_cast<char> (Chars::closeParen) : jam::String {} };
        const auto gap { list.getViewport().isVerticalScrollBarShown() ? style.getScrollBarContentGap() : 0 };
        const auto shaWidth { std::max (style.getMetric<int> (Id::timelineShaWidth), jam::AttributedChar::getWidth (sha)) + style.getMetric<int> (Id::timelineShaGap) };
        const auto displaySubject { isHead ? subject + static_cast<char> (Chars::space) + static_cast<char> (Chars::openBracket) + text::Reading::currentBadge + static_cast<char> (Chars::closeBracket) : jam::String { subject } };

        TITStyle::drawCommitRow (style, g, { 0, 0, std::max (0, width - gap), height },
                             {}, 0, 0, sha, shaWidth, displaySubject, rightTag,
                             rowIsSelected and hasKeyboardFocus (true));
    }
}

void TimelinePane::selectedRowsChanged (int lastRowSelected)
{
    if (lastRowSelected >= 0 and lastRowSelected < static_cast<int> (filteredIndices.size()))
    {
        const auto root { getProperties().getRoot() };
        auto source { root.getChildWithName (jam::Identifier { jam::PropertyConvert::toString (root.getProperty (Id::source)) }) };

        source.setProperty (Id::selectedIndex, filteredIndices.at (static_cast<size_t> (lastRowSelected)));
    }
}

void TimelinePane::listBoxItemClicked (int row, const jam::MouseEvent& event)
{
    list.selectRow (row);

    if (event.mods.isPopupMenu())
        getProperties().getRoot().setProperty (Id::activeModal, static_cast<int> (map::HistoryModal::commitInspect));
}

void TimelinePane::returnKeyPressed (int)
{
    getProperties().getRoot().setProperty (Id::focusedPane, static_cast<int> (map::Pane::files));
}

void TimelinePane::registerEvents()
{
    navigation.add (map::CommandId::historyTop, [this] (int) { if (not filteredIndices.empty()) list.selectRow (0); });
    navigation.add (map::CommandId::historyBottom, [this] (int) { if (not filteredIndices.empty()) list.selectRow (static_cast<int> (filteredIndices.size()) - 1); });
    navigation.add (map::CommandId::historyHalfPageDown, [this] (int) { moveSelection (std::max (1, list.getHeight() / 2)); });
    navigation.add (map::CommandId::historyHalfPageUp, [this] (int) { moveSelection (-std::max (1, list.getHeight() / 2)); });

    events.add (Id::filterText, [this] (const jam::Identifier&, jam::Properties&)
    {
        if (jam::PropertyConvert::toInt (getProperties().getRoot().getProperty (Id::focusedPane)) == map::Pane::records)
            setContent();
    });

    events.add (Id::source, [this] (const jam::Identifier&, jam::Properties&) { setContent(); });
    events.add (Id::fileHistoryPath, [this] (const jam::Identifier&, jam::Properties&)
    {
        resized();
        repaint();
    });

    events.add (Id::navigationSeq, [this] (const jam::Identifier&, jam::Properties&)
    {
        const auto root { getProperties().getRoot() };

        if (jam::PropertyConvert::toInt (root.getProperty (Id::focusedPane)) == map::Pane::records)
        {
            const auto cmd { jam::PropertyConvert::toInt (root.getProperty (Id::navigationCommand, 0)) };

            if (navigation.contains (cmd))
                navigation.get (cmd);
        }
    });

    events.add (Id::selectedIndex, [this] (const jam::Identifier&, jam::Properties& tree)
    {
        const auto root { getProperties().getRoot() };

        if (tree.getType() == jam::Identifier { jam::PropertyConvert::toString (root.getProperty (Id::source)) })
        {
            if (filteredIndices.size() != static_cast<size_t> (tree.getNumChildren())
                and jam::PropertyConvert::toString (root.getProperty (Id::filterText)).isEmpty())
                setContent();
        }
    });
}

void TimelinePane::propertyChanged (jam::Properties& tree, const jam::Identifier& property)
{
    if (events.contains (property))
        events.get (property, tree);
}

void TimelinePane::setContent()
{
    const auto root { getProperties().getRoot() };
    const auto source { root.getChildWithName (jam::Identifier { jam::PropertyConvert::toString (root.getProperty (Id::source)) }) };
    const auto query { jam::PropertyConvert::toString (root.getProperty (Id::filterText)).trim() };

    filteredIndices = getFilteredIndices (source, query, fuzzySlab);
    list.updateContent();

    if (not filteredIndices.empty())
        list.selectRow (jam::clip (list.getSelectedRow(), 0, static_cast<int> (filteredIndices.size()) - 1));

    resized();
    repaint();
}

std::vector<int> TimelinePane::getFilteredIndices (const jam::Properties& source, std::string_view query, jam::Fuzzy::Slab& slab)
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
        const auto hash { jam::PropertyConvert::toString (commit.getProperty (Id::id)).toLowerCase() };

        if (isHex and hash.startsWith (queryLower))
        {
            scored.push_back ({ shaBoost - i, i });
        }
        else
        {
            const auto haystack { jam::PropertyConvert::toString (commit.getProperty (Id::shortHash)) + static_cast<char> (Chars::space)
                                 + jam::PropertyConvert::toString (commit.getProperty (Id::subject)) + static_cast<char> (Chars::space)
                                 + jam::PropertyConvert::toString (commit.getProperty (Id::author)) + static_cast<char> (Chars::space)
                                 + jam::PropertyConvert::toString (commit.getProperty (Id::refs)) };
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
        list.selectRow (jam::clip (list.getSelectedRow() + delta, 0, static_cast<int> (filteredIndices.size()) - 1));
}

bool TimelinePane::isHexPrefixQuery (std::string_view query) noexcept
{
    const auto len { static_cast<int> (query.size()) };

    if (len < minHexPrefix or len > maxHexPrefix)
        return false;

    return std::all_of (query.begin(), query.end(), [] (unsigned char ch) { return std::isxdigit (ch) != 0; });
}
