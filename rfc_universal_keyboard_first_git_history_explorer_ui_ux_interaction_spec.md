# RFC: Universal Keyboard-First Git History Explorer

- **Status:** Locked Specification (Ready for Implementation Planning)
- **Target Consumers:** COUNSELOR / TELECASTER
- **Scope:** UI/UX Architecture, State Machine, Interaction Contract, and Component Hierarchy
- **Target Environment:** Framework-agnostic GUI component tree (e.g., `juce::Component` contract) rendered to ANSI terminal (`>= 70x20`), supporting keyboard (Vim/tmux) and mouse input.

---

## 1. Executive Summary & Design Philosophy

Standard Git interfaces expose internal plumbing (hashes, refspecs, raw unified hunks, staging semantics) that create cognitive friction for non-developers while burying high-frequency developer workflows behind multi-step commands.

This RFC specifies a **strictly read-only Git History Explorer** built around a **2-Pane Vertical Sliding Window**. It pairs plain-language visual semantics with strict **Vim/tmux keyboard ergonomics** and one-key hash/path yanking for seamless human-and-agent workflows.

### 1.1 Core Goals
1. **Snapshot-First Mental Model:** Present history as browsable project snapshots over time rather than cryptic patch streams.
2. **Zero-Risk Exploration:** Strictly read-only. No operation may mutate the working tree, index, `HEAD`, or refs.
3. **2-Pane Clarity at Any Terminal Size:** Support a `70x20` minimum viewport floor without cramped 3-column truncation or stacked micro-panes.
4. **Vim/tmux Native Ergonomics:** Full conformance to Vim/tmux navigation, window focus, split resizing, yank, and search conventions.
5. **Agent-Ready Identification:** Keep commit SHAs visible under aggressive pane resizing and copyable (`sha`, full `sha`, `path`, `sha:path`) in a single keystroke.
6. **Framework-Agnostic Component Contract:** Define layout, focus, overflow, and state rules independently of the underlying renderer.

### 1.2 Explicit Non-Goals (Out of Scope for v1)
- No `git blame` / line annotation view.
- No mutating Git operations (stage, unstage, commit, checkout, reset, revert, rebase, branch switching).
- No multi-branch `--all` topology graph (state machine is scoped strictly to the current/selected branch).
- No arbitrary commit-to-commit (`C1..C2`) comparison.
- No hex dump or force-open preview for binary or oversized files.

---

## 2. Vocabulary Translation Layer

Primary UI surfaces MUST use plain-language labels while keeping exact Git identifiers accessible via left-anchored short SHAs and the Commit Inspect Modal (`K`).

| Git Internal Term | Primary UI Label | Rendering & Detail Notes |
| :--- | :--- | :--- |
| Commit | `Version` / `Snapshot` | Row shows `[7-char SHA] [Subject] [Relative Time]`. |
| `HEAD` | `Current` | Highlighted pill badge on the `HEAD` commit row. |
| Dirty Working Tree | `Unsaved Changes` | Pinned synthetic row at index `0` of `Timeline` when dirty. |
| `A / M / D / R` | `[A] Added`, `[M] Changed`, `[D] Removed`, `[R] Renamed` | Always pair color with explicit letter/icon for accessibility. |
| `@@ -a,b +c,d @@` | Clean line-range divider | Render as subtle divider (e.g., `── lines 12–25 ──`). |
| `C~1..C` | Default diff | Implicitly shows what the selected version changed. |
| `C..HEAD` / `C..WT` | `Compare: <sha> -> Current` / `Unsaved` | Explicit badge in `Files` and `Viewer` headers. |

---

## 3. Layout Architecture: 2-Pane Vertical Sliding Window

The viewport is always composed of:
1. **Top Bar (1 row):** Repository name/path, active branch badge, active state indicator, `? Help` hint.
2. **Main Split Container (Remaining height):** Always exactly **2 vertical panes** (`Left | Right`) separated by an adjustable vertical divider.
3. **Context Footer Bar (1 row):** 5–6 context-sensitive key hints for the currently focused pane, plus transient toast notifications (e.g., `Copied a1b2c3d`).

