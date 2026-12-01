/**
 * @file ViewerPane.h
 * @brief Right diff, full-file, and metadata viewer `jam::PaneComponent` for the TIT history explorer.
 */

#pragma once
#include <JuceHeader.h>
#include "generated/Generated.h"
#include "ConsoleView.h"
#include "TITModel.h"

/**
 * @class ViewerPane
 * @brief `jam::PaneComponent` leaf that hosts `ConsoleView` (inline diff / full file), `splitEditor` (side-by-side diff), and binary/LFS metadata stubs.
 */
class ViewerPane : public jam::PaneComponent,
                   private juce::ValueTree::Listener
{
public:
    /**
     * @brief Constructs the viewer pane under @p parentState with identity @p uuid.
     * @param modelToUse    Owning `jam::Model` whose `state` holds `patch`, `metadataStub`, and `splitPreviewText`.
     * @param parentState   `MatrixComponent` state tree owning this pane row.
     * @param uuid          Unique pane identifier within `HistoryView`.
     * @param patchGetters  Lock-free PTY getters for the `patch` `ConsoleView`.
     * @param patchEvents   PTY event map for the `patch` `ConsoleView`.
     */
    ViewerPane (jam::Model& modelToUse, juce::ValueTree parentState, jam::UUID uuid,
                jam::Registry::Getters& patchGetters, jam::Registry::Events& patchEvents);

    /** @brief Detaches the `ValueTree` listener from `model.state`. */
    ~ViewerPane() override;

    /**
     * @brief Paints the `jam::PaneComponent` border, rename banner, and centered metadata stub card.
     * @param g  Target graphics context.
     */
    void paint (juce::Graphics& g) override;

    /** @brief Lays out `consoleView` and `splitEditor` inside `getContentBounds()` and publishes `Id::viewerWidth`. */
    void resized() override;

    /**
     * @brief Repaints the focused border and forwards keyboard focus to the active editor child.
     * @param cause  Reason for the focus change.
     */
    void focusGained (juce::Component::FocusChangeType cause) override;

    /**
     * @brief Copies the active short commit hash when left-clicking the top border bar.
     * @param event  Mouse event details.
     */
    void mouseDown (const juce::MouseEvent& event) override;

private:
    /**
     * @brief Dispatches `model.state` property changes through `events`.
     * @param tree      Changed `ValueTree`.
     * @param property  Changed property identifier.
     */
    void valueTreePropertyChanged (juce::ValueTree& tree, const juce::Identifier& property) override;

    /** @brief Populates the `navigation` and `events` dispatch maps. */
    void registerEvents();

    /** @brief Toggles `consoleView` and `splitEditor` visibility from `metadataStub[Id::isActive]` and `Id::splitPreviewText`. */
    void setEditors();

    /**
     * @brief Scrolls `splitEditor` to the next or previous line containing @p needle.
     * @param needle     Case-insensitive search substring (`@@` for hunks or `Id::filterText`).
     * @param direction  Positive for forward, negative for backward.
     */
    void jumpToPattern (const juce::String& needle, int direction);

    static constexpr int metadataCardHeight { 5 };
    ConsoleView consoleView;
    jam::TextEditor splitEditor;
    jam::Function::Map<juce::Identifier, jam::Function::pointerCapacity, void (juce::ValueTree&)> events;
    jam::Function::Map<int, jam::Function::pointerCapacity, void ()> navigation;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (ViewerPane)
};
