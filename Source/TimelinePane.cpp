#include "TimelinePane.h"

TimelinePane::TimelinePane (jam::Model& modelToUse, juce::ValueTree parentState, jam::UUID uuid)
    : jam::PaneComponent (modelToUse, parentState, jam::Format::toType (Id::history), uuid)
{
    setWantsKeyboardFocus (true);
    list.setRowHeight (rowHeight);
    list.setWantsKeyboardFocus (false);
    list.getViewport()->setScrollBarsShown (true, false);
    list.setColour (juce::ListBox::backgroundColourId, juce::Colours::transparentBlack);
    addAndMakeVisible (list);
    registerEvents();
    model.state.addListener (this);
    setContent();
}

TimelinePane::~TimelinePane()
{
    model.state.removeListener (this);
}

void TimelinePane::paint (juce::Graphics& g)
{
    jam::PaneComponent::paint (g);

    auto inner { getContentBounds() };
    const auto fileHistoryPath { model.state.getProperty (Id::fileHistoryPath).toString() };

    if (fileHistoryPath.isNotEmpty() and inner.getHeight() > 1)
    {
        const auto banner { inner.removeFromTop (1) };
        const auto text { juce::String { text::Reading::fileHistoryBanner }.replaceFirstOccurrenceOf (text::Reading::hashPlaceholder, fileHistoryPath) };

        g.setColour (findColour (map::ColourId::paneComponentFocusedOutlineColourId));
        g.drawText (text, banner, juce::Justification::centredLeft, true);
    }

    if (filteredIndices.empty() and inner.getHeight() > 0)
    {
        const auto query { model.state.getProperty (Id::filterText).toString() };
        const auto emptyText { query.isEmpty() ? juce::String { text::Reading::noCommitsYet }
                                               : juce::String { text::Reading::noCommitMatches } };

        g.setColour (findColour (map::ColourId::paneComponentOutlineColourId));
        g.drawText (emptyText, inner, juce::Justification::centred, true);
    }
}

void TimelinePane::resized()
{
    jam::PaneComponent::resized();

    auto inner { getContentBounds() };

    if (model.state.getProperty (Id::fileHistoryPath).toString().isNotEmpty() and inner.getHeight() > 1)
        inner.removeFromTop (1);

    list.setBounds (inner);
}

void TimelinePane::focusGained (juce::Component::FocusChangeType cause)
{
    jam::PaneComponent::focusGained (cause);
    if (static_cast<int> (model.state.getProperty (Id::focusedPane)) != map::Pane::records)
        model.state.setProperty (Id::focusedPane, static_cast<int> (map::Pane::records), nullptr);
    list.repaint();
}

void TimelinePane::focusLost (juce::Component::FocusChangeType cause)
{
    jam::PaneComponent::focusLost (cause);
    list.repaint();
}

bool TimelinePane::keyPressed (const juce::KeyPress& key)
{
    if (not key.getModifiers().isAnyModifierKeyDown())
    {
        const auto ch { key.getTextCharacter() };
        const auto code { key.getKeyCode() };

        if (ch == 'j' or code == juce::KeyPress::downKey)
        {
            moveSelection (1);
            return true;
        }

        if (ch == 'k' or code == juce::KeyPress::upKey)
        {
            moveSelection (-1);
            return true;
        }

        if (ch == 'l' or code == juce::KeyPress::rightKey or code == juce::KeyPress::returnKey)
        {
            model.state.setProperty (Id::focusedPane, static_cast<int> (map::Pane::files), nullptr);
            return true;
        }
    }

    return false;
}

int TimelinePane::getNumRows()
{
    return static_cast<int> (filteredIndices.size());
}

