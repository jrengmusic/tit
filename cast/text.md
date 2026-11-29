## diagnostics

```
@brief titc message texts, emitted verbatim when a run fails.
```

+-----------------+----------------+----------------------------------------------+
| name            | value          | description                                  |
+=================+================+==============================================+
| failFlagUnknown | `unknown flag` | An argument that is not --help or --version. |
+-----------------+----------------+----------------------------------------------+

## header

```
@brief Texts of the header.
```

+-----------------------+-----------------------------------------------------------+-------------+
| name                  | value                                                     | description |
+=======================+===========================================================+=============+
| directoryMark         | `📁`                                                      |             |
| noRemote              | `🔌 NO REMOTE`                                            |             |
| remoteMark            | `🔗`                                                      |             |
| branchMark            | `🌿`                                                      |             |
| notAvailable          | `N/A`                                                     |             |
| separator             | `─`                                                       |             |
| lfs                   | `LFS`                                                     |             |
| lfsNotReady           | `LFS ⚠️`                                                  |             |
| clean                 | `✅ Clean`                                                |             |
| cleanDescription      | `No local changes`                                        |             |
| dirty                 | `📝 Dirty`                                                |             |
| dirtyDescription      | `Local changes present`                                   |             |
| modifiedMark          | `●`                                                       |             |
| timelineNone          | `🔌 N/A`                                                  |             |
| inSync                | `🔗 In sync`                                              |             |
| inSyncDescription     | `In sync with remote`                                     |             |
| ahead                 | `🌍 Local ahead`                                          |             |
| aheadDescription      | `commit(s) ahead`                                         |             |
| behind                | `🪐 Local behind`                                         |             |
| behindDescription     | `commit(s) behind`                                        |             |
| diverged              | `💥 Diverged`                                             |             |
| noRemoteDescription   | `No remote configured.`                                   |             |
| aheadMark             | `⬆`                                                       |             |
| behindMark            | `⬇`                                                       |             |
| divergedAheadMark     | `↑`                                                       |             |
| divergedBehindMark    | `↓`                                                       |             |
| ready                 | `🟢 READY`                                                |             |
| notRepo               | `🔴 NOT REPO`                                             |             |
| conflicted            | `⚡ CONFLICTED`                                           |             |
| merging               | `🔀 MERGING`                                              |             |
| rebasing              | `🔄 REBASING`                                             |             |
| dirtyOperation        | `⚡ DIRTY OP`                                             |             |
| timeTravel            | `🌀 TIME TRAVEL`                                          |             |
| detached              | `DETACHED`                                                |             |
| detachedAt            | `DETACHED @`                                              |             |
| pinnedAt              | `PINNED @`                                                |             |
| viewingCommit         | `Viewing commit from`                                     |             |
| commitDateFormat      | `%b %d, %Y`                                               |             |
| notOnBranch           | `Not on a branch. Select 'Return to branch' to continue.` |             |
| spinnerFrames         | `⠋⠙⠹⠸⠼⠴⠦⠧⠇⠏`                                              |             |
| syncing               | `Syncing...`                                              |             |
| checkingLocalState    | `Checking local state...`                                 |             |
| fetchingRemoteUpdates | `Fetching remote updates...`                              |             |
+-----------------------+-----------------------------------------------------------+-------------+

## footer

```
@brief Texts of the footer and of the console.
```

