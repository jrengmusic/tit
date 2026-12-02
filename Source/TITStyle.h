/**
 * @file TITStyle.h
 * @brief Terminal LookAndFeel for TIT header labels and `ConsoleDocument` LAF materialisation.
 */

#pragma once
#include <JuceHeader.h>
#include "generated/Generated.h"
#include "ConsoleDocument.h"

/**
 * @class TITStyle
 * @brief Stateless `jam::StyleTerminal` subclass that colours header/footer labels and console token runs from `style.css`.
 */
class TITStyle : public jam::StyleTerminal
{
public:
    /**
     * @brief Constructs the style bound to the root `TITModel` state tree.
     * @param stateToUse  Root `juce::ValueTree` read for active mode and git state.
     */
    explicit TITStyle (juce::ValueTree stateToUse);

    /** @brief Default destructor. */
    ~TITStyle() override = default;

    /**
     * @brief Paints header and footer labels using semantic git-state colour IDs.
     * @param g      Target graphics context.
     * @param label  Label to draw.
     */
    void drawLabel (juce::Graphics& g, juce::Label& label) override;
    /**
     * @brief Paints a bracketed shortcut hint (`[K: ...]` or `[t] ...`) with the key bold in `popupMenuShortcutTextColourId`.
     * @param g              Target graphics context.
     * @param area           Target bounds in rendering-context units.
     * @param text           Bracketed hint string.
     * @param bracketColour  Colour for brackets and trailing punctuation.
     * @param textColour     Colour for the trailing description text.
     */
    void drawBracketedShortcut (juce::Graphics& g,
                                juce::Rectangle<int> area,
                                const juce::String& text,
                                juce::Colour bracketColour,
                                juce::Colour textColour) const;
    /**
     * @brief Paints a two-column list row with optional right-aligned status badge.
     * @param g              Target graphics context.
     * @param area           Row bounds in cells excluding scrollbar gap.
     * @param text           Primary left-aligned label.
     * @param rightText      Optional right-aligned badge or attribute.
     * @param rightColourId  Semantic colour ID for @p rightText when unselected.
     * @param isSelected     True when the row is actively selected and focused.
     * @param isBold         True to render @p text in the bold monospace font.
     */
    void drawListRow (juce::Graphics& g,
                      juce::Rectangle<int> area,
                      const juce::String& text,
                      const juce::String& rightText,
                      int rightColourId,
                      bool isSelected,
                      bool isBold) const;

    /**
     * @brief Paints a commit-list row with optional prefix column, SHA column, subject, and right tag.
     * @param g               Target graphics context.
     * @param area            Row bounds in cells excluding scrollbar gap.
     * @param prefix          Optional leading column text (such as a rebase action).
     * @param prefixWidth     Width in cells reserved for @p prefix, or `0` when omitted.
     * @param prefixColourId  Semantic colour ID for @p prefix when unselected.
     * @param sha             Short commit hash text.
     * @param shaWidth        Width in cells reserved for @p sha.
     * @param subject         Primary commit subject line.
     * @param rightText       Optional right-aligned metadata tag.
     * @param isSelected      True when the row is actively selected and focused.
     */
    void drawCommitRow (juce::Graphics& g,
                        juce::Rectangle<int> area,
                        const juce::String& prefix,
                        int prefixWidth,
                        int prefixColourId,
                        const juce::String& sha,
                        int shaWidth,
                        const juce::String& subject,
                        const juce::String& rightText,
                        bool isSelected) const;

    /**
     * @brief Paints vertical text lines with index `0` styled as a bold section title.
     * @param g      Target graphics context.
     * @param area   Padded content bounds in cells.
     * @param lines  Ordered lines to render top-to-bottom.
     */
    void drawTextLines (juce::Graphics& g,
                        juce::Rectangle<int> area,
                        const juce::StringArray& lines) const;


    /**
     * @brief Paints a single-line commit summary header with bold hash and regular subject/metadata.
     * @param g     Target graphics context.
     * @param area  Header row bounds in cells.
     * @param sha   Short commit hash (omitted when empty).
     * @param text  Subject and metadata text rendered to the right of @p sha.
     */
    void drawCommitHeader (juce::Graphics& g,
                           juce::Rectangle<int> area,
                           const juce::String& sha,
                           const juce::String& text) const;
    /**
     * @brief Materialises syntax-tinted `jam::AttributedGraphics` runs for plain console lines while in console mode.
     * @param line   Line element holding `Id::cells`, `Id::advances`, and `Id::row`.
     * @param left   Left content offset in pixels.
     * @param width  Available line width in pixels.
     * @param scale  Display scale factor.
     * @return Materialised graphics in console mode, or empty for all other views.
     */
    std::optional<jam::AttributedGraphics> getLineGraphics (const jam::Document::Element& line, float left, float width, float scale) const override;

private:
    /**
     * @brief Maps one `ConsoleDocument` token to its `map::ColourId::console*ColourId`.
     * @param token  Parsed document token.
     * @return CSS colour ID, or `0` when the token uses the default text colour.
     */
    static int getTokenColourId (const jam::Document::Token& token);

    /**
     * @brief Tokenizes one wrapped row and appends tinted `jam::GlyphArrangement::Run` entries to @p graphics.
     * @param graphics  Destination attributed graphics receiving runs.
     * @param cells     Line cells read in place without copying.
     * @param advances  Pre-measured per-cell advances.
     * @param rowSpan   Cell range of the wrapped row.
     * @param indent    Left indent in pixels.
     * @param rowTop    Vertical offset of the row in pixels.
     * @param right     Right edge for filled rows.
     * @param isFilled  True when the row fills to @p right.
     */
    void addTokenRuns (jam::AttributedGraphics& graphics, const jam::AttributedString& cells, const jam::Document::Numbers& advances,
                       juce::Range<int> rowSpan, float indent, float rowTop, float right, bool isFilled) const;

    juce::ValueTree state;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (TITStyle)
};
