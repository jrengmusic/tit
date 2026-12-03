---
version: 0.0.1
---

## model

+----------------------+--------+---------+------+
| id                   | type   | default | max  |
+======================+========+=========+======+
| directory            | string |         | 512  |
| message              | string |         | 512  |
| isRunning            | bool   | 0       |      |
| isCacheReady         | bool   | 0       |      |
| numRecords           | int    | 0       |      |
| isUpdating           | bool   | 0       |      |
| footer               | string |         | 512  |
| isRemoteReachable    | bool   | 1       |      |
| exitCode             | int    | 0       |      |
| mode                 | choice | 25      |      |
| isQuitConfirmActive  | bool   | 0       |      |
| isClearConfirmActive | bool   | 0       |      |
| commandLines         | string |         | 4096 |
| source               | string | HISTORY | 64   |
| focusedPane          | choice | 0       |      |
| historyState         | choice | 0       |      |
| isZoomed             | bool   | 0       |      |
| isCompareMode        | bool   | 0       |      |
| compareTarget        | string |         | 512  |
| isAllFilesMode       | bool   | 0       |      |
| isFullFileMode       | bool   | 0       |      |
| isSplitDiff          | bool   | 0       |      |
| isIgnoreWhitespace   | bool   | 0       |      |
| fileHistoryPath      | string |         | 1024 |
| activeModal          | choice | 0       |      |
| filterText           | string |         | 512  |
| isFilterLocked       | bool   | 0       |      |
| toastMessage         | string |         | 512  |
| lastActivity         | int64  | 0       |      |
| setupStep            | choice | 0       |      |
| clonePath            | string |         | 1024 |
+----------------------+--------+---------+------+

## git

+----------------------+--------+---------+------+
| id                   | type   | default | max  |
+======================+========+=========+======+
| gitEnvironment       | choice | 0       |      |
| operation            | choice | 0       |      |
| workingTree          | int    | 0       |      |
| timeline             | int    | 0       |      |
| remote               | int    | 0       |      |
| modifiedCount        | int    | 0       |      |
| commitsAhead         | int    | 0       |      |
| commitsBehind        | int    | 0       |      |
| hasUpstream          | int    | 0       |      |
| isDetached           | int    | 0       |      |
| isTitTimeTravel      | int    | 0       |      |
| isUsingLfs           | int    | 0       |      |
| isLfsReady           | int    | 0       |      |
| isMerging            | int    | 0       |      |
| isRebasing           | int    | 0       |      |
| hasOriginalStash     | int    | 0       |      |
| isLfsBinaryAvailable | int    | 0       |      |
| currentBranch        | string |         | 1024 |
| currentHash          | string |         | 1024 |
| remoteUrl            | string |         | 1024 |
| titStash             | string |         | 1024 |
| originalBranch       | string |         | 1024 |
| originalHead         | string |         | 1024 |
| pinOriginalHead      | string |         | 1024 |
| headHash             | string |         | 1024 |
| mergeName            | string |         | 1024 |
| commitDate           | string |         | 1024 |
| remoteHead           | string |         | 1024 |
+----------------------+--------+---------+------+

## chain

+---------------+-------+---------+-----+
| id            | type  | default | max |
+===============+=======+=========+=====+
| shellExited   | int   | 1       |     |
| numShellExits | int   | 0       |     |
| winsize       | int64 | 0       |     |
+---------------+-------+---------+-----+
