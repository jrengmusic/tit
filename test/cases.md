# Test Cases

| name                             | type      | state                      | args      | keys                      | check            |
| -------------------------------- | --------- | -------------------------- | --------- | ------------------------- | ---------------- |
| state-not-repo                   | state     | not-repo                   |           |                           |                  |
| state-not-repo-files             | state     | not-repo-files             |           |                           |                  |
| state-unborn-clean               | state     | unborn-clean               |           |                           |                  |
| state-unborn-dirty               | state     | unborn-dirty               |           |                           |                  |
| state-no-remote-clean            | state     | no-remote-clean            |           |                           |                  |
| state-no-remote-dirty            | state     | no-remote-dirty            |           |                           |                  |
| state-in-sync-clean              | state     | in-sync-clean              |           |                           |                  |
| state-in-sync-dirty              | state     | in-sync-dirty              |           |                           |                  |
| state-ahead-clean                | state     | ahead-clean                |           |                           |                  |
| state-ahead-dirty                | state     | ahead-dirty                |           |                           |                  |
| state-behind-clean               | state     | behind-clean               |           |                           |                  |
| state-behind-dirty               | state     | behind-dirty               |           |                           |                  |
| state-diverged-clean             | state     | diverged-clean             |           |                           |                  |
| state-diverged-dirty             | state     | diverged-dirty             |           |                           |                  |
| state-diverged-conflict-ready    | state     | diverged-conflict-ready    |           |                           |                  |
| state-no-upstream-clean          | state     | no-upstream-clean          |           |                           |                  |
| state-no-upstream-dirty          | state     | no-upstream-dirty          |           |                           |                  |
| state-remote-unreachable         | state     | remote-unreachable         |           |                           |                  |
| state-merging-resolved           | state     | merging-resolved           |           |                           |                  |
| state-conflicted-merge           | state     | conflicted-merge           |           |                           |                  |
| state-conflicted-rebase          | state     | conflicted-rebase          |           |                           |                  |
| state-rebasing-resolved          | state     | rebasing-resolved          |           |                           |                  |
| state-rebasing-interactive-ready | state     | rebasing-interactive-ready |           |                           |                  |
| state-time-travel-clean          | state     | time-travel-clean          |           |                           |                  |
| state-time-travel-dirty          | state     | time-travel-dirty          |           |                           |                  |
| state-detached-external          | state     | detached-external          |           |                           |                  |
| state-pinned-clean               | state     | pinned-clean               |           |                           |                  |
| state-pinned-dirty               | state     | pinned-dirty               |           |                           |                  |
| state-dirty-op-pull              | state     | dirty-op-pull              |           |                           |                  |
| state-multi-branch               | state     | multi-branch               |           |                           |                  |
| state-large-history              | state     | large-history              |           |                           |                  |
| state-stale-index-lock           | state     | stale-index-lock           |           |                           |                  |
| state-stale-markers              | state     | stale-markers              |           |                           |                  |
| state-lfs-tracked                | state     | lfs-tracked                |           |                           |                  |
| state-unicode-names              | state     | unicode-names              |           |                           |                  |
| cli-01                           | cli       |                            | --version |                           |                  |
| cli-02                           | pty-cli   |                            | --help    |                           |                  |
| cli-03                           | cli       |                            | --help    |                           |                  |
| cli-04                           | cli       |                            | --bogus   |                           |                  |
| cli-05                           | pty-check | stale-index-lock           |           |                           | no-index-lock    |
| cli-06                           | pty-check | stale-markers              |           |                           | no-time-travel   |
| cli-07                           | pty-check | in-sync-clean              |           |                           | config-created   |
| cli-08                           | pty-check | in-sync-clean              |           |                           | invalid-settings |
| cli-09                           | pty-check | in-sync-clean              |           |                           | invalid-theme    |
| cli-10                           | pty-check | in-sync-clean              |           |                           | resize           |
| fuzzy-files-ascii                | fuzzy     | unicode-names              |           | h,t,/,alpha,<enter>       |                  |
| fuzzy-files-composed             | fuzzy     | unicode-names              |           | h,t,/,café,<enter>        |                  |
| fuzzy-files-decomposed           | fuzzy     | unicode-names              |           | h,t,/,résumé,<enter>     |                  |
| fuzzy-files-fullwidth            | fuzzy     | unicode-names              |           | h,t,/,ＡＢＣ,<enter>      |                  |
| fuzzy-timeline-ascii             | fuzzy     | unicode-names              |           | h,/,alpha,<enter>         |                  |
| fuzzy-timeline-composed          | fuzzy     | unicode-names              |           | h,/,café,<enter>          |                  |
| fuzzy-timeline-decomposed        | fuzzy     | unicode-names              |           | h,/,résumé,<enter>       |                  |
| fuzzy-timeline-fullwidth         | fuzzy     | unicode-names              |           | h,/,ＡＢＣ,<enter>        |                  |