+-----------------------+---------------------------------------------------------------------------------------------------------+-------------+
| name                  | value                                                                                                   | description |
+=======================+=========================================================================================================+=============+
| quitConfirm           | `Press Ctrl+C again to quit (2s timeout)`                                                               |             |
| clearConfirm          | `Press ESC again to clear input (2s timeout)`                                                           |             |
| operationInProgress   | `Operation in progress. Please wait for completion.`                                                    |             |
| commitMessageEmpty    | `Commit message cannot be empty`                                                                        |             |
| aborted               | `Operation aborted by user`                                                                             |             |
| tooSmall              | `Terminal too small. Resize to >= 70 × 20.`                                                             |             |
| consoleRunning        | `↑↓ scroll  │  Esc abort`                                                                               |             |
| consoleComplete       | `↑↓ scroll  │  Esc back`                                                                                |             |
| confirmation          | `←→ select  │  Enter confirm  │  Esc cancel`                                                            |             |
| input                 | `Enter submit  │  Esc back`                                                                             |             |
| history               | `↑↓ navigate  │  Enter time travel  │  y copy hash  │  Tab details  │  Esc back`                        |             |
| readingText           | `↑↓ scroll  │  v visual  │  Tab commits  │  Esc back`                                                   |             |
| search                | `Search history:`                                                                                       |             |
| functionHistory       | `Function history:`                                                                                     |             |
| marked                | `Marked: %s → %s`                                                                                       |             |
| conflictFiles         | `↑↓ navigate  │  Tab versions  │  Enter resolve  │  Esc abort`                                          |             |
| conflictVersion       | `↑↓ scroll  │  Space choose  │  Tab next  │  Enter resolve  │  Esc abort`                               |             |
| branchPickerCurrent   | `↑↓ navigate  │  a add  │  Tab details  │  Esc cancel`                                                  |             |
| branchPickerOther     | `↑↓ navigate  │  a add  │  m merge from  │  r rebase onto  │  x delete  │  Enter switch  │  Esc cancel` |             |
| rebaseList            | `s squash  │  f fixup  │  r reword  │  d drop  │  J K move  │  Enter apply  │  Esc cancel`              |             |
| pushedCommits         | `Pushed commits cannot be rebased`                                                                      |             |
| noUnpushedCommits     | `No unpushed commits to rewrite`                                                                        |             |
| commitFirst           | `Commit or discard changes first`                                                                       |             |
| branchNameEmpty       | `Branch name cannot be empty`                                                                           |             |
| remoteUnreachable     | `Remote unreachable — showing cached state`                                                             |             |
| lfsInstalled          | `LFS filters installed automatically`                                                                   |             |
| lfsMissing            | `This project uses LFS. Install git-lfs for full functionality.`                                        |             |
| preferences           | `↑↓ navigate  │  Space toggle  │  =/- ± 1min  │  +/_ ± 10min  │  Esc back`                              |             |
| initializingRepo      | `Initializing repository...`                                                                            |             |
| queryingDefaultBranch | `Querying remote default branch...`                                                                     |             |
| fetchingRemote        | `Fetching from remote...`                                                                               |             |
| settingUpstream       | `Setting upstream tracking...`                                                                          |             |
| remoteAdded           | `Remote added`                                                                                          |             |
| remoteUrlUpdated      | `Remote URL updated successfully`                                                                       |             |
| remoteRemoved         | `Remote removed successfully`                                                                           |             |
| repositoryInitialized | `Repository initialized with branch '%s'`                                                               |             |
+-----------------------+---------------------------------------------------------------------------------------------------------+-------------+

## confirmation

```
@brief Texts of the confirmation dialogs.
```