### 3.1 Navigation States

#### State 1: History (`Timeline | Files`)
- **Left Pane (`Timeline`):** Virtualized list of commits on the selected branch, plus pinned `Unsaved Changes` row at index `0` if the working tree is dirty.
- **Right Pane (`Files`):** Compact 1–2 line commit summary header at top + hierarchical file tree for the selected commit/diff.
- **Live Preview:** Moving the cursor (`j`/`k`) in `Timeline` immediately updates `Files` (debounced async load with cancellation).

#### State 2: Inspect (`Files | Viewer`)
- **Left Pane (`Files`):** The file tree slides to the left pane, retaining selection and scroll position.
- **Right Pane (`Viewer`):** Displays the diff or full file content for the selected file, with a pinned header showing `sha:path` (or `UNSAVED:path`) and active mode badges.
- **Live Preview:** Moving focus to `Files` and scrubbing (`j`/`k`) immediately updates `Viewer`.

```text
STATE 1: HISTORY                         STATE 2: INSPECT
+-------------------+-----------------+  +---------------+-----------------------+
| [1] TIMELINE      | [2] FILES       |  | [1] FILES     | [2] VIEWER            |
| * Unsaved Changes | sha Subject ... |  | > src/        | sha:src/db/conn.cpp   |
| * a1b2c3d Fix ... | [K: Full Msg..] |  |  [M] conn.cpp | [Split Diff | v:Full] |
| * f9e8d7c Add ... |-----------------|  |  [A] util.cpp |  41 | ... | 41 | ...  |
| ...               | [M] src/conn.cpp|  |  [D] test.cpp |  42-| ... | 42+| ...  |
| [/ filter...]     | [t] All Files   |  |               |                       |
+-------------------+-----------------+  +---------------+-----------------------+
        Enter / l on file  ─────────────────────────►
        ◄─────────────────────────  Esc / h past Files
```

### 3.2 Overflow, Clipping, and Reflow Contracts
- **Tree & List Panes (`Timeline`, `Files`):**
  - **Non-wrapping.** Rows render at natural content length on a virtual horizontal plane; shrinking the pane width visually clips/truncates overflow on the right edge.
  - **Fixed row height (`1 row` per entry).** Guarantees $O(1)$ scroll offset calculation and virtualization on large repositories.
- **Content Pane (`Viewer`):**
  - **Flex + Reflow.** Long lines soft-wrap to the available column width (with clear wrap continuation markers in the gutter).

### 3.3 Viewport Floor, Pane Clamping & Auto-Adaptive Diff
- **Minimum Terminal Size:** `70 cols x 20 rows`.
- **Pane Width Clamping:**
  - Define `minLeftWidth` and `minRightWidth` (recommended floor at `70` cols: `minLeftWidth = 33`, `minRightWidth = 33` with `4` cols border/divider chrome, OR configurable `minLeft = 24`, `minRight = 30` if slack is desired at `70` cols; clamp strictly so neither pane ever renders below its minimum).
  - Divider resizing (`Ctrl-w <` / `Ctrl-w >` or mouse drag) is clamped to `[minLeftWidth, viewportWidth - minRightWidth - chromeCols]`. When `viewportWidth <= minLeftWidth + minRightWidth + chromeCols`, divider movement is a no-op.
- **Viewer Auto-Adaptive Diff Mode:**
  - Computed dynamically from `viewerInnerWidth` on every layout pass:
    - `viewerInnerWidth >= minSplitDiffWidth` (recommended default: **`100 cols`**, minimum viable: `80 cols`): Automatically renders **Split L/R Diff** (synchronized vertical scroll; base on left, target on right).
    - `viewerInnerWidth < minSplitDiffWidth` (always true at `70x20`): Automatically falls back to **Inline/Stacked Diff**.
  - Manual toggle (`s`) switches between Split and Inline only when `viewerInnerWidth >= minSplitDiffWidth`; resizing below threshold forces Inline cleanly without error.

