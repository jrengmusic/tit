## diagnostics

```
@brief tit message texts, emitted verbatim when a run fails.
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
| remoteNoCommits       | `Remote configured. No commits yet.`                      |             |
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
| consolePromptPrefix   | `$ `                                                                                                    |             |
| consoleSuccessPrefix  | `✓`                                                                                                     |             |
| consoleFailurePrefix  | `✗`                                                                                                     |             |
| consoleDiffHunkPrefix | `@@`                                                                                                    |             |
| consoleDiffAddPrefix  | `+`                                                                                                     |             |
| consoleDiffDelPrefix  | `-`                                                                                                     |             |
| consoleDone           | `✓ Done — Esc to return to main menu`                                                                   |             |
| consoleFailed         | `✗ Failed (exit %s) — Esc to return to main menu`                                                       |             |
| consoleAborted        | `✗ Aborted — Esc to return to main menu`                                                                |             |
| confirmation          | `←→ select  │  Enter confirm  │  Esc cancel`                                                            |             |
| input                 | `Enter submit  │  Esc back`                                                                             |             |
| inputDual             | `Tab switch  │  Enter submit  │  Esc back`                                                              |             |
| invalidUrl            | `Invalid URL (https://, git@host:repo, /path)  │  Esc back`                                             |             |
| history               | `↑↓ navigate  │  Enter time travel  │  y copy hash  │  Tab details  │  Esc back`                        |             |
| readingText           | `↑↓ scroll  │  v visual  │  Tab commits  │  Esc back`                                                   |             |
| search                | `Search history:`                                                                                       |             |
| functionHistory       | `Function history:`                                                                                     |             |
| marked                | `Marked: %s → %s`                                                                                       |             |
| conflictFiles         | `↑↓ navigate  │  Tab versions  │  Enter resolve  │  Esc abort`                                          |             |
| conflictVersion       | `↑↓ scroll  │  Space choose  │  Tab next  │  Enter resolve  │  Esc abort`                               |             |
| conflictMarkAll       | `Mark all files with SPACE before continuing`                                                           |             |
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
| cancel                | `Cancel`                                                                                                |             |
| ok                    | `OK`                                                                                                    |             |
| invalidInput          | `Invalid Input`                                                                                         |             |
| commitMessage         | `Commit message:`                                                                                       |             |
| rewordCommit          | `Reword commit:`                                                                                        |             |
+-----------------------+---------------------------------------------------------------------------------------------------------+-------------+

## confirmationTitle

```
@brief Titles of the confirmation dialogs, in map::Confirmation order.
```

+------------------------------------------+
| value                                    |
+==========================================+
| `Force Push Confirmation`                |
| `Replace Local Confirmation`             |
| `Pull from remote?`                      |
| `Pull diverged branches?`                |
| `Discard Changes (Remote Available)`     |
| `Discard Changes`                        |
| `DESTRUCTIVE OPERATION`                  |
| `Save your changes?`                     |
| `Time Travel Confirmation`               |
| `Return to %s`                           |
| `Stash Not Found`                        |
| `Return to %s with uncommitted changes`  |
| `Return to %s with uncommitted changes`  |
| `Switch to %s with uncommitted changes?` |
| `Delete branch %s?`                      |
| `Merge branch?`                          |
| `Uncommitted changes`                    |
| `Pin Confirmation`                       |
| `Save your changes?`                     |
| `Unpin?`                                 |
| `Save your changes?`                     |
| `Pull with rebase?`                      |
| `Rebase onto branch?`                    |
| `Uncommitted changes`                    |
| `Rewrite commits?`                       |
| `Remove Remote`                          |
| `⚠️ Branch name mismatch`                |
+------------------------------------------+

## confirmationExplanation

```
@brief Explanations of the confirmation dialogs, in map::Confirmation order.
```

+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
| value                                                                                                                                                                                                            |
+==================================================================================================================================================================================================================+
| `This will force push to remote, overwriting remote history.\n\nAny commits on the remote that you don't have locally will be permanently lost.\n\nContinue?`                                                    |
| `This will discard all local changes and commits, resetting to match the remote exactly.\n\nAll uncommitted changes and untracked files will be permanently lost.\n\nContinue?`                                  |
| `This will merge remote changes into your local branch.\n\nIf both branches modified the same files, conflicts may occur.\nYou'll be able to resolve them interactively.`                                        |
| `Your branches have diverged (both have new commits).\n\nThis will merge remote changes into your local branch.\n\nIf both branches modified the same files, conflicts may occur.`                               |
| `You have uncommitted changes. How would you like to reset?\n\n• Reset to HEAD: Discards uncommitted changes, keeps local commits.\n• Reset to Remote: Discards EVERYTHING (commits & changes) to match remote.` |
| `This will discard all uncommitted changes and untracked files.\n\nYour local commits will be preserved.\n\nContinue?`                                                                                           |
| `This will discard all commits after %s.\nAny uncommitted changes will be lost.\n\nAre you sure you want to continue?`                                                                                           |
| `You have uncommitted changes. To pull, they must be temporarily saved.\n\nAfter the pull, we'll try to reapply them.\n(This may cause conflicts if the changes overlap.)`                                       |
| `%s\n\n%s\n\nExplore in read-only mode?`                                                                                                                                                                         |
| `Any changes you made while time traveling will be STASHED (not discarded).\n\nYour original work (if any) will be restored.\n\nUse 'git stash apply stash@{0}' later to restore time travel changes.`           |
| `Original stash %s was manually dropped. Continue without restoring stash?`                                                                                                                                      |
| `You have changes during time travel. Choose action:\n(Press ESC to cancel)`                                                                                                                                     |
| `You have changes during time travel. Choose action:\n(Press ESC to cancel)`                                                                                                                                     |
| `You have uncommitted changes. Choose action:\n(ESC to cancel)`                                                                                                                                                  |
| `This cannot be undone. Force delete will drop unmerged commits on this branch.`                                                                                                                                 |
| `This will merge %s into %s.\n\nConflicts will be handled if they occur.\nBoth branches remain intact.`                                                                                                          |
| `You have uncommitted changes.\n\nTo merge, they must be temporarily stashed.\nAfter the merge, they'll be reapplied.\n\n(This may cause conflicts if changes overlap.)`                                         |
| `This will move %s to commit %s.\n\nThe commits after it stay safe. Unpin returns the branch to where it is now.\n\nYou cannot commit while pinned.\n\nPin here?`                                                |
| `You have uncommitted changes. To pin, they must be temporarily saved.\n\nAfter the pin, we'll try to reapply them.\n(This may cause conflicts if the changes overlap.)`                                         |
| `This will return %s to commit %s, where it was before the pin.\n\nContinue?`                                                                                                                                    |
| `You have uncommitted changes. To unpin, they must be temporarily saved.\n\nAfter the unpin, we'll try to reapply them.\n(This may cause conflicts if the changes overlap.)`                                     |
| `This will replay your local commits on top of the remote changes.\n\nIf both modified the same files, conflicts may occur.\nYou'll be able to resolve them interactively.`                                      |
| `This will replay the commits of %s on top of %s.\n\nConflicts will be handled if they occur.`                                                                                                                   |
| `You have uncommitted changes.\n\nTo rebase, they must be temporarily stashed.\nAfter the rebase, they'll be reapplied.\n\n(This may cause conflicts if changes overlap.)`                                       |
| `This will rewrite %s unpushed commits.\n\nConflicts will be handled if they occur.\n\nContinue?`                                                                                                                |
| `This will remove the origin remote from your repository.\n\nYou can add a new remote later.\n\nContinue?`                                                                                                       |
| `Your local branch: %s\nRemote default branch: %s\n\nThis may cause confusion. Would you like to switch?`                                                                                                        |
+------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+

## confirmationYes

```
@brief Confirm button texts of the confirmation dialogs, in map::Confirmation order.
```

+--------------------+
| value              |
+====================+
| `Force push`       |
| `Reset to remote`  |
| `Proceed`          |
| `Proceed`          |
| `Reset to HEAD`    |
| `Discard changes`  |
| `Rewind`           |
| `Save changes`     |
| `Time travel`      |
| `Return`           |
| `Continue`         |
| `Merge changes`    |
| `Stash changes`    |
| `Stash changes`    |
| `Delete`           |
| `Merge`            |
| `Stash and merge`  |
| `Pin`              |
| `Save changes`     |
| `Unpin`            |
| `Save changes`     |
| `Proceed`          |
| `Rebase`           |
| `Stash and rebase` |
| `Rewrite`          |
| `Remove`           |
| `Switch to %s`     |
+--------------------+

## confirmationNo

```
@brief Cancel or secondary button texts of the confirmation dialogs, in map::Confirmation order.
```

+-------------------+
| value             |
+===================+
| `Cancel`          |
| `Cancel`          |
| `Cancel`          |
| `Cancel`          |
| `Reset to remote` |
| `Cancel`          |
| `Cancel`          |
| `Discard changes` |
| `Cancel`          |
| `Cancel`          |
| `Cancel`          |
| `Discard changes` |
| `Discard changes` |
| `Discard changes` |
| `Cancel`          |
| `Cancel`          |
| `Cancel`          |
| `Cancel`          |
| `Discard changes` |
| `Cancel`          |
| `Discard changes` |
| `Cancel`          |
| `Cancel`          |
| `Cancel`          |
| `Cancel`          |
| `Cancel`          |
| `Stay on %s`      |
+-------------------+

## reading

```
@brief Texts of the history browser.
```

+--------------------+---------------------------------------------------------------------------------------------------------+-------------+
| name               | value                                                                                                   | description |
+====================+=========================================================================================================+=============+
| dateFormat         | `%d-%b %H:%M`                                                                                           |             |
| addedMark          | `+`                                                                                                     |             |
| deletedMark        | `-`                                                                                                     |             |
| copySuccess        | `✓ Copied to clipboard`                                                                                 |             |
| noCommitMatches    | `No commit matches`                                                                                     |             |
| hashPlaceholder    | `%s`                                                                                                    |             |
| historyProgress    | `History %s/%s`                                                                                         |             |
| unsavedChanges     | `Unsaved Changes`                                                                                       |             |
| unsavedBadge       | `UNSAVED`                                                                                               |             |
| currentBadge       | `Current`                                                                                               |             |
| noCommitsYet       | `No commits yet`                                                                                        |             |
| timelineTitle      | `[1] TIMELINE`                                                                                          |             |
| filesTitle         | `[2] FILES`                                                                                             |             |
| filesInspectTitle  | `[1] FILES`                                                                                             |             |
| viewerTitle        | `[2] VIEWER`                                                                                            |             |
| allFilesToggle     | `[t] All Files`                                                                                         |             |
| changedFilesToggle | `[t] Changed Files`                                                                                     |             |
| fullMessageHint    | `[K: Full Message...]`                                                                                  |             |
| splitDiffBadge     | `[Split Diff │ v: Full File]`                                                                           |             |
| inlineDiffBadge    | `[Inline Diff │ v: Full File]`                                                                          |             |
| fullFileBadge      | `[Full File │ v: Diff]`                                                                                 |             |
| compareBadge       | `[Compare: %s vs %s]`                                                                                   |             |
| fileHistoryBanner  | `File History: %s`                                                                                      |             |
| binaryFileBadge    | `[BINARY FILE]`                                                                                         |             |
| largeFileBadge     | `[LARGE FILE]`                                                                                          |             |
| copiedToast        | `Copied %s`                                                                                             |             |
| commitDetailsTitle | `COMMIT DETAILS [K / Esc to close]`                                                                     |             |
| helpModalTitle     | `HISTORY EXPLORER HELP [? / Esc to close]`                                                              |             |
| renamedArrow       | ` -> `                                                                                                  |             |
| stateHistoryFooter | `j/k Move │ l/Enter Inspect │ y Copy SHA │ Y Full SHA │ / Filter │ K Message │ H File History │ ? Help` |             |
| stateInspectFooter | `h/Esc Back │ j/k Scroll │ y Copy Path │ Y Copy sha:path │ v Full File │ s Split │ / Search │ ? Help`   |             |
+--------------------+---------------------------------------------------------------------------------------------------------+-------------+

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

+------------------------+-------------------------------+-------------+
| name                   | value                         | description |
+========================+===============================+=============+
| currentMark            | `●`                           |             |
| synced                 | `synced`                      |             |
| local                  | `local`                       |             |
| heading                | `BRANCH`                      |             |
| name                   | `Name: %s`                    |             |
| statusCurrent          | `Status: ● Current`           |             |
| statusOther            | `Status: Not current`         |             |
| upstream               | `Upstream: %s (%s)`           |             |
| upstreamNone           | `Upstream: none (local only)` |             |
| tipHeading             | `TIP COMMIT`                  |             |
| hash                   | `Hash: %s`                    |             |
| author                 | `Author: %s`                  |             |
| date                   | `Date: %s`                    |             |
| newBranchName          | `New branch name:`            |             |
| returnToBranch         | `Return to %s`                |             |
| returnToBranchFallback | `Return to branch`            |             |
+------------------------+-------------------------------+-------------+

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

+--------------------+---------------------------------------------------------+-------------+
| name               | value                                                   | description |
+====================+=========================================================+=============+
| initialBranchName  | `Initial branch name:`                                  |             |
| defaultBranch      | `main`                                                  |             |
| branchNameInvalid  | `Invalid branch name.`                                  |             |
| repositoryName     | `Repository name:`                                      |             |
| directoryNameEmpty | `Directory name cannot be empty`                        |             |
| repositoryUrl      | `Repository URL:`                                       |             |
| urlEmpty           | `Repository URL cannot be empty`                        |             |
| urlInvalid         | `Invalid URL format. Try: git@github.com:user/repo.git` |             |
| remoteUrl          | `Remote URL:`                                           |             |
| remoteUrlOptional  | `Remote URL (optional):`                                |             |
| newRemoteUrl       | `New remote URL:`                                       |             |
| remoteUrlEmpty     | `Remote URL cannot be empty`                            |             |
| schemeSeparator    | `://`                                                   |             |
| httpPrefix         | `http://`                                               |             |
| httpsPrefix        | `https://`                                              |             |
| sshSchemePrefix    | `ssh://`                                                |             |
| gitSchemePrefix    | `git://`                                                |             |
| fileSchemePrefix   | `file://`                                               |             |
| pathPrefix         | `/`                                                     |             |
| homePathPrefix     | `~/`                                                    |             |
| relativePathPrefix | `./`                                                    |             |
| parentPathPrefix   | `../`                                                   |             |
| repositorySuffix   | `.git`                                                  |             |
| pathSeparator      | `/`                                                     |             |
| userSeparator      | `@`                                                     |             |
+--------------------+---------------------------------------------------------+-------------+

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