+---------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-------------+
| name                                  | value                                                                                                                                                                                                            | description |
+=======================================+==================================================================================================================================================================================================================+=============+
| forcePushTitle                        | `Force Push Confirmation`                                                                                                                                                                                        |             |
| forcePushExplanation                  | `This will force push to remote, overwriting remote history.\n\nAny commits on the remote that you don't have locally will be permanently lost.\n\nContinue?`                                                    |             |
| forcePushYes                          | `Force push`                                                                                                                                                                                                     |             |
| forcePushNo                           | `Cancel`                                                                                                                                                                                                         |             |
| hardResetTitle                        | `Replace Local Confirmation`                                                                                                                                                                                     |             |
| hardResetExplanation                  | `This will discard all local changes and commits, resetting to match the remote exactly.\n\nAll uncommitted changes and untracked files will be permanently lost.\n\nContinue?`                                  |             |
| hardResetYes                          | `Reset to remote`                                                                                                                                                                                                |             |
| hardResetNo                           | `Cancel`                                                                                                                                                                                                         |             |
| pullMergeTitle                        | `Pull from remote?`                                                                                                                                                                                              |             |
| pullMergeExplanation                  | `This will merge remote changes into your local branch.\n\nIf both branches modified the same files, conflicts may occur.\nYou'll be able to resolve them interactively.`                                        |             |
| pullMergeYes                          | `Proceed`                                                                                                                                                                                                        |             |
| pullMergeNo                           | `Cancel`                                                                                                                                                                                                         |             |
| pullMergeDivergedTitle                | `Pull diverged branches?`                                                                                                                                                                                        |             |
| pullMergeDivergedExplanation          | `Your branches have diverged (both have new commits).\n\nThis will merge remote changes into your local branch.\n\nIf both branches modified the same files, conflicts may occur.`                               |             |
| pullMergeDivergedYes                  | `Proceed`                                                                                                                                                                                                        |             |
| pullMergeDivergedNo                   | `Cancel`                                                                                                                                                                                                         |             |
| discardChangesRemoteChoiceTitle       | `Discard Changes (Remote Available)`                                                                                                                                                                             |             |
| discardChangesRemoteChoiceExplanation | `You have uncommitted changes. How would you like to reset?\n\n• Reset to HEAD: Discards uncommitted changes, keeps local commits.\n• Reset to Remote: Discards EVERYTHING (commits & changes) to match remote.` |             |
| discardChangesRemoteChoiceYes         | `Reset to HEAD`                                                                                                                                                                                                  |             |
| discardChangesRemoteChoiceNo          | `Reset to remote`                                                                                                                                                                                                |             |
| discardChangesLocalTitle              | `Discard Changes`                                                                                                                                                                                                |             |
| discardChangesLocalExplanation        | `This will discard all uncommitted changes and untracked files.\n\nYour local commits will be preserved.\n\nContinue?`                                                                                           |             |
| discardChangesLocalYes                | `Discard changes`                                                                                                                                                                                                |             |
| discardChangesLocalNo                 | `Cancel`                                                                                                                                                                                                         |             |
| rewindTitle                           | `DESTRUCTIVE OPERATION`                                                                                                                                                                                          |             |
| rewindExplanation                     | `This will discard all commits after %s.\nAny uncommitted changes will be lost.\n\nAre you sure you want to continue?`                                                                                           |             |
| rewindYes                             | `Rewind`                                                                                                                                                                                                         |             |
| rewindNo                              | `Cancel`                                                                                                                                                                                                         |             |
| dirtyPullTitle                        | `Save your changes?`                                                                                                                                                                                             |             |
| dirtyPullExplanation                  | `You have uncommitted changes. To pull, they must be temporarily saved.\n\nAfter the pull, we'll try to reapply them.\n(This may cause conflicts if the changes overlap.)`                                       |             |
| dirtyPullYes                          | `Save changes`                                                                                                                                                                                                   |             |
| dirtyPullNo                           | `Discard changes`                                                                                                                                                                                                |             |
| timeTravelTitle                       | `Time Travel Confirmation`                                                                                                                                                                                       |             |
| timeTravelExplanation                 | `%s\n\n%s\n\nExplore in read-only mode?`                                                                                                                                                                         |             |
| timeTravelYes                         | `Time travel`                                                                                                                                                                                                    |             |
| timeTravelNo                          | `Cancel`                                                                                                                                                                                                         |             |
| timeTravelReturnTitle                 | `Return to %s`                                                                                                                                                                                                   |             |
| timeTravelReturnExplanation           | `Any changes you made while time traveling will be STASHED (not discarded).\n\nYour original work (if any) will be restored.\n\nUse 'git stash apply stash@{0}' later to restore time travel changes.`           |             |
| timeTravelReturnYes                   | `Return`                                                                                                                                                                                                         |             |
| timeTravelReturnNo                    | `Cancel`                                                                                                                                                                                                         |             |
| stashNotFoundTitle                    | `Stash Not Found`                                                                                                                                                                                                |             |
| stashNotFoundExplanation              | `Original stash %s was manually dropped. Continue without restoring stash?`                                                                                                                                      |             |
| stashNotFoundYes                      | `Continue`                                                                                                                                                                                                       |             |
| stashNotFoundNo                       | `Cancel`                                                                                                                                                                                                         |             |
| timeTravelReturnDirtyTitle            | `Return to %s with uncommitted changes`                                                                                                                                                                          |             |
| timeTravelReturnDirtyExplanation      | `You have changes during time travel. Choose action:\n(Press ESC to cancel)`                                                                                                                                     |             |
| timeTravelReturnDirtyYes              | `Merge changes`                                                                                                                                                                                                  |             |
| timeTravelReturnDirtyNo               | `Discard changes`                                                                                                                                                                                                |             |
| timeTravelReturnDirtyStash            | `Stash changes`                                                                                                                                                                                                  |             |
| branchSwitchDirtyTitle                | `Switch to %s with uncommitted changes?`                                                                                                                                                                         |             |
| branchSwitchDirtyExplanation          | `You have uncommitted changes. Choose action:\n(ESC to cancel)`                                                                                                                                                  |             |
| branchSwitchDirtyYes                  | `Stash changes`                                                                                                                                                                                                  |             |
| branchSwitchDirtyNo                   | `Discard changes`                                                                                                                                                                                                |             |
| branchDeleteTitle                     | `Delete branch %s?`                                                                                                                                                                                              |             |
| branchDeleteExplanation               | `This cannot be undone. Force delete will drop unmerged commits on this branch.`                                                                                                                                 |             |
| branchDeleteYes                       | `Delete`                                                                                                                                                                                                         |             |
| branchDeleteNo                        | `Cancel`                                                                                                                                                                                                         |             |
| mergeBranchTitle                      | `Merge branch?`                                                                                                                                                                                                  |             |
| mergeBranchExplanation                | `This will merge %s into %s.\n\nConflicts will be handled if they occur.\nBoth branches remain intact.`                                                                                                          |             |
| mergeBranchYes                        | `Merge`                                                                                                                                                                                                          |             |
| mergeBranchNo                         | `Cancel`                                                                                                                                                                                                         |             |
| mergeBranchDirtyTitle                 | `Uncommitted changes`                                                                                                                                                                                            |             |
| mergeBranchDirtyExplanation           | `You have uncommitted changes.\n\nTo merge, they must be temporarily stashed.\nAfter the merge, they'll be reapplied.\n\n(This may cause conflicts if changes overlap.)`                                         |             |
| mergeBranchDirtyYes                   | `Stash and merge`                                                                                                                                                                                                |             |
| mergeBranchDirtyNo                    | `Cancel`                                                                                                                                                                                                         |             |
| pinTitle                              | `Pin Confirmation`                                                                                                                                                                                               |             |
| pinExplanation                        | `This will move %s to commit %s.\n\nThe commits after it stay safe. Unpin returns the branch to where it is now.\n\nYou cannot commit while pinned.\n\nPin here?`                                                |             |
| pinYes                                | `Pin`                                                                                                                                                                                                            |             |
| pinNo                                 | `Cancel`                                                                                                                                                                                                         |             |
| pinDirtyTitle                         | `Save your changes?`                                                                                                                                                                                             |             |
| pinDirtyExplanation                   | `You have uncommitted changes. To pin, they must be temporarily saved.\n\nAfter the pin, we'll try to reapply them.\n(This may cause conflicts if the changes overlap.)`                                         |             |
| pinDirtyYes                           | `Save changes`                                                                                                                                                                                                   |             |
| pinDirtyNo                            | `Discard changes`                                                                                                                                                                                                |             |
| unpinTitle                            | `Unpin?`                                                                                                                                                                                                         |             |
| unpinExplanation                      | `This will return %s to commit %s, where it was before the pin.\n\nContinue?`                                                                                                                                    |             |
| unpinYes                              | `Unpin`                                                                                                                                                                                                          |             |
| unpinNo                               | `Cancel`                                                                                                                                                                                                         |             |
| unpinDirtyTitle                       | `Save your changes?`                                                                                                                                                                                             |             |
| unpinDirtyExplanation                 | `You have uncommitted changes. To unpin, they must be temporarily saved.\n\nAfter the unpin, we'll try to reapply them.\n(This may cause conflicts if the changes overlap.)`                                     |             |
| unpinDirtyYes                         | `Save changes`                                                                                                                                                                                                   |             |
| unpinDirtyNo                          | `Discard changes`                                                                                                                                                                                                |             |
| pullRebaseTitle                       | `Pull with rebase?`                                                                                                                                                                                              |             |
| pullRebaseExplanation                 | `This will replay your local commits on top of the remote changes.\n\nIf both modified the same files, conflicts may occur.\nYou'll be able to resolve them interactively.`                                      |             |
| pullRebaseYes                         | `Proceed`                                                                                                                                                                                                        |             |
| pullRebaseNo                          | `Cancel`                                                                                                                                                                                                         |             |
| rebaseBranchTitle                     | `Rebase onto branch?`                                                                                                                                                                                            |             |
| rebaseBranchExplanation               | `This will replay the commits of %s on top of %s.\n\nConflicts will be handled if they occur.`                                                                                                                   |             |
| rebaseBranchYes                       | `Rebase`                                                                                                                                                                                                         |             |
| rebaseBranchNo                        | `Cancel`                                                                                                                                                                                                         |             |
| rebaseBranchDirtyTitle                | `Uncommitted changes`                                                                                                                                                                                            |             |
| rebaseBranchDirtyExplanation          | `You have uncommitted changes.\n\nTo rebase, they must be temporarily stashed.\nAfter the rebase, they'll be reapplied.\n\n(This may cause conflicts if changes overlap.)`                                       |             |
| rebaseBranchDirtyYes                  | `Stash and rebase`                                                                                                                                                                                               |             |
| rebaseBranchDirtyNo                   | `Cancel`                                                                                                                                                                                                         |             |
| rebaseInteractiveTitle                | `Rewrite commits?`                                                                                                                                                                                               |             |
| rebaseInteractiveExplanation          | `This will rewrite %s unpushed commits.\n\nConflicts will be handled if they occur.\n\nContinue?`                                                                                                                |             |
| rebaseInteractiveYes                  | `Rewrite`                                                                                                                                                                                                        |             |
| rebaseInteractiveNo                   | `Cancel`                                                                                                                                                                                                         |             |
| removeRemoteTitle                     | `Remove Remote`                                                                                                                                                                                                  |             |
| removeRemoteExplanation               | `This will remove the origin remote from your repository.\n\nYou can add a new remote later.\n\nContinue?`                                                                                                       |             |
| removeRemoteYes                       | `Remove`                                                                                                                                                                                                         |             |
| removeRemoteNo                        | `Cancel`                                                                                                                                                                                                         |             |
| branchMismatchTitle                   | `⚠️ Branch name mismatch`                                                                                                                                                                                        |             |
| branchMismatchExplanation             | `Your local branch: %s\nRemote default branch: %s\n\nThis may cause confusion. Would you like to switch?`                                                                                                        |             |
| branchMismatchYes                     | `Switch to %s`                                                                                                                                                                                                   |             |
| branchMismatchNo                      | `Stay on %s`                                                                                                                                                                                                     |             |
+---------------------------------------+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-------------+

