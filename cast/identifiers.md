## index

+-------+------------------+
| alias | symbol           |
+=======+==================+
| @id   | juce::Identifier |
+-------+------------------+

## identifiers

```
@brief TIT vocabulary — the words of the titc command line and of the state tree.
```

+------+------------------------+--------------------------+-------------+
| type | name                   | value                    | description |
+======+========================+==========================+=============+
| @id  | help                   | `help`                   |             |
| @id  | tit                    | `tit`                    |             |
| @id  | terminalInput          | `terminalInput`          |             |
| @id  | numKeyPresses          | `numKeyPresses`          |             |
| @id  | git                    | `git`                    |             |
| @id  | gitEnvironment         | `gitEnvironment`         |             |
| @id  | operation              | `operation`              |             |
| @id  | workingTree            | `workingTree`            |             |
| @id  | modifiedCount          | `modifiedCount`          |             |
| @id  | timeline               | `timeline`               |             |
| @id  | commitsAhead           | `commitsAhead`           |             |
| @id  | commitsBehind          | `commitsBehind`          |             |
| @id  | remote                 | `remote`                 |             |
| @id  | currentBranch          | `currentBranch`          |             |
| @id  | currentHash            | `currentHash`            |             |
| @id  | hasUpstream            | `hasUpstream`            |             |
| @id  | isDetached             | `isDetached`             |             |
| @id  | isTitTimeTravel        | `isTitTimeTravel`        |             |
| @id  | isUsingLfs             | `isUsingLfs`             |             |
| @id  | isLfsReady             | `isLfsReady`             |             |
| @id  | isRunning              | `isRunning`              |             |
| @id  | console                | `console`                |             |
| @id  | shortcut               | `shortcut`               |             |
| @id  | emoji                  | `emoji`                  |             |
| @id  | commandLines           | `commandLines`           |             |
| @id  | isQuitConfirmActive    | `isQuitConfirmActive`    |             |
| @id  | isClearConfirmActive   | `isClearConfirmActive`   |             |
| @id  | remoteUrl              | `remoteUrl`              |             |
| @id  | pullMergeDiverged      | `pullMergeDiverged`      |             |
| @id  | numShellExits          | `numShellExits`          |             |
| @id  | history                | `history`                |             |
| @id  | reading                | `reading`                |             |
| @id  | selectedIndex          | `selectedIndex`          |             |
| @id  | isCacheReady           | `isCacheReady`           |             |
| @id  | numRecords             | `numRecords`             |             |
| @id  | patch                  | `patch`                  |             |
| @id  | numCommits             | `numCommits`             |             |
| @id  | source                 | `source`                 |             |
| @id  | argumentPrefix         | `argumentPrefix`         |             |
| @id  | argumentSuffix         | `argumentSuffix`         |             |
| @id  | historyLoading         | `historyLoading`         |             |
| @id  | titStash               | `titStash`               |             |
| @id  | originalBranch         | `originalBranch`         |             |
| @id  | originalHead           | `originalHead`           |             |
| @id  | pinOriginalHead        | `pinOriginalHead`        |             |
| @id  | headHash               | `headHash`               |             |
| @id  | isMerging              | `isMerging`              |             |
| @id  | isRebasing             | `isRebasing`             |             |
| @id  | mergeName              | `mergeName`              |             |
| @id  | commitDate             | `commitDate`             |             |
| @id  | conflict               | `conflict`               |             |
| @id  | branches               | `branches`               |             |
| @id  | isCurrent              | `isCurrent`              |             |
| @id  | pushedCount            | `pushedCount`            |             |
| @id  | rebase                 | `rebase`                 |             |
| @id  | hasOriginalStash       | `hasOriginalStash`       |             |
| @id  | base                   | `base`                   |             |
| @id  | ours                   | `ours`                   |             |
| @id  | theirs                 | `theirs`                 |             |
| @id  | timeTravelHistory      | `timeTravelHistory`      |             |
| @id  | timeTravelFilesHistory | `timeTravelFilesHistory` |             |
| @id  | preferences            | `preferences`            |             |
| @id  | autoUpdate             | `autoUpdate`             |             |
| @id  | updateInterval         | `updateInterval`         |             |
| @id  | historyCount           | `historyCount`           |             |
| @id  | isUpdating             | `isUpdating`             |             |
| @id  | isRemoteReachable      | `isRemoteReachable`      |             |
| @id  | lastActivity           | `lastActivity`           |             |
| @id  | setupStep              | `setupStep`              |             |
| @id  | clonePath              | `clonePath`              |             |
| @id  | remoteHead             | `remoteHead`             |             |
| @id  | isLfsBinaryAvailable   | `isLfsBinaryAvailable`   |             |
| @id  | configAddRemote        | `configAddRemote`        |             |
| @id  | textEditor             | `textEditor`             |             |
| @id  | minColumns             | `minColumns`             |             |
| @id  | menuWidth              | `menuWidth`              |             |
| @id  | bannerPadding          | `bannerPadding`          |             |
| @id  | minRows                | `minRows`                |             |
| @id  | bannerWidthRatio       | `bannerWidthRatio`       |             |
| @id  | descriptionIndent      | `descriptionIndent`      |             |
| @id  | spinner                | `spinner`                |             |
| @id  | spinnerInterval        | `spinnerInterval`        |             |
| @id  | header                 | `header`                 |             |
| @id  | separator              | `separator`              |             |
| @id  | workingTreeDescription | `workingTreeDescription` |             |
| @id  | timelineDescription    | `timelineDescription`    |             |
| @id  | footer                 | `footer`                 |             |
| @id  | isEnabled              | `isEnabled`              |             |
| @id  | banner                 | `banner`                 |             |
| @id  | confirmation           | `confirmation`           |             |
| @id  | yes                    | `yes`                    |             |
| @id  | no                     | `no`                     |             |
| @id  | cancel                 | `cancel`                 |             |
+------+------------------------+--------------------------+-------------+

