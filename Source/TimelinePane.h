/**
 * @file TimelinePane.h
 * @brief Stateless virtualized commit timeline component for the Git History Explorer.
 */

#pragma once
#include <JuceHeader.h>
#include "generated/Generated.h"

/**
 * @class TimelinePane
 * @brief Projects the active branch commit timeline from `TITModel::state` with `jam_fuzzy` filtering.
 */
class TimelinePane : public juce::Component,
                     public jam::Model::Component<TimelinePane>,
                     private juce::ListBoxModel,
                     private juce::ValueTree::Listener
{
public:
    /**
     * @brief Constructs the timeline view bound to @p stateToUse.
     * @param stateToUse  Root `TITModel::state` tree.
     */
    explicit TimelinePane (juce::ValueTree stateToUse);

    /** @brief Destructor detaching the `ValueTree` listener. */
    ~TimelinePane() override;

    /**
     * @brief Paints optional file-history banner and empty-state text.
     * @param g  Target graphics context.
     */
    void paint (juce::Graphics& g) override;

    /** @brief Lays out the `juce::ListBox` inside the pane area. */
    void resized() override;

    /**
     * @brief Handles Vim/arrow navigation and inspect transitions.
     * @param key  The key press event.
     * @return True when the key press was consumed.
     */
    bool keyPressed (const juce::KeyPress& key) override;
private:
    int getNumRows() override;
    void paintListBoxItem (int rowNumber, juce::Graphics& g, int width, int height, bool rowIsSelected) override;
    void selectedRowsChanged (int lastRowSelected) override;
    void listBoxItemClicked (int row, const juce::MouseEvent& event) override;
    void returnKeyPressed (int lastRowSelected) override;
    void valueTreePropertyChanged (juce::ValueTree& tree, const juce::Identifier& property) override;

    void registerEvents();
    void setContent();
    void moveSelection (int delta);
    static bool isHexPrefixQuery (std::string_view query) noexcept;

    static constexpr int rowHeight { 1 };
    static constexpr int shaWidth { 7 };
    static constexpr int minHexPrefix { 4 };
    static constexpr int maxHexPrefix { 40 };
    static constexpr int shaBoost { 100000 };

    juce::ListBox list { {}, this };
    std::vector<int> filteredIndices;
    jam::Fuzzy::Slab fuzzySlab;
    jam::Function::Map<juce::Identifier, jam::Function::pointerCapacity, void (juce::ValueTree&)> events;
    jam::Function::Map<int, jam::Function::pointerCapacity, void ()> navigation;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (TimelinePane)
};