## reading

```
@brief Texts of the history browser.
```

+---------------------+-------------------------+-------------+
| name                | value                   | description |
+=====================+=========================+=============+
| dateFormat          | `%d-%b %H:%M`           |             |
| addedMark           | `+`                     |             |
| deletedMark         | `-`                     |             |
| copySuccess         | `✓ Copied to clipboard` |             |
| noCommitMatches     | `No commit matches`     |             |
| hashPlaceholder     | `%s`                    |             |
| historyProgress     | `History %s/%s`         |             |
| fileHistoryProgress | `Files %s/%s`           |             |
+---------------------+-------------------------+-------------+

## conflict

```
@brief Texts of the conflict resolver.
```

+----------+-----------------------------------------------------------------------------------------------------------------------------+-------------+
| name     | value                                                                                                                       | description |
+==========+=============================================================================================================================+=============+
| base     | `BASE`                                                                                                                      |             |
| current  | `%s (current)`                                                                                                              |             |
| incoming | `%s (incoming)`                                                                                                             |             |
| ours     | `OURS (rebased)`                                                                                                            |             |
| theirs   | `THEIRS (incoming)`                                                                                                         |             |
| merged   | `%s (merged)`                                                                                                               |             |
| stashed  | `stashed changes`                                                                                                           |             |
| unmarked | `[ ]`                                                                                                                       |             |
| deleted  | `[FILE DELETED IN THIS VERSION]\n\nThis file was deleted in %s.\nThe conflict occurred because the other side modified it.` |             |
+----------+-----------------------------------------------------------------------------------------------------------------------------+-------------+

