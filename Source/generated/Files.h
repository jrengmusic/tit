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
 * @brief tit's own file names, referenced by the program.
 */

#pragma once

namespace files
{
/*_____________________________________________________________________________*/

/** @brief File names tit reads and writes. */

extern const jam::Identifier titHelp;             ///< Rendered help text.
extern const jam::Identifier screenErase;         ///< Screen erase sequence.
extern const jam::Identifier gitDirectory;        ///< The folder of the repository data.
extern const jam::Identifier indexLock;           ///< The lock file of the git index. tit deletes it at start.
extern const jam::Identifier dirtyOperationMarker;///< The marker of a dirty operation in progress.
extern const jam::Identifier timeTravelMarker;    ///< The marker of a time travel.
extern const jam::Identifier pinMarker;           ///< The marker of a pin.
extern const jam::Identifier mergeHead;           ///< The file of a merge in progress.
extern const jam::Identifier rebaseMerge;         ///< The folder of a rebase in progress.
extern const jam::Identifier rebaseApply;         ///< The folder of a rebase in progress.
extern const jam::Identifier gitAttributes;       ///< The attribute file of the repository.
extern const jam::Identifier sshDirectory;        ///< The folder of the SSH keys in the home folder.
extern const jam::Identifier titMenu;             ///< Menu texts.
extern const jam::Identifier commitMessage;       ///< The file in the repository data folder that holds the message of the next commit.
extern const jam::Identifier emptyFile;           ///< An empty file in the repository data folder, the first path of the comparison for untracked files.
extern const jam::Identifier rebaseDirectory;     ///< The folder in the repository data folder that holds the list and the messages of an interactive rebase.
extern const jam::Identifier rebaseTodo;          ///< The list file of an interactive rebase.
extern const jam::Identifier configDirectory;     ///< The folder of the user files, in the home folder.
extern const jam::Identifier titSettings;         ///< User preferences and key bindings.
extern const jam::Identifier parameters;          ///< Model parameters.
extern const jam::Identifier panelLayout;         ///< Panel layout.
extern const jam::Identifier viewLayout;          ///< View layout.
extern const jam::Identifier sshKey;              ///< The SSH key that the setup wizard makes, in the SSH folder.
extern const jam::Identifier sshConfig;           ///< The SSH configuration file, in the SSH folder.
extern const jam::Identifier gitIgnore;           ///< The ignore file of a repository.
extern const jam::Identifier defaultGitIgnore;    ///< The default ignore file of a new repository.
extern const jam::Identifier dsStore;             ///< A file of the macOS Finder that a clone folder can hold.
extern const jam::Identifier appleDouble;         ///< A folder of the macOS file sharing that a clone folder can hold.
extern const jam::Identifier titLogo;             ///< The TIT logo.

/**______________________________END OF NAMESPACE______________________________*/
}// namespace files
