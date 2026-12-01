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
     * @brief Returns the minimum TUI scrollbar thumb size in cells (`1`).
     * @param scrollbar  Target scrollbar.
     * @return Minimum thumb size of `1` cell.
     */
    int getMinimumScrollbarThumbSize (juce::ScrollBar& scrollbar) override;

    /**
     * @brief Paints a 1-cell TUI scrollbar track and thumb.
     * @param g                    Target graphics context.
     * @param scrollbar            Target scrollbar.
     * @param x                    Track left coordinate in cells.
     * @param y                    Track top coordinate in cells.
     * @param width                Track width in cells.
     * @param height               Track height in cells.
     * @param isScrollbarVertical  True for a vertical scrollbar.
     * @param thumbStartPosition   Thumb leading coordinate in cells.
     * @param thumbSize            Thumb extent in cells.
     * @param isMouseOver          True when the pointer hovers the scrollbar.
     * @param isMouseDown          True when the thumb is pressed.
     */
    void drawScrollbar (juce::Graphics& g, juce::ScrollBar& scrollbar, int x, int y, int width, int height,
                        bool isScrollbarVertical, int thumbStartPosition, int thumbSize,
                        bool isMouseOver, bool isMouseDown) override;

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