---

## 4. State Machine & Git Data Semantics

### 4.1 Branch Scope
- The explorer operates strictly on the **currently selected branch** supplied by the host state machine.
- Commit traversal follows the branch's history (`HEAD` backwards).

### 4.2 Unsaved Changes (Dirty Working Tree)
- Whenever the working tree contains **staged, unstaged, or untracked** files, a synthetic row `Unsaved Changes` is pinned at index `0` of `Timeline`.
- Selecting `Unsaved Changes`:
  - `Files` lists all staged, unstaged, and untracked files (merged into a single clean change list; untracked files marked `[A] Added`).
  - `Viewer` diffs `HEAD` vs. the live file on disk.
- When the working tree becomes clean, the synthetic row is omitted.

### 4.3 Diff & Compare Modes
1. **Default Mode (Commit vs. Parent):**
   - Selected commit `C` -> diffs `C~1` vs `C`. (Root commit diffs empty tree vs `C`.)
   - Selected `Unsaved Changes` -> diffs `HEAD` vs live working tree.
2. **Compare-With-Current Mode (`c` toggle):**
   - Available when any past commit `C` is selected.
   - Diff target is **automatically resolved**:
     - If working tree is **dirty** -> diffs `C` vs `Unsaved Changes` (live working tree).
     - If working tree is **clean** -> diffs `C` vs `HEAD` (`Current`).
   - Selecting `Unsaved Changes` or `HEAD` while in Compare Mode displays an empty/no-op diff notice or disables the toggle cleanly.
   - Displays a prominent header badge in `Files` and `Viewer`: `[Compare: a1b2c3d -> Unsaved]` or `[Compare: a1b2c3d -> Current]`.
   - Pressing `c` again or `Esc` exits Compare Mode.

### 4.4 Dual-Mode File Tree (`Files` Pane)
- **Changed Files Mode (Default):** Displays only files affected by the active diff, structured as a collapsible directory tree with folder-level summary badges (e.g., `+2 ~3 -1`). Single-child directory chains may be compacted (e.g., `src/db/`) for vertical economy.
- **All Files Mode (`t` toggle):** Displays the complete repository directory tree at the selected commit snapshot (or working tree), preserving status badges (`[M]`, `[A]`, `[D]`, `[R]`) on changed files.

### 4.5 Dual-Mode Content Viewer (`Viewer` Pane)
- **Diff Mode (Default):**
  - Renders Split L/R or Inline diff based on `viewerInnerWidth`.
  - Word/character-level intra-line highlighting on modified lines.
  - Whitespace-change filter toggle (`w`).
  - Renamed files show rename banner (`old/path -> new/path`) and content diff.
- **Full File Mode (`v` toggle):**
  - Renders the complete file content at the selected revision (or disk for `Unsaved Changes`) with line numbers and soft wrap.
- **Binary & Large File Policy (Metadata Stub Only):**
  - Files detected as binary (NUL byte / Git binary attribute) or exceeding `maxTextPreviewBytes` (recommended default: `1 MB` or `20,000` lines) MUST NOT be loaded into the text buffer.
  - Render a clean centered metadata stub card:
    - File path & detected type/extension
    - Badge: `[BINARY FILE]` or `[LARGE FILE]`
    - Size delta: `Old Size -> New Size` (e.g., `1.2 MB -> 1.4 MB`, or `Added: 4.8 MB`)
    - No hex dump or force-open action.

---

## 5. Hash Visibility, Commit Messages & Agent Workflow

### 5.1 Left-Anchored Short SHA
Because `Timeline` clips horizontal overflow on the right when narrowed, the 7-character short SHA **MUST be left-anchored** before the commit subject:
```text
* a1b2c3d Add auth connector                  (3h ago)
```
Narrowing the pane truncates the subject/timestamp, never the hash.

### 5.2 Commit Message Display (Two-Layer Pattern)
1. **Inline Summary Header (State 1, top of `Files` pane):**
   - 1–2 rows pinned above the file tree:
     - Line 1: `<short_sha>  <subject> (<author>, <relative_time>)`
     - Line 2 (only if multi-line body exists): `[K: Full Message...]`
