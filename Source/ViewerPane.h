/**
 * @file ViewerPane.h
 * @brief Stateless ANSI diff, full-file, and binary/large metadata stub view.
 */

#pragma once
#include <JuceHeader.h>
#include "generated/Generated.h"
#include "ConsoleView.h"
#include "TITModel.h"

/**
 * @class ViewerPane
 * @brief Projects Split/Inline diffs, full files, and binary/large metadata stubs from `TITModel::state`.
 */
class ViewerPane : public juce::Component,
                   public jam::Model::Component<ViewerPane>,
                   private juce::ValueTree::Listener
{
public:
    /**
     * @brief Constructs the viewer bound to @p stateToUse and @p patchGetters / @p patchEvents.
     * @param stateToUse    Root `TITModel::state` tree.
     * @param patchGetters  Getter registry of `TITGitProcessor::patch`.
     * @param patchEvents   Event registry of `TITGitProcessor::patch`.
     */
    ViewerPane (juce::ValueTree stateToUse, jam::Registry::Getters& patchGetters, jam::Registry::Events& patchEvents);

    /** @brief Destructor detaching the `ValueTree` listener. */
    /** @brief Destructor detaching the `ValueTree` listener. */
    ~ViewerPane() override;
    /**
     * @brief Paints optional rename banner and binary/large metadata stub card.
     * @param g  Target graphics context.
     */
    void paint (juce::Graphics& g) override;

    /** @brief Lays out the active viewer editor and publishes `Id::viewerWidth` to `state`. */
    void resized() override;

    /**
     * @brief Forwards keyboard focus to the visible viewer editor.
     * @param cause  Reason for the focus change.
     */
    void focusGained (FocusChangeType cause) override;

    /**
     * @brief Copies the active commit short SHA when clicking the header line.
     * @param event  Mouse event in local coordinates.
     */
    void mouseDown (const juce::MouseEvent& event) override;
private:
    void valueTreePropertyChanged (juce::ValueTree& tree, const juce::Identifier& property) override;
    void registerEvents();
    void setEditors();
    void jumpToPattern (const juce::String& needle, int direction);

    static constexpr int metadataCardHeight { 5 };
    ConsoleView consoleView;
    jam::TextEditor splitEditor;
    jam::Function::Map<juce::Identifier, jam::Function::pointerCapacity, void (juce::ValueTree&)> events;
    jam::Function::Map<int, jam::Function::pointerCapacity, void ()> navigation;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (ViewerPane)
};
