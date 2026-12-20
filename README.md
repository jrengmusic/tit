# TIT
**Terminal Interface for git**

I have severe git skills issues. TIT is a git tool for a user who is not a git expert. It always shows what is possible in the actual state of the repository. If it is in the menu, it works.

---

## Why

Git commands fail when you need them most. TIT's interface is a pure function of git state. If git would reject an action, the action is not in the menu. Destructive operations always ask first.

The Go TIT proved the principle. Its presentation did not. The file history was hard to read and hard to understand. Almost every text box was a hand-rolled editor with some effort at vim parity. We had the data. The rendering was limited by our past knowledge, and by the limits of Go and Lip Gloss.

This TIT keeps every feature, and fixes the design. Design by contract.

---

## Architecture

TIT is not a byte-to-byte translation. It conforms to every other project I build: a manifest, built with cast. A terminal interface can be built like any native GUI on the JAM clean-room contract: every view is a component, and every look comes from the style sheet. TIT paints those components into the terminal through its own peer. TIT is terminal agnostic, and it renders its pixels itself.

There is one state machine. Every command, callback, and keyboard shortcut goes through one command manager. Every text view and every text input is one text editor, with full features. History is one browser over one source of records: from the commits at the top, down to each file of a commit. Each feed builds the same widget, and the data decides what it shows. Isn't that the whole premise of TIT?

The design is in [ARCHITECTURE.md](ARCHITECTURE.md). The behavior is in [SPEC.md](SPEC.md).

---

## What

### State

TIT reads the repository on five axes before it builds the menu: the environment, the working tree, the timeline against the remote, the operation in progress, and the remote. The menu changes when the repository changes, also from another terminal.

### Menus and keys

Each operation state has its own menu: no repository, normal, merging, rebasing, conflicted, dirty operation, time travel, and pin. One key can mean a different command in each menu. Every key is a row of `settings.md`, and you can change it.

### History

History is one browser with three levels: the commits, the files of the selected commit, and the diff of the selected file. The same browser shows a search through history, the history of one function, the commits that a pull or a push gives, and the changes of the working tree. The commits are cached, 100 by default.

### Protocols

A pull or a time travel with uncommitted changes keeps your changes, does the operation, and puts the changes back. Conflicts open in a 2-column Ours and Theirs conflict resolver. Amend commits and replaces HEAD immediately with `--force-with-lease` when a remote exists. Time travel explores a past commit. Pin resets the branch to a past commit and marks it, and unpin returns. The branch picker switches, adds, merges, deletes, and rebases. Pull with rebase, rebase onto a branch, and interactive rebase work only on commits that are not pushed, so no force push is ever needed.

### Setup

A first run with no SSH key opens a wizard that makes a key and shows it. TIT can init a repository, clone one, and add a remote. Preferences set auto-update, its interval, and the count of history commits. TIT ships one theme written to `~/.config/tit/theme.md`. Repositories with Git LFS work: TIT fetches and checks out the LFS files.

### Banner

The TIT logo shows in `tit --help` and beside the menu.

---

## How

**Requirements:** C++17 compiler, CMake, Ninja, ccache, jam, cast. At run time: git; Git LFS for LFS repositories; `ssh-keygen` and `ssh-add` for the SSH wizard.

```bash
cast cast/spell.md --debug     # Debug build, installed to ~/.local/bin/tit
cast cast/spell.md --no-sign   # Release build, not signed
cast cast/spell.md             # Release build, signed installer, GitHub release
```

Run `tit` in a terminal, in a folder. `tit --help` prints the guide. `tit --version` prints the version.

The config lives in `~/.config/tit/`. `settings.md` and `theme.md` are written with their defaults on the first launch. A file with an error keeps the built-in defaults, and the footer shows the error. A change to a file takes effect at once, with no restart. TIT never reads or changes the `.toml` files of the Go TIT.

macOS: the installer is a signed and notarized pkg for `arm64` and `x86_64`. It installs `/opt/tit/tit` and links `~/.local/bin/tit` to it.

Windows: x64 and arm64 installers, signed. The installer installs `tit.exe` and adds its folder to your user PATH. TIT runs in a terminal with a Windows console, such as END.

---

## License

MIT

---

*conceived with [CAROL](https://github.com/jrengmusic/carol)*

Rock 'n Roll!

**JRENG!**
