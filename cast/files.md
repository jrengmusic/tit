## files

```
@brief File names tit reads and writes.
```

+----------------------+--------------------+---------------------------------------------------------------------------------------------------------+
| name                 | value              | description                                                                                             |
+======================+====================+=========================================================================================================+
| titHelp              | `HELP.frame`       | Rendered help text.                                                                                     |
| screenErase          | `erase.frame`      | Screen erase sequence.                                                                                  |
| gitDirectory         | `.git`             | The folder of the repository data.                                                                      |
| indexLock            | `index.lock`       | The lock file of the git index. tit deletes it at start.                                                |
| dirtyOperationMarker | `TIT_DIRTY_OP`     | The marker of a dirty operation in progress.                                                            |
| timeTravelMarker     | `TIT_TIME_TRAVEL`  | The marker of a time travel.                                                                            |
| pinMarker            | `TIT_PIN`          | The marker of a pin.                                                                                    |
| mergeHead            | `MERGE_HEAD`       | The file of a merge in progress.                                                                        |
| rebaseMerge          | `rebase-merge`     | The folder of a rebase in progress.                                                                     |
| rebaseApply          | `rebase-apply`     | The folder of a rebase in progress.                                                                     |
| gitAttributes        | `.gitattributes`   | The attribute file of the repository.                                                                   |
| sshDirectory         | `.ssh`             | The folder of the SSH keys in the home folder.                                                          |
| titMenu              | `menu.md`          | Menu texts.                                                                                             |
| commitMessage        | `COMMIT_EDITMSG`   | The file in the repository data folder that holds the message of the next commit.                       |
| emptyFile            | `TIT_EMPTY`        | An empty file in the repository data folder, the first path of the comparison for untracked files.      |
| rebaseDirectory      | `TIT_REBASE`       | The folder in the repository data folder that holds the list and the messages of an interactive rebase. |
| rebaseTodo           | `todo`             | The list file of an interactive rebase.                                                                 |
| configDirectory      | `.config/tit`      | The folder of the user files, in the home folder.                                                       |
| titSettings          | `settings.md`      | User preferences and key bindings.                                                                      |
| parameters           | `parameters.md`    | Model parameters.                                                                                       |
| panelLayout          | `PanelLayout.html` | Panel layout.                                                                                           |
| viewLayout           | `ViewLayout.html`  | View layout.                                                                                            |
| sshKey               | `TIT_id_rsa`       | The SSH key that the setup wizard makes, in the SSH folder.                                             |
| sshConfig            | `config`           | The SSH configuration file, in the SSH folder.                                                          |
| gitIgnore            | `.gitignore`       | The ignore file of a repository.                                                                        |
| defaultGitIgnore     | `gitignore`        | The default ignore file of a new repository.                                                            |
| dsStore              | `.DS_Store`        | A file of the macOS Finder that a clone folder can hold.                                                |
| appleDouble          | `.AppleDouble`     | A folder of the macOS file sharing that a clone folder can hold.                                        |
| titLogo              | `tit_logo.svg`     | The TIT logo.                                                                                           |
+----------------------+--------------------+---------------------------------------------------------------------------------------------------------+