## branch

```
@brief Texts of the branch picker.
```

+---------------+-------------------------------+-------------+
| name          | value                         | description |
+===============+===============================+=============+
| currentMark   | `●`                           |             |
| synced        | `synced`                      |             |
| local         | `local`                       |             |
| heading       | `BRANCH`                      |             |
| name          | `Name: %s`                    |             |
| statusCurrent | `Status: ● Current`           |             |
| statusOther   | `Status: Not current`         |             |
| upstream      | `Upstream: %s (%s)`           |             |
| upstreamNone  | `Upstream: none (local only)` |             |
| tipHeading    | `TIP COMMIT`                  |             |
| hash          | `Hash: %s`                    |             |
| author        | `Author: %s`                  |             |
| date          | `Date: %s`                    |             |
| newBranchName | `New branch name:`            |             |
+---------------+-------------------------------+-------------+

## rebase

```
@brief The words of the list of an interactive rebase.
```

+--------+----------+-------------+
| name   | value    | description |
+========+==========+=============+
| pick   | `pick`   |             |
| squash | `squash` |             |
| fixup  | `fixup`  |             |
| reword | `reword` |             |
| drop   | `drop`   |             |
+--------+----------+-------------+

## setup

```
@brief Texts of the setup wizard.
```

+----------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-------------+
| name           | value                                                                                                                                                                                        | description |
+================+==============================================================================================================================================================================================+=============+
| welcomeTitle   | `Welcome to TIT`                                                                                                                                                                             |             |
| welcomeBody    | `We'll set up SSH authentication for git.\nThis only needs to be done once per machine.`                                                                                                     |             |
| continueButton | `Continue`                                                                                                                                                                                   |             |
| gitFound       | `✓ Git found`                                                                                                                                                                                |             |
| gitMissing     | `✗ Git not found`                                                                                                                                                                            |             |
| sshFound       | `✓ SSH found`                                                                                                                                                                                |             |
| sshMissing     | `✗ SSH not found`                                                                                                                                                                            |             |
| installTools   | `Install missing tools:\n  macOS:   brew install git openssh\n  Linux:   sudo apt install git openssh-client\n  Windows: git-scm.com/download`                                               |             |
| recheck        | `Re-check`                                                                                                                                                                                   |             |
| emailPrompt    | `Email (for SSH key comment):`                                                                                                                                                               |             |
| emailInvalid   | `Email must hold @ and .`                                                                                                                                                                    |             |
| emailMark      | `@`                                                                                                                                                                                          |             |
| domainMark     | `.`                                                                                                                                                                                          |             |
| generateTitle  | `Generating SSH Key`                                                                                                                                                                         |             |
| keyTitle       | `SSH Key Generated`                                                                                                                                                                          |             |
| keyCopied      | `Your public key has been copied to clipboard`                                                                                                                                               |             |
| providers      | `Add this key to your git provider:\n  • GitHub:    github.com/settings/ssh/new\n  • GitLab:    gitlab.com/-/user_settings/ssh_keys\n  • Bitbucket: bitbucket.org/account/settings/ssh-keys` |             |
| sshConfigBlock | `Host *\n  AddKeysToAgent yes\n  IdentityFile ~/.ssh/TIT_id_rsa\n  IdentitiesOnly yes`                                                                                                       |             |
| addKeysToAgent | `AddKeysToAgent yes`                                                                                                                                                                         |             |
| identityFile   | `IdentityFile ~/.ssh/TIT_id_rsa`                                                                                                                                                             |             |
| configWritten  | `✓ Configured ~/.ssh/config`                                                                                                                                                                 |             |
| configFailed   | `⚠ Could not write config (configure manually)`                                                                                                                                              |             |
| errorTitle     | `✗ Setup Error`                                                                                                                                                                              |             |
| errorHint      | `Press ESC to go back and try again.`                                                                                                                                                        |             |
| goBack         | `Go Back`                                                                                                                                                                                    |             |
| completeTitle  | `✓ Setup Complete!`                                                                                                                                                                          |             |
| completeBody   | `TIT is ready. You can now init or clone repositories.`                                                                                                                                      |             |
+----------------+----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+-------------+