2. **Commit Inspect Modal (`K` or Right-Click):**
   - Floating centered modal over dimmed underlying panes; accessible from **both State 1 and State 2**.
   - Content:
     - Full 40-char SHA (with `[y: Copy]` hint)
     - Parent SHA(s)
     - Author name & email
     - Exact ISO timestamp + relative time
     - Refs / tags attached to the commit
     - Full word-wrapped commit message body (scrollable with `j`/`k`, `Ctrl-d`/`Ctrl-u`)
     - Diffstat summary (`X files changed, +Y -Z`)
   - Closes on `Esc`, `q`, or `K`.

### 5.3 One-Key Yank Contract (Agent Communication)
Every yank writes to the system clipboard (via host clipboard / OSC 52 fallback) and triggers a non-blocking 2-second status-bar toast (`Copied <value>`).

| Key | Active Pane | Copied Payload | Example |
| :--- | :--- | :--- | :--- |
| `y` | `Timeline` | 7-char short SHA | `a1b2c3d` |
| `Y` | `Timeline` | 40-char full SHA | `a1b2c3d4e5f6...` |
| `y` | `Files` | Relative file path | `src/db/connector.cpp` |
| `Y` | `Files` | Git object spec (`sha:path`) | `a1b2c3d:src/db/connector.cpp` |
| `yc` | Any pane | Active commit 7-char short SHA | `a1b2c3d` |
| `y` / `Y` | `Commit Inspect Modal` | Short SHA / Full 40-char SHA | `a1b2c3d` / `a1b2c3d4...` |
| Left-Click | Header SHA badge | Active commit 7-char short SHA | `a1b2c3d` |

*(Note: When `Unsaved Changes` is active, `Y` in `Files` copies the relative path cleanly without a bogus hash prefix.)*

---

## 6. Contextual Fuzzy Filter (`/`) & File History (`H`)

### 6.1 Inline Contextual Filter (`/`)
Pressing `/` opens an inline input bar at the bottom of the **currently focused pane**.
- **Live Filtering:** Filters in place on every keystroke.
- **`Enter`:** Locks the active filter and returns keyboard focus to the pane's list/viewer (filter badge remains visible).
- **`Esc`:** Clears the filter and restores full content.

| Focused Pane | Filter Behavior |
| :--- | :--- |
| `Timeline` | Fuzzy-matches across **hash prefix, subject, author, and refs**. Queries of 4–40 hex characters rank exact SHA-prefix matches first. Pressing `Enter` on a single match jumps directly to it. |
| `Files` | Fuzzy-matches relative file paths. Prunes non-matching directories so only matching branches remain visible. Applies to both `Changed Files` and `All Files` modes. |
| `Viewer` | Standard in-file text search highlighting matches; `n` / `N` jumps to next/previous match. |

### 6.2 Single-File History (`H`)
- Triggered from `Files` (in either State 1 or State 2) when a file leaf is focused.
- Filters `Timeline` to commits that touched that file (following renames via `--follow` semantics).
- Transitions to **State 1 (`Timeline | Files`)** with focus on `Timeline` and displays a persistent filter banner:
  `Filter: src/db/connector.cpp [Esc to clear]`
- Pressing `Esc` clears the file-history filter and restores the full branch timeline.

---

## 7. Complete Keyboard (Vim/tmux) & Mouse Contract

### 7.1 Focus Ring & Visual Hierarchy
- **Active Pane:** Bright accent border and highlighted title bar.
- **Inactive Pane:** Dimmed border and muted title bar.
- **Modal Active:** Both background panes dimmed; modal border accented.

### 7.2 Keyboard Bindings

