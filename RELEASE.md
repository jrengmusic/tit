# tit v0.0.1

Terminal Interface for git

## What's New

- Release lane: a signed macOS pkg and Windows x64 and arm64 installers, uploaded to the GitHub release.
- First C++ release: JUCE 8 and JAM replace Go, Bubble Tea, and Lip Gloss. The binary is tit. The Go tit and its .toml files keep working.
- State -- the state of the repository decides the menu. An action that git would reject is not in the menu.
- Menus and keys -- one menu for each operation state. Every key is a row of ~/.config/tit/settings.md.
- History -- one browser: the commits, the files of a commit, the diff of a file. Search, function history, incoming and outgoing commits, and working tree changes use the same browser.
- Protocols -- dirty operations, the conflict resolver, time travel, pin, the branch picker, and three rebase actions that never need a force push.
- Setup -- the SSH wizard, init, clone, remotes, preferences, auto-update, themes, and Git LFS.
- Banner -- the TIT logo in tit --help and beside the menu.

## Platforms

| Platform | Architecture       | Format                            |
| -------- | ------------------ | --------------------------------- |
| macOS    | universal          | .pkg (signed, notarized)          |
| Windows  | x64                | .exe installer                    |
| Windows  | arm64              | .exe installer                    |

## Installation

macOS: open the .pkg. It installs `tit` on your PATH.

Windows: run the installer. It installs `tit.exe` and adds its folder to your user PATH.
