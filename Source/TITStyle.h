#pragma once
#include <JuceHeader.h>
#include "generated/Generated.h"

class TITStyle
{
public:
    static void registerStyle (jam::StyleSheet& style);

    static void drawBracketedShortcut (const jam::StyleSheet& style,
                                       jam::Graphics& g,
                                       juce::Rectangle<int> area,
                                       std::string_view text,
                                       juce::Colour bracketColour,
                                       juce::Colour textColour);

    static void drawListRow (const jam::StyleSheet& style,
                             jam::Graphics& g,
                             juce::Rectangle<int> area,
                             std::string_view text,
                             std::string_view rightText,
                             int rightColourId,
                             bool isSelected,
                             bool isBold);

    static void drawCommitRow (const jam::StyleSheet& style,
                               jam::Graphics& g,
                               juce::Rectangle<int> area,
                               std::string_view prefix,
                               int prefixWidth,
                               int prefixColourId,
                               std::string_view sha,
                               int shaWidth,
                               std::string_view subject,
                               std::string_view rightText,
                               bool isSelected);

    static void drawTextLines (const jam::StyleSheet& style,
                               jam::Graphics& g,
                               juce::Rectangle<int> area,
                               const jam::Strings& lines);

    static void drawCommitHeader (const jam::StyleSheet& style,
                                  jam::Graphics& g,
                                  juce::Rectangle<int> area,
                                  std::string_view sha,
                                  std::string_view text);

    static void drawModal (const jam::StyleSheet& style, jam::Graphics& g, juce::Rectangle<int> bounds, std::string_view title);

    static juce::Rectangle<int> getModalBounds (const jam::StyleSheet& style, juce::Rectangle<int> area);

private:
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (TITStyle)
};
