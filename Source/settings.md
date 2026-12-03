---
version: 0.0.1
---

This file is written with the default values on the first run of tit. Edit a value to change tit. tit reads this file again when it changes. An invalid file gives the default values, and the footer shows the error with its file and line.

## preferences

+-----------------+--------+-------+----------------------------------------------------+
| key             | type   | value | description                                        |
+=================+========+=======+====================================================+
| auto update     | bool   | true  | Refresh the state in the background.               |
| update interval | int    | 5     | Minutes between two refreshes, from 1 to 60.       |
| history count   | int    | 100   | The count of commits in the history cache.         |
+-----------------+--------+-------+----------------------------------------------------+

## keys

+----------------------------+--------+----------+----------------------------------------------------+
| key                        | type   | value    | description                                        |
+============================+========+==========+====================================================+
| quit                       | string | q        | Quit tit.                                         |
| config                     | string | /        | Open the Config menu.                              |
| init                       | string | i        | Initialize repository.                             |
| clone                      | string | c        | Clone repository.                                  |
| init here                  | string | d        | Initialize directory.                              |
| init subdir                | string | s        | Create subdirectory.                               |
| clone here                 | string | 1        | Clone to directory.                                |
| clone subdir               | string | 2        | Create subdirectory.                               |
| switch remote              | string | s        | Switch Remote.                                     |
| branch picker              | string | b        | Branch.                                            |
| preferences                | string | p        | Preferences.                                       |
| preferences increment      | string | =        | Add one minute to the interval.                    |
| preferences decrement      | string | -        | Remove one minute from the interval.               |
| preferences increment ten  | string | +        | Add ten minutes to the interval.                   |
| preferences decrement ten  | string | _        | Remove ten minutes to the interval.                |
| push                       | string | p        | Push to remote.                                    |
| finalize merge             | string | f        | Finalize merge.                                    |
| abort merge                | string | a        | Abort merge.                                       |
| rebase continue            | string | c        | Continue rebase.                                   |
| rebase abort               | string | a        | Abort rebase.                                      |
| commit                     | string | c        | Commit changes.                                    |
| commit push                | string | p        | Commit and push.                                   |
| reset discard changes      | string | x        | Discard all changes.                               |
| force push                 | string | f        | Force push.                                        |
| replace local              | string | X        | Replace local.                                     |
| pull merge                 | string | [        | Pull.                                              |
| dirty pull merge           | string | {        | Pull (save changes).                               |
| add remote                 | string | r        | Add remote; with a remote, pull (rebase).          |
| unpin                      | string | u        | Unpin.                                             |
| view changes               | string | v        | View changes.                                      |
| incoming outgoing          | string | o        | Incoming / outgoing.                               |
| history                    | string | h        | History.                                           |
| time travel return         | string | r        | Return.                                            |
| dirty continue             | string | c        | Reapply changes.                                   |
| dirty abort                | string | a        | Abort and restore.                                 |
| history tab                | string | tab      | Go to the next pane.                               |
| copy hash                  | string | y        | Copy the short hash.                               |
| copy full hash             | string | Y        | Copy the full hash.                                |
| rewind                     | string | ctrl+r   | Rewind to the selected commit.                     |
| search history             | string | /        | Search the history.                                |
| function history           | string | F        | Show the history of one function of the file.      |
| time travel                | string | return   | Time travel to the selected commit.                |
| pin                        | string | p        | Pin the branch at the selected commit.             |
| pane left                  | string | ctrl+h   | Focus left pane.                                   |
| pane right                 | string | ctrl+l   | Focus right pane.                                  |
| history focus next         | string | ctrl+w w | Cycle focus between panes in History Explorer.     |
| history shrink left        | string | ctrl+w < | Shrink left pane by 4 columns.                     |
| history grow left          | string | ctrl+w > | Grow left pane by 4 columns.                       |
| history reset split        | string | ctrl+w = | Reset History Explorer split to 50/50.             |
| history zoom               | string | z        | Toggle 100% zoom on focused History pane.          |
| history toggle all files   | string | t        | Toggle Changed Files and All Files in Files pane.  |
| history toggle full file   | string | v        | Toggle Diff and Full File in Viewer pane.          |
| history toggle split diff  | string | s        | Toggle Split Diff and Inline Diff in Viewer pane.  |
| history toggle whitespace  | string | w        | Toggle ignore whitespace in Viewer diff.           |
| history toggle compare     | string | c        | Toggle Compare-With-Current in History Explorer.   |
| history file history       | string | H        | Filter Timeline to selected file history.          |
| history commit details     | string | K        | Open Commit Details modal.                         |
| history help               | string | ?        | Open History Explorer Help modal.                  |
| history copy commit        | string | yc       | Copy full commit message to clipboard.             |
| history next hunk          | string | ]c       | Jump to next diff hunk in Viewer.                  |
| history prev hunk          | string | [c       | Jump to previous diff hunk in Viewer.              |
| history next match         | string | n        | Jump to next search match in Viewer.               |
| history prev match         | string | N        | Jump to previous search match in Viewer.           |
| history top                | string | gg       | Jump to top of focused History pane.               |
| history bottom             | string | G        | Jump to bottom of focused History pane.            |
| history half page down     | string | ctrl+d   | Scroll half page down in focused History pane.     |
| history half page up       | string | ctrl+u   | Scroll half page up in focused History pane.       |
| rebase interactive         | string | i        | Rewrite the unpushed commits.                      |
| search submit              | string | return   | Start the request.                                 |
| conflict space             | string | spacebar | Choose this version for the file.                  |
| conflict enter             | string | return   | Resolve with the chosen versions.                  |
| branch picker enter        | string | return   | Switch to the branch.                              |
| branch picker add          | string | a        | Add a branch.                                      |
| branch picker merge        | string | m        | Merge the branch into the current branch.          |
| branch picker delete       | string | x        | Delete the branch.                                 |
| branch picker rebase       | string | r        | Rebase the current branch onto the branch.         |
| new branch name submit     | string | return   | Create the branch.                                 |
| rebase squash              | string | s        | Squash into the commit before.                     |
| rebase fixup               | string | f        | Fixup into the commit before.                      |
| rebase reword              | string | r        | Change the message.                                |
| rebase drop                | string | d        | Drop the commit.                                   |
| rebase move down           | string | J        | Move the commit down.                              |
| rebase move up             | string | K        | Move the commit up.                                |
| rebase apply               | string | return   | Apply the list.                                    |
| reword submit              | string | return   | Keep the message.                                  |
| initial branch name submit | string | return   | Initialize the repository.                         |
| repository name submit     | string | return   | Create the folder.                                 |
| repository url submit      | string | return   | Clone the repository.                              |
| remote url submit          | string | return   | Set the remote.                                    |
| email submit               | string | return   | Make the SSH key.                                  |
| setup wizard enter         | string | return   | Continue the setup wizard.                         |
| cancel                     | string | escape              | Stop, close, or go back.                           |
| input submit               | string | return              | Submit the text.                                   |
| split line                 | string | shift+return ctrl+j | Insert a newline in the editor.                    |
| default mode               | string | escape              | Leave visual mode.                                 |
| insert before              | string | i                   | Insert before the cursor.                          |
| insert after               | string | a                   | Insert after the cursor.                           |
| insert line start          | string | I        | Insert at the start of the line.                   |
| insert line end            | string | A        | Insert at the end of the line.                     |
| open line below            | string | o        | Open a line below.                                 |
| open line above            | string | O        | Open a line above.                                 |
| delete action              | string | d        | Delete.                                            |
| change                     | string | c        | Change.                                            |
| delete character           | string | x        | Delete the character.                              |
| paste after                | string | p        | Paste after the cursor.                            |
| paste before               | string | P        | Paste before the cursor.                           |
| undo                       | string | u        | Undo.                                              |
| redo                       | string | ctrl+r   | Redo.                                              |
+----------------------------+--------+----------+----------------------------------------------------+
