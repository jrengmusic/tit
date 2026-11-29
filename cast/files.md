## index

+---------+--------------+
| alias   | symbol       |
+=========+==============+
| @string | juce::String |
+---------+--------------+

## files

```
@brief File names titc reads and writes.
```

+---------+----------------------+--------------------+---------------------------------------------------------------------------------------------------------+
| type    | name                 | value              | description                                                                                             |
+=========+======================+====================+=========================================================================================================+
| @string | titcHelp             | `HELP.frame`       | Rendered help text.                                                                                     |
| @string | screenErase          | `erase.frame`      | Screen erase sequence.                                                                                  |
| @string | gitDirectory         | `.git`             | The folder of the repository data.                                                                      |
| @string | indexLock            | `index.lock`       | The lock file of the git index. titc deletes it at start.                                               |
| @string | dirtyOperationMarker | `TIT_DIRTY_OP`     | The marker of a dirty operation in progress.                                                            |
| @string | timeTravelMarker     | `TIT_TIME_TRAVEL`  | The marker of a time travel.                                                                            |
| @string | pinMarker            | `TIT_PIN`          | The marker of a pin.                                                                                    |
| @string | mergeHead            | `MERGE_HEAD`       | The file of a merge in progress.                                                                        |
| @string | rebaseMerge          | `rebase-merge`     | The folder of a rebase in progress.                                                                     |
| @string | rebaseApply          | `rebase-apply`     | The folder of a rebase in progress.                                                                     |
| @string | gitAttributes        | `.gitattributes`   | The attribute file of the repository.                                                                   |
| @string | sshDirectory         | `.ssh`             | The folder of the SSH keys in the home folder.                                                          |
| @string | titcMenu             | `menu.md`          | Menu texts.                                                                                             |
| @string | commitMessage        | `COMMIT_EDITMSG`   | The file in the repository data folder that holds the message of the next commit.                       |
| @string | emptyFile            | `TIT_EMPTY`        | An empty file in the repository data folder, the first path of the comparison for untracked files.      |
| @string | rebaseDirectory      | `TIT_REBASE`       | The folder in the repository data folder that holds the list and the messages of an interactive rebase. |
| @string | rebaseTodo           | `todo`             | The list file of an interactive rebase.                                                                 |
| @string | configDirectory      | `.config/tit`      | The folder of the user files, in the home folder.                                                       |
| @string | titcUser             | `user.md`          | User preferences and key bindings.                                                                      |
| @string | parameters           | `parameters.md`    | Model parameters.                                                                                       |
| @string | panelLayout          | `PanelLayout.html` | Panel layout.                                                                                           |
| @string | viewLayout           | `ViewLayout.html`  | View layout.                                                                                            |
| @string | themesDirectory      | `themes`           | The folder of the theme folders, in the folder of the user files.                                       |
| @string | sshKey               | `TIT_id_rsa`       | The SSH key that the setup wizard makes, in the SSH folder.                                             |
| @string | sshConfig            | `config`           | The SSH configuration file, in the SSH folder.                                                          |
| @string | gitIgnore            | `.gitignore`       | The ignore file of a repository.                                                                        |
| @string | defaultGitIgnore     | `gitignore`        | The default ignore file of a new repository.                                                            |
| @string | dsStore              | `.DS_Store`        | A file of the macOS Finder that a clone folder can hold.                                                |
| @string | appleDouble          | `.AppleDouble`     | A folder of the macOS file sharing that a clone folder can hold.                                        |
| @string | titcLogo             | `tit_logo.svg`     | The TIT logo.                                                                                           |
+---------+----------------------+--------------------+---------------------------------------------------------------------------------------------------------+