#### Navigation & Scrolling
| Key | Action |
| :--- | :--- |
| `j` / `k` (or `Down` / `Up`) | Move selection / scroll line down or up |
| `gg` / `G` | Jump to top / bottom of list or file |
| `Ctrl-d` / `Ctrl-u` | Half-page down / up |
| `h` / `l` (in `Files`) | Collapse directory / expand directory (or open file -> State 2) |
| `Enter` (in `Timeline`) | Move focus to `Files` |
| `Enter` (in `Files`) | Toggle directory; on file leaf -> transition to State 2 (`Viewer` focused) |
| `h` (in `Files` at State 2, or `Esc`) | Return from State 2 to State 1 (`Timeline \| Files`) |
| `]c` / `[c` (in `Viewer`) | Jump to next / previous diff hunk |

#### Window, Focus & Resize (Vim/tmux Standard)
| Key | Action |
| :--- | :--- |
| `Ctrl-w h` / `Ctrl-w l` | Focus Left pane / Right pane |
| `Ctrl-w w` | Cycle focus between Left and Right panes |
| `Ctrl-w <` / `Ctrl-w >` | Decrease / increase active pane width (step: 4 cols, clamped) |
| `Ctrl-w =` | Reset split ratio to 50/50 |
| `Ctrl-w z` (or `z`) | Toggle Pane Zoom (expand focused pane to 100% width / restore) |

#### Feature Toggles & Actions
| Key | Context | Action |
| :--- | :--- | :--- |
| `t` | `Files` | Toggle `Changed Files` vs `All Files` |
| `v` | `Viewer` | Toggle `Diff` vs `Full File` |
| `s` | `Viewer` | Toggle `Split L/R` vs `Inline` diff (when width permits) |
| `w` | `Viewer` | Toggle ignore whitespace changes |
| `c` | Global | Toggle Compare-With-Current (`C` vs `Unsaved`/`HEAD`) |
| `K` | Global | Toggle Commit Inspect Modal |
| `H` | `Files` | Filter `Timeline` by selected file history (`--follow`) |
| `/` | Global | Open contextual inline filter/search in focused pane |
| `n` / `N` | `Viewer` | Next / previous search match |
| `y` / `Y` / `yc` | Contextual | Yank SHA, full SHA, path, or `sha:path` (see Section 5.3) |
| `?` | Global | Toggle Help / Keymap Modal |
| `q` | Modal / Root | Close modal; at root (optional host-configurable exit) |

### 7.3 Deterministic `Esc` Precedence Stack
Pressing `Esc` MUST resolve strictly in this order (consuming the event at the first matching layer):
1. Close active modal (`Commit Inspect Modal` or `Help Modal`).
2. Cancel active `/` filter input typing mode (restoring pre-edit filter or clearing).
3. Clear locked pane filter (`Timeline` filter, `Files` filter, `Viewer` search highlight, or `H` File History filter).
4. Exit Compare-With-Current mode (`c`).
5. Exit Pane Zoom (`z`) if zoomed.
6. Transition from **State 2 (`Files | Viewer`)** back to **State 1 (`Timeline | Files`)**.

### 7.4 Mouse Interaction Contract
- **Left Click on Pane:** Focus pane and select clicked item.
- **Left Click on File in State 1:** Select file; **Double-Click** transitions to State 2 (`Viewer`).
- **Left Click on Header SHA:** Copy short SHA + show toast.
- **Right Click on Commit Row or Commit Header:** Open `Commit Inspect Modal` (`K`).
- **Drag Vertical Divider:** Live resize left/right split ratio (clamped to min widths).
- **Mouse Wheel:** Scroll hovered pane vertically without stealing keyboard focus.

---

## 8. Framework-Agnostic Component Architecture

Designed to map cleanly onto a retained-mode GUI component tree (e.g., `juce::Component`) rendered to ANSI cells.

### 8.1 Component Hierarchy
```text
HistoryExplorerRoot
├── TopStatusBar               (1 row: repo, branch, state, ? hint)
├── SplitPaneContainer         (flex height: manages Left/Right bounds + divider drag)
│   ├── LeftSlot               (mounts TimelinePane in State 1; FilesPane in State 2)
│   ├── VerticalDividerHandle  (1 col interactive drag handle)
│   └── RightSlot              (mounts FilesPane in State 1; ViewerPane in State 2)
├── ContextFooterBar           (1 row: active pane hints + transient toast)
└── OverlayLayer               (z-indexed above SplitPaneContainer when active)
    ├── CommitInspectModal
    └── HelpKeymapModal
```

