/**
 * @file FilesPane.h
 * @brief Stateless collapsible directory-tree file view for the Git History Explorer.
 */

#pragma once
#include <JuceHeader.h>
#include "generated/Generated.h"
#include "TITModel.h"

/**
 * @class FilesPane
 * @brief Projects changed or all tracked files from `TITModel::state` in a compacted `juce::TreeView`.
 */
class FilesPane : public juce::Component,
                  public jam::Model::Component<FilesPane>,
                  private juce::ValueTree::Listener
{
public:
    /**
     * @brief Constructs the files view bound to @p stateToUse.
     * @param stateToUse  Root `TITModel::state` tree.
     */
    explicit FilesPane (juce::ValueTree stateToUse);

    /** @brief Destructor detaching the root `juce::TreeViewItem` and `ValueTree` listener. */
    ~FilesPane() override;

    /**
     * @brief Paints optional State 1 commit header and `[t]` toggle footer.
     * @param g  Target graphics context.
     */
    void paint (juce::Graphics& g) override;

    /** @brief Lays out the `juce::TreeView` between the header and footer hints. */
    void resized() override;

    /**
     * @brief Handles Vim/arrow tree navigation and State 1/2 transitions.
     * @param key  The key press event.
     * @return True when the key press was consumed.
     */
    bool keyPressed (const juce::KeyPress& key) override;
private:
    class FileTreeItem;

    struct FolderEntry
    {
        juce::String name;
        std::map<juce::String, std::unique_ptr<FolderEntry>> folders;
        std::vector<juce::ValueTree> files;
        int addedCount { 0 };
        int modifiedCount { 0 };
        int deletedCount { 0 };
    };

    void valueTreePropertyChanged (juce::ValueTree& tree, const juce::Identifier& property) override;
    void registerEvents();
    void setTree();
    void populateFolder (FolderEntry& folder, juce::TreeViewItem& parentItem);
    void compactSingleChildFolders (FolderEntry& folder);

    int getHeaderRows() const noexcept;

    static constexpr int rowHeight { 1 };

    juce::TreeView tree;
    std::unique_ptr<juce::TreeViewItem> rootItem;
    jam::Fuzzy::Slab fuzzySlab;
    jam::Function::Map<juce::Identifier, jam::Function::pointerCapacity, void (juce::ValueTree&)> events;
    jam::Function::Map<int, jam::Function::pointerCapacity, void ()> navigation;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (FilesPane)
};
