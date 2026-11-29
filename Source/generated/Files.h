/*******************************************************************************
                        Codegen Annotated Source of Truth
————————————————————————————————————————————————————————————————————————————————

            ░░████████████░░████████████░░████████████░░████████████
            ░░████  ░░████░░████  ░░████░░████  ░░████    ░░████
            ░░████        ░░████  ░░████░░████            ░░████
            ░░████        ░░████████████░░████████████    ░░████
            ░░████        ░░████  ░░████        ░░████    ░░████
            ░░████  ░░████░░████  ░░████░░████  ░░████    ░░████
            ░░████████████░░████  ░░████░░████████████    ░░████

————————————————————————————————————————————————————————————————————————————————
                         FOR YOUR EYES ONLY, DO NOT EDIT
********************************************************************************/

/**
 * @file Files.h
 * @brief titc's own file names, referenced by the program.
 */

#pragma once

namespace files
{
/*_____________________________________________________________________________*/

/** @brief File names titc reads and writes. */

extern const juce::String titcHelp;            ///< Rendered help text.
extern const juce::String screenErase;         ///< Screen erase sequence.
extern const juce::String gitDirectory;        ///< The folder of the repository data.
extern const juce::String indexLock;           ///< The lock file of the git index. titc deletes it at start.
extern const juce::String dirtyOperationMarker;///< The marker of a dirty operation in progress.
extern const juce::String timeTravelMarker;    ///< The marker of a time travel.
extern const juce::String pinMarker;           ///< The marker of a pin.
extern const juce::String mergeHead;           ///< The file of a merge in progress.
extern const juce::String rebaseMerge;         ///< The folder of a rebase in progress.
extern const juce::String rebaseApply;         ///< The folder of a rebase in progress.
extern const juce::String gitAttributes;       ///< The attribute file of the repository.
extern const juce::String sshDirectory;        ///< The folder of the SSH keys in the home folder.
extern const juce::String titcMenu;            ///< Menu texts.
extern const juce::String commitMessage;       ///< The file in the repository data folder that holds the message of the next commit.
extern const juce::String emptyFile;           ///< An empty file in the repository data folder, the first path of the comparison for untracked files.
extern const juce::String rebaseDirectory;     ///< The folder in the repository data folder that holds the list and the messages of an interactive rebase.
extern const juce::String rebaseTodo;          ///< The list file of an interactive rebase.
extern const juce::String configDirectory;     ///< The folder of the user files, in the home folder.
extern const juce::String titcUser;            ///< User preferences and key bindings.
extern const juce::String parameters;          ///< Model parameters.
extern const juce::String panelLayout;         ///< Panel layout.
extern const juce::String viewLayout;          ///< View layout.
extern const juce::String themesDirectory;     ///< The folder of the theme folders, in the folder of the user files.
extern const juce::String sshKey;              ///< The SSH key that the setup wizard makes, in the SSH folder.
extern const juce::String sshConfig;           ///< The SSH configuration file, in the SSH folder.
extern const juce::String gitIgnore;           ///< The ignore file of a repository.
extern const juce::String defaultGitIgnore;    ///< The default ignore file of a new repository.
extern const juce::String dsStore;             ///< A file of the macOS Finder that a clone folder can hold.
extern const juce::String appleDouble;         ///< A folder of the macOS file sharing that a clone folder can hold.
extern const juce::String titcLogo;            ///< The TIT logo.

/**______________________________END OF NAMESPACE______________________________*/
}// namespace files