## repository

```
@brief Texts of init, clone, and the remote.
```

+--------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------+-------------+
| name               | value                                                                                                                                                       | description |
+====================+=============================================================================================================================================================+=============+
| initialBranchName  | `Initial branch name:`                                                                                                                                      |             |
| defaultBranch      | `main`                                                                                                                                                      |             |
| repositoryName     | `Repository name:`                                                                                                                                          |             |
| directoryNameEmpty | `Directory name cannot be empty`                                                                                                                            |             |
| repositoryUrl      | `Repository URL:`                                                                                                                                           |             |
| urlEmpty           | `Repository URL cannot be empty`                                                                                                                            |             |
| urlInvalid         | `Invalid URL format. Try: git@github.com:user/repo.git`                                                                                                     |             |
| remoteUrl          | `Remote URL:`                                                                                                                                               |             |
| newRemoteUrl       | `New remote URL:`                                                                                                                                           |             |
| remoteUrlEmpty     | `Remote URL cannot be empty`                                                                                                                                |             |
| remoteUrlInvalid   | `Invalid format. Expected:\n  • SSH: git@github.com:user/repo.git\n  • HTTPS: https://github.com/user/repo.git\n  • Local: /path/to/repo or ~/path/to/repo` |             |
| sshPrefix          | `git@`                                                                                                                                                      |             |
| httpPrefix         | `http://`                                                                                                                                                   |             |
| httpsPrefix        | `https://`                                                                                                                                                  |             |
| pathPrefix         | `/`                                                                                                                                                         |             |
| homePrefix         | `~`                                                                                                                                                         |             |
| repositorySuffix   | `.git`                                                                                                                                                      |             |
| pathSeparator      | `/`                                                                                                                                                         |             |
| userSeparator      | `@`                                                                                                                                                         |             |
+--------------------+-------------------------------------------------------------------------------------------------------------------------------------------------------------+-------------+

## preferences

```
@brief Texts of the Preferences menu.
```

+---------+----------+-------------+
| name    | value    | description |
+=========+==========+=============+
| on      | `ON`     |             |
| off     | `OFF`    |             |
| minutes | `%s min` |             |
+---------+----------+-------------+