void TimelinePane::paintListBoxItem (int rowNumber, juce::Graphics& g, int width, int height, bool rowIsSelected)
{
    if (rowNumber >= 0 and rowNumber < static_cast<int> (filteredIndices.size()))
    {
        const auto& style { static_cast<const jam::StyleCustom&> (getLookAndFeel()) };
        const auto source { model.state.getChildWithName (juce::Identifier { model.state.getProperty (Id::source).toString() }) };
        const auto commit { source.getChild (filteredIndices.at (static_cast<size_t> (rowNumber))) };
        const auto isUnsaved { static_cast<int> (commit.getProperty (Id::isUnsaved, 0)) != 0 };
        const auto headHash { model.state.getChildWithName (jam::Format::toType (Id::git)).getProperty (Id::headHash).toString() };
        const auto isHead { not isUnsaved and headHash.isNotEmpty() and commit.getProperty (Id::id).toString().compare (headHash) == 0 };
        const auto sha { commit.getProperty (Id::shortHash).toString() };
        const auto subject { commit.getProperty (Id::subject).toString() };
        const auto relDate { commit.getProperty (Id::relativeDate).toString() };
        const auto rightTag { relDate.isNotEmpty() ? "(" + relDate + ")" : juce::String {} };
        const bool isActiveSelected { rowIsSelected and hasKeyboardFocus (true) };
        const auto gap { list.getViewport()->isVerticalScrollBarShown() ? style.getScrollBarContentGap() : 0 };

        auto rowArea { juce::Rectangle<int> { 0, 0, juce::jmax (0, width - gap), height } };

        if (isActiveSelected)
        {
            g.setColour (findColour (map::ColourId::popupMenuHighlightedBackgroundColourId));
            g.fillRect (rowArea);
        }
        static constexpr int shaGap { 1 };
        const auto shaArea { rowArea.removeFromLeft (juce::jmin (juce::jmax (shaWidth, sha.length()) + shaGap, rowArea.getWidth())) };

        g.setFont (juce::Font { style.getMonoBoldFont() });
        g.setColour (isActiveSelected ? findColour (map::ColourId::popupMenuHighlightedTextColourId)
                                      : findColour (map::ColourId::consoleHashColourId));
        g.drawText (sha, shaArea, juce::Justification::centredLeft, false);

        g.setFont (juce::Font { style.getMonoFont() });

        if (rightTag.isNotEmpty() and rowArea.getWidth() > rightTag.length() + 4)
        {
            const auto dateArea { rowArea.removeFromRight (rightTag.length() + 1) };

            g.setColour (isActiveSelected ? findColour (map::ColourId::popupMenuHighlightedTextColourId)
                                          : findColour (map::ColourId::paneComponentOutlineColourId));
            g.drawText (rightTag, dateArea, juce::Justification::centredRight, false);
        }

        const auto displaySubject { isHead ? subject + " [" + text::Reading::currentBadge + "]" : subject };

        g.setColour (findColour (isActiveSelected ? map::ColourId::popupMenuHighlightedTextColourId
                                                  : map::ColourId::popupMenuTextColourId));
        g.drawText (displaySubject, rowArea, juce::Justification::centredLeft, true);
    }
}
void TimelinePane::selectedRowsChanged (int lastRowSelected)
{
    if (lastRowSelected >= 0 and lastRowSelected < static_cast<int> (filteredIndices.size()))
    {
        auto source { model.state.getChildWithName (juce::Identifier { model.state.getProperty (Id::source).toString() }) };

        source.setProperty (Id::selectedIndex, filteredIndices.at (static_cast<size_t> (lastRowSelected)), nullptr);
    }
}

void TimelinePane::listBoxItemClicked (int row, const juce::MouseEvent& event)
{
    list.selectRow (row);

    if (event.mods.isPopupMenu())
        model.state.setProperty (Id::activeModal, static_cast<int> (map::HistoryModal::commitInspect), nullptr);
}

void TimelinePane::returnKeyPressed (int)
{
    model.state.setProperty (Id::focusedPane, static_cast<int> (map::Pane::files), nullptr);
}