### 8.2 Unidirectional State Model
```text
AppState
├── layoutState:        { HISTORY | INSPECT }
├── focusedPane:        { LEFT | RIGHT }
├── splitRatio:         float (clamped on resized())
├── isZoomed:           bool
├── activeModal:        { NONE | COMMIT_INSPECT | HELP }
├── branchName:         string
├── isWorkingTreeDirty: bool
├── timeline:
│   ├── entries:        Vector<CommitEntry>  (index 0 = UnsavedChanges if dirty)
│   ├── selectedIndex:  int
│   ├── filterQuery:    string
│   └── fileHistoryPath: Optional<string>
├── compareWithCurrent: bool
├── files:
│   ├── mode:           { CHANGED_ONLY | ALL_FILES }
│   ├── treeNodes:      FlattenedVisibleTree
│   ├── selectedPath:   string
│   └── filterQuery:    string
├── viewer:
│   ├── mode:           { DIFF | FULL_FILE }
│   ├── diffStylePref:  { AUTO_SPLIT | INLINE }
│   ├── ignoreSpace:    bool
│   ├── searchQuery:    string
│   └── contentState:   { LOADING | DIFF_DATA | FILE_DATA | METADATA_STUB | EMPTY }
└── toast:              Optional<{ message: string, expiresAt: Timestamp }>
```

### 8.3 Performance & Async Cancellation Contract
- **List Virtualization:** `TimelinePane` and `FilesPane` MUST only measure/paint rows intersecting the visible viewport bounds.
- **Debounced Async Loading:** Rapid `j`/`k` scrubbing in `Timeline` or `Files` MUST debounce Git backend queries (~30–50 ms) and attach a monotonic `requestId` / cancellation token so stale results are discarded and never overwrite newer selections.
- **Layout Responsiveness:** `SplitPaneContainer::resized()` computes pane bounds, clamps divider position, and notifies `ViewerPane` of `viewerInnerWidth` so Split/Inline diff layout switches synchronously on terminal resize.

---

## 9. Edge Cases & Acceptance Criteria (For Implementation Plan)

COUNSELOR / TELECASTER should structure verification around these mandatory cases:

1. **Empty / Unborn Repository:** Graceful empty state in `Timeline` (`No commits yet`) while still showing `Unsaved Changes` if untracked files exist.
2. **Root Commit:** Selecting the initial commit cleanly shows all files as `[A] Added` with full green diff (no `C~1` error).
3. **Dirty Working Tree:** Staged, unstaged, and untracked files all appear under `Unsaved Changes`; diffing compares `HEAD` against live disk content.
4. **Compare-With-Current (`c`):** Correctly switches target between `Unsaved Changes` (when dirty) and `HEAD` (when clean), updating headers and file tree accurately.
5. **Renamed Files:** Displayed with `[R]` badge and `old -> new` header; `H` (File History) tracks commits prior to the rename.
6. **Binary & Large Files:** Renders metadata stub card with old/new sizes and badge; never emits raw binary bytes to the ANSI buffer.
7. **`70x20` Minimum Viewport:** No overlapping text, no crashes, divider safely clamped, `Viewer` automatically in Inline diff mode, left-anchored SHA remains fully readable.
8. **Dynamic Resize Across Threshold:** Resizing terminal from `70` cols to `140` cols and back smoothly transitions `Viewer` between Inline and Split L/R diff without losing scroll line position.
9. **Strict `Esc` Stack:** Verified step-by-step unwinding from Modal -> Filter Input -> Locked Filter -> Compare Mode -> Zoom -> State 2 to State 1.
10. **Rapid Scrubbing:** Holding `j`/`k` across 500+ commits keeps UI responsive with zero stale-diff flicker.