## GitEnvironment

```
@brief The readiness of git and SSH on this machine. The first row is the default.
```

+------------+-----+
| name       | key |
+============+=====+
| ready      | 0   |
| needsSetup | 1   |
| missingGit | 2   |
| missingSsh | 3   |
+------------+-----+

## WorkingTree

```
@brief The local file changes. The first row is the default.
```

+-------+-----+
| name  | key |
+=======+=====+
| clean | 0   |
| dirty | 1   |
+-------+-----+

## Timeline

```
@brief The local branch against its remote. The first row means no comparison: no remote, no commit, or an operation that is not normal.
```

+----------+-----+
| name     | key |
+==========+=====+
| none     | 0   |
| inSync   | 1   |
| ahead    | 2   |
| behind   | 3   |
| diverged | 4   |
+----------+-----+

## Operation

```
@brief The git operation in progress. The first row is the default.
```

+----------------+-----+
| name           | key |
+================+=====+
| notRepo        | 0   |
| normal         | 1   |
| merging        | 2   |
| conflicted     | 3   |
| rebasing       | 4   |
| timeTraveling  | 5   |
| dirtyOperation | 6   |
| rewinding      | 7   |
| pinned         | 8   |
+----------------+-----+

## Remote

```
@brief The presence of a remote. The first row is the default.
```

+-----------+-----+
| name      | key |
+===========+=====+
| noRemote  | 0   |
| hasRemote | 1   |
+-----------+-----+

## Pane

```
@brief The panes of the history browser.
```

+---------+-----+
| name    | key |
+=========+=====+
| records | 0   |
| text    | 1   |
+---------+-----+

## ConflictPane

```
@brief The panes of the conflict resolver.
```

+--------+-----+
| name   | key |
+========+=====+
| files  | 0   |
| base   | 1   |
| ours   | 2   |
| theirs | 3   |
+--------+-----+

## SetupStep

```
@brief The steps of the setup wizard.
```

+---------------+-----+
| name          | key |
+===============+=====+
| welcome       | 0   |
| prerequisites | 1   |
| email         | 2   |
| generate      | 3   |
| displayKey    | 4   |
| complete      | 5   |
| error         | 6   |
+---------------+-----+

## CommandId

```
@brief Command-id to command-name map for TIT.
```