void TimelinePane::registerEvents()
{
    navigation.add (map::CommandId::historyTop, [this] (int) { if (not filteredIndices.empty()) list.selectRow (0); });
    navigation.add (map::CommandId::historyBottom, [this] (int) { if (not filteredIndices.empty()) list.selectRow (static_cast<int> (filteredIndices.size()) - 1); });
    navigation.add (map::CommandId::historyHalfPageDown, [this] (int) { moveSelection (juce::jmax (1, list.getHeight() / 2)); });
    navigation.add (map::CommandId::historyHalfPageUp, [this] (int) { moveSelection (-juce::jmax (1, list.getHeight() / 2)); });

    events.add (Id::filterText, [this] (const juce::Identifier&, juce::ValueTree&)
    {
        if (static_cast<int> (model.state.getProperty (Id::focusedPane)) == map::Pane::records)
            setContent();
    });

    events.add (Id::source, [this] (const juce::Identifier&, juce::ValueTree&) { setContent(); });
    events.add (Id::fileHistoryPath, [this] (const juce::Identifier&, juce::ValueTree&)
    {
        resized();
        repaint();
    });

    events.add (Id::navigationSeq, [this] (const juce::Identifier&, juce::ValueTree&)
    {
        if (static_cast<int> (model.state.getProperty (Id::focusedPane)) == map::Pane::records)
        {
            const auto cmd { static_cast<int> (model.state.getProperty (Id::navigationCommand, 0)) };

            if (navigation.contains (cmd))
                navigation.get (cmd);
        }
    });

    events.add (Id::selectedIndex, [this] (const juce::Identifier&, juce::ValueTree& tree)
    {
        if (tree.getType() == juce::Identifier { model.state.getProperty (Id::source).toString() })
        {
            if (filteredIndices.size() != static_cast<size_t> (tree.getNumChildren())
                and model.state.getProperty (Id::filterText).toString().isEmpty())
                setContent();
        }
    });
}

void TimelinePane::valueTreePropertyChanged (juce::ValueTree& tree, const juce::Identifier& property)
{
    if (events.contains (property))
        events.get (property, tree);
}

void TimelinePane::setContent()
{
    const auto source { model.state.getChildWithName (juce::Identifier { model.state.getProperty (Id::source).toString() }) };
    const auto query { model.state.getProperty (Id::filterText).toString().trim() };

    filteredIndices = getFilteredIndices (source, query, fuzzySlab);
    list.updateContent();

    if (not filteredIndices.empty())
        list.selectRow (juce::jlimit (0, static_cast<int> (filteredIndices.size()) - 1, list.getSelectedRow()));

    resized();
    repaint();
}

std::vector<int> TimelinePane::getFilteredIndices (const juce::ValueTree& source, const juce::String& query, jam::Fuzzy::Slab& slab)
{
    const auto numCommits { source.getNumChildren() };
    const auto queryStd { query.toStdString() };
    std::vector<int> indices;

    if (queryStd.empty())
    {
        indices.reserve (static_cast<size_t> (numCommits));

        for (int i { 0 }; i < numCommits; ++i)
            indices.push_back (i);

        return indices;
    }

    const auto isHex { isHexPrefixQuery (queryStd) };
    const auto queryLower { query.toLowerCase() };
    const auto pattern { jam::Fuzzy::Pattern::parse (queryStd, jam::Fuzzy::CaseMode::smart, true, jam::Fuzzy::Scheme::history) };
    std::vector<std::pair<int, int>> scored;

    for (int i { 0 }; i < numCommits; ++i)
    {
        const auto commit { source.getChild (i) };
        const auto hash { commit.getProperty (Id::id).toString().toLowerCase() };

        if (isHex and hash.startsWith (queryLower))
        {
            scored.push_back ({ shaBoost - i, i });
        }
        else
        {
            const auto haystack { (commit.getProperty (Id::shortHash).toString() + " "
                                 + commit.getProperty (Id::subject).toString() + " "
                                 + commit.getProperty (Id::author).toString() + " "
                                 + commit.getProperty (Id::refs).toString()).toStdString() };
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
        list.selectRow (juce::jlimit (0, static_cast<int> (filteredIndices.size()) - 1, list.getSelectedRow() + delta));
}

bool TimelinePane::isHexPrefixQuery (std::string_view query) noexcept
{
    const auto len { static_cast<int> (query.size()) };

    if (len < minHexPrefix or len > maxHexPrefix)
        return false;

    return std::all_of (query.begin(), query.end(), [] (unsigned char ch) { return std::isxdigit (ch) != 0; });
}
