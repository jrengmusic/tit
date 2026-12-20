#pragma once
#include <jam.h>
#include "generated/Generated.h"

/** @brief TITStyle is a utility class providing static methods for rendering various UI components like brackets, list rows, and commit headers. */
class TITStyle
{
public:
    /**
     * @brief registerStyle registers the current TITStyle with the provided StyleSheet.
     * @param style The stylesheet to register the style into.
     */
    static void registerStyle (jam::StyleSheet& style);

    /**
     * @brief drawBracketedShortcut draws a bracketed shortcut text within the specified area using the given graphics context and colors.
     * @param style The stylesheet to use for drawing.
     * @param g The graphics context for rendering.
     * @param area The rectangular area where the shortcut will be drawn.
     * @param text The text content of the shortcut.
     * @param bracketColour The color for the bracket characters.
     * @param textColour The color for the text content.
     */
    static void drawBracketedShortcut (const jam::StyleSheet& style,
                                       jam::Graphics& g,
                                       jam::Rectangle<int> area,
                                       std::string_view text,
                                       jam::Colour bracketColour,
                                       jam::Colour textColour);

    /**
     * @brief drawListRow draws a single row of a list item with optional right-aligned text and selection styling.
     * @param style The stylesheet to use for drawing.
     * @param g The graphics context for rendering.
     * @param area The rectangular area where the row will be drawn.
     * @param text The primary text content of the row.
     * @param rightText Optional secondary text aligned to the right.
     * @param rightColourId The color ID for the right-aligned text.
     * @param isSelected Boolean flag indicating if the row is selected.
     * @param isBold Boolean flag indicating if the text should be bold.
     */
    static void drawListRow (const jam::StyleSheet& style,
                             jam::Graphics& g,
                             jam::Rectangle<int> area,
                             std::string_view text,
                             std::string_view rightText,
                             int rightColourId,
                             bool isSelected,
                             bool isBold);

    /**
     * @brief drawCommitRow draws a commit row with prefix, SHA, subject, and optional right-aligned text.
     * @param style The stylesheet to use for drawing.
     * @param g The graphics context for rendering.
     * @param area The rectangular area where the row will be drawn.
     * @param prefix The prefix text (e.g., branch name) for the commit.
     * @param prefixWidth The width allocated for the prefix text.
     * @param prefixColourId The color ID for the prefix text.
     * @param sha The SHA hash of the commit.
     * @param shaWidth The width allocated for the SHA text.
     * @param subject The subject line of the commit.
     * @param rightText Optional secondary text aligned to the right.
     * @param isSelected Boolean flag indicating if the row is selected.
     */
    static void drawCommitRow (const jam::StyleSheet& style,
                               jam::Graphics& g,
                               jam::Rectangle<int> area,
                               std::string_view prefix,
                               int prefixWidth,
                               int prefixColourId,
                               std::string_view sha,
                               int shaWidth,
                               std::string_view subject,
                               std::string_view rightText,
                               bool isSelected);

    /**
     * @brief drawTextLines draws multiple lines of text within the specified area using the given stylesheet.
     * @param style The stylesheet to use for drawing.
     * @param g The graphics context for rendering.
     * @param area The rectangular area where the text lines will be drawn.
     * @param lines An array of strings to be rendered as separate lines.
     */
    static void drawTextLines (const jam::StyleSheet& style,
                               jam::Graphics& g,
                               jam::Rectangle<int> area,
                               const jam::Strings& lines);

    /**
     * @brief drawCommitHeader draws a commit header containing the SHA and subject text.
     * @param style The stylesheet to use for drawing.
     * @param g The graphics context for rendering.
     * @param area The rectangular area where the header will be drawn.
     * @param sha The SHA hash of the commit.
     * @param text The subject text of the commit.
     */
    static void drawCommitHeader (const jam::StyleSheet& style,
                                  jam::Graphics& g,
                                  jam::Rectangle<int> area,
                                  std::string_view sha,
                                  std::string_view text);

    /**
     * @brief drawModal draws a modal window with the specified title within the given bounds.
     * @param style The stylesheet to use for drawing.
     * @param g The graphics context for rendering.
     * @param bounds The rectangular bounds of the modal window.
     * @param title The title text displayed on the modal.
     */
    static void drawModal (const jam::StyleSheet& style, jam::Graphics& g, jam::Rectangle<int> bounds, std::string_view title);

    /**
     * @brief getModalBounds calculates and returns the rectangular bounds for a modal window.
     * @param style The stylesheet used to determine sizing.
     * @param area The available area within which the modal should fit.
     * @return A jam::Rectangle<int> representing the calculated bounds for the modal.
     */
    static jam::Rectangle<int> getModalBounds (const jam::StyleSheet& style, jam::Rectangle<int> area);

private:
    JAM_DECLARE_NON_COPYABLE (TITStyle)
};