+-------------------------+-----------+---------------------------+
| name                    | key       | value                     |
+=========================+===========+===========================+
| push                    | 0x4a00001 | `push`                    |
| pushAutoSync            | 0x4a00002 | `pushAutoSync`            |
| finalizeMerge           | 0x4a00003 | `finalizeMerge`           |
| abortMerge              | 0x4a00004 | `abortMerge`              |
| rebaseContinue          | 0x4a00005 | `rebaseContinue`          |
| rebaseAbort             | 0x4a00006 | `rebaseAbort`             |
| commit                  | 0x4a00007 | `commit`                  |
| commitPush              | 0x4a00008 | `commitPush`              |
| resetDiscardChanges     | 0x4a00009 | `resetDiscardChanges`     |
| forcePush               | 0x4a0000a | `forcePush`               |
| replaceLocal            | 0x4a0000b | `replaceLocal`            |
| pullMerge               | 0x4a0000c | `pullMerge`               |
| cancel                  | 0x4a00013 | `cancel`                  |
| inputSubmit             | 0x4a00014 | `inputSubmit`             |
| history                 | 0x4a00015 | `history`                 |
| viewChanges             | 0x4a00017 | `viewChanges`             |
| incomingOutgoing        | 0x4a00018 | `incomingOutgoing`        |
| historyTab              | 0x4a0001b | `historyTab`              |
| functionHistory         | 0x4a0001c | `functionHistory`         |
| searchHistory           | 0x4a0001d | `searchHistory`           |
| searchSubmit            | 0x4a0001e | `searchSubmit`            |
| copyHash                | 0x4a0001f | `copyHash`                |
| copyFullHash            | 0x4a00020 | `copyFullHash`            |
| rewind                  | 0x4a00021 | `rewind`                  |
| dirtyPullMerge          | 0x4a00022 | `dirtyPullMerge`          |
| dirtyContinue           | 0x4a00023 | `dirtyContinue`           |
| dirtyAbort              | 0x4a00024 | `dirtyAbort`              |
| timeTravel              | 0x4a00025 | `timeTravel`              |
| timeTravelReturn        | 0x4a00026 | `timeTravelReturn`        |
| pin                     | 0x4a00027 | `pin`                     |
| unpin                   | 0x4a00028 | `unpin`                   |
| addRemote               | 0x4a00029 | `addRemote`               |
| pullRebase              | 0x4a0002a | `pullRebase`              |
| conflictSpace           | 0x4a0002b | `conflictSpace`           |
| conflictEnter           | 0x4a0002c | `conflictEnter`           |
| branchPicker            | 0x4a0002d | `branchPicker`            |
| branchPickerEnter       | 0x4a0002e | `branchPickerEnter`       |
| branchPickerAdd         | 0x4a0002f | `branchPickerAdd`         |
| branchPickerMerge       | 0x4a00030 | `branchPickerMerge`       |
| branchPickerDelete      | 0x4a00031 | `branchPickerDelete`      |
| branchPickerRebase      | 0x4a00032 | `branchPickerRebase`      |
| newBranchNameSubmit     | 0x4a00033 | `newBranchNameSubmit`     |
| rebaseInteractive       | 0x4a00034 | `rebaseInteractive`       |
| rebaseSquash            | 0x4a00035 | `rebaseSquash`            |
| rebaseFixup             | 0x4a00036 | `rebaseFixup`             |
| rebaseReword            | 0x4a00037 | `rebaseReword`            |
| rebaseDrop              | 0x4a00038 | `rebaseDrop`              |
| rebaseMoveDown          | 0x4a00039 | `rebaseMoveDown`          |
| rebaseMoveUp            | 0x4a0003a | `rebaseMoveUp`            |
| rebaseApply             | 0x4a0003b | `rebaseApply`             |
| rewordSubmit            | 0x4a0003c | `rewordSubmit`            |
| config                  | 0x4a0003d | `config`                  |
| preferences             | 0x4a0003e | `preferences`             |
| switchRemote            | 0x4a0003f | `switchRemote`            |
| removeRemote            | 0x4a00040 | `removeRemote`            |
| init                    | 0x4a00041 | `init`                    |
| clone                   | 0x4a00042 | `clone`                   |
| initHere                | 0x4a00043 | `initHere`                |
| initSubdir              | 0x4a00044 | `initSubdir`              |
| cloneHere               | 0x4a00045 | `cloneHere`               |
| cloneSubdir             | 0x4a00046 | `cloneSubdir`             |
| initialBranchNameSubmit | 0x4a00047 | `initialBranchNameSubmit` |
| repositoryNameSubmit    | 0x4a00048 | `repositoryNameSubmit`    |
| repositoryUrlSubmit     | 0x4a00049 | `repositoryUrlSubmit`     |
| remoteUrlSubmit         | 0x4a0004a | `remoteUrlSubmit`         |
| emailSubmit             | 0x4a0004b | `emailSubmit`             |
| setupWizardEnter        | 0x4a0004c | `setupWizardEnter`        |
| preferencesAutoUpdate   | 0x4a0004d | `preferencesAutoUpdate`   |
| preferencesInterval     | 0x4a0004e | `preferencesInterval`     |
| preferencesIncrement    | 0x4a00050 | `preferencesIncrement`    |
| preferencesDecrement    | 0x4a00051 | `preferencesDecrement`    |
| preferencesIncrementTen | 0x4a00052 | `preferencesIncrementTen` |
| preferencesDecrementTen | 0x4a00053 | `preferencesDecrementTen` |
+-------------------------+-----------+---------------------------+

## Confirmation

```
@brief Confirmation dialogs of TIT.
```

+----------------------------+-----+
| name                       | key |
+============================+=====+
| forcePush                  | 0   |
| hardReset                  | 1   |
| pullMerge                  | 2   |
| pullMergeDiverged          | 3   |
| discardChangesRemoteChoice | 4   |
| discardChangesLocal        | 5   |
| rewind                     | 6   |
| dirtyPull                  | 7   |
| timeTravel                 | 8   |
| timeTravelReturn           | 9   |
| stashNotFound              | 10  |
| timeTravelReturnDirty      | 11  |
| timeTravelReturnDirtyStash | 12  |
| branchSwitchDirty          | 13  |
| branchDelete               | 14  |
| mergeBranch                | 15  |
| mergeBranchDirty           | 16  |
| pin                        | 17  |
| pinDirty                   | 18  |
| unpin                      | 19  |
| unpinDirty                 | 20  |
| pullRebase                 | 21  |
| rebaseBranch               | 22  |
| rebaseBranchDirty          | 23  |
| rebaseInteractive          | 24  |
| removeRemote               | 25  |
| branchMismatch             | 26  |
+----------------------------+-----+
