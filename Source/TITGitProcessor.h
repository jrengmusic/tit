/**
 * @file TITGitProcessor.h
 * @brief Background git query, mutation, and lock-free record streaming processor.
 */

#pragma once
#include <jam.h>
#include "generated/Generated.h"
#include "TITModel.h"

/**
 * @class TITGitProcessor
 * @brief Asynchronous Git query, diff-preview, and PTY command orchestrator streaming lock-free state records into `TITModel`.
 *
 * Running `git status`, `git log`, `git fetch`, and multi-step rebase or time-travel commands on the TUI thread freezes
 * interactive navigation. `TITGitProcessor` splits repository work across dedicated background pools (`pool` for state
 * refreshes, `fetchPool` for network fetches, and `queryPool` for commit/file/preview reads) while running user-visible
 * mutations and ANSI diffs inside `RunProcessor` PTY chains (`console`, `patch`, `versions`). Worker threads serialize
 * results into the lock-free `records` `ByteFIFO`, and `setRecords()` drains them atomically onto `TITModel` on the
 * message thread.
 *
 * @code{.cpp}
 * TITGitProcessor gitProcessor;
 * gitProcessor.prepare();
 * gitProcessor.update();
 * @endcode
 *
 * @see TITModel, jam::RunProcessor
 */
class TITGitProcessor : private jam::AsyncUpdater
{
public:
    static constexpr int numVersions { 2 }; ///< Number of merge conflict sides (ours, theirs).
    static constexpr int noVersion { -1 };  ///< Sentinel indicating no conflict version selected.

    /** @brief Constructs the git processor and binds PTY run chains and feed-completion handlers. */
    TITGitProcessor();

    /** @brief Cancels pending async record-drain updates before destruction. */
    ~TITGitProcessor() override;

    /** @brief Prepares the record FIFO, console PTY chain, and `Id::directory` refresh attachment. */
    void prepare();

    /**
     * @brief Executes @p commandLines sequentially in `console`, falling back to @p fallbackCommandLines on non-zero exit.
     * @param commandLines          Primary shell commands to run in order.
     * @param fallbackCommandLines  Fallback commands run when a primary command exits non-zero.
     */
    void run (const jam::Strings& commandLines, const jam::Strings& fallbackCommandLines);

    /** @brief Fetches remote updates and refreshes repository state on the worker thread pool. */
    void update();

    /** @brief Cancels queued commands, closes the active PTY session, and writes the abort footer message. */
    void cancel();

    /** @brief Handles console PTY exit and advances to the next queued or fallback command line. */
    void setShellExit();

    /**
     * @brief Writes @p message to `.git/COMMIT_EDITMSG` for the next commit command.
     * @param message  Commit message text to persist.
     */
    void setCommitMessage (std::string_view message);

    /**
     * @brief Reads the full commit message of `HEAD` with trailing whitespace removed.
     * @return Full commit message of `HEAD`, or an empty string when unavailable.
     */
    jam::String getHeadCommitMessage() const;

    /**
     * @brief Runs a custom git log @p commandLine with @p argument and streams commits into `Id::reading`.
     * @param commandLine  Git log command template from `text::Git`.
     * @param argument     Query argument appended to @p commandLine.
     * @param path         Optional file path when running function-history queries.
     */
    void read (std::string_view commandLine, std::string_view argument, std::string_view path);

    /**
     * @brief Loads incoming and outgoing commits relative to @p upstream into `Id::reading`.
     * @param upstream  Upstream ref name (for example `@{u}`).
     */
    void readIncomingOutgoing (std::string_view upstream);

    /**
     * @brief Loads unmerged conflict files and their two side commands into `Id::conflict`.
     * @param labels  Display labels for the ours and theirs conflict sides.
     */
    void readConflicts (const jam::Strings& labels);

    /** @brief Loads local branches and tracking metadata into `Id::branches`. */
    void readBranches();

    /**
     * @brief Loads interactive-rebase commits in @p range into `Id::rebase`.
     * @param range  Git revision range to rewrite.
     */
    void readRebase (std::string_view range);

    /**
     * @brief Launches the two conflict-side preview commands in `versions`.
     * @param patchLines     Two command lines corresponding to ours and theirs.
     * @param fallbackTexts  Fallback text per side when the stage object is absent.
     */
    void readVersions (const jam::Strings& patchLines, const jam::Strings& fallbackTexts);
    /**
     * @brief Loads file statuses and diff stats for commit @p hash on demand and caches them in `TITModel::getProperties()`.
     * @param hash  Full commit SHA to inspect.
     */
    void readCommitFiles (std::string_view hash);

    /**
     * @brief Loads all repository file paths at revision @p rev into `Id::allFiles`.
     * @param rev  Commit hash or ref (defaults to `HEAD` when empty).
     */
    void readAllFiles (std::string_view rev);

    /**
     * @brief Loads `--follow` commit history for @p path into `Id::reading`.
     * @param path  Repository-relative file path.
     */
    void readFileHistory (std::string_view path);

    /**
     * @brief Loads file diffs comparing commit @p hash against `HEAD` or the dirty working tree into `Id::reading`.
     * @param hash     Base commit SHA to compare from.
     * @param isDirty  True to compare against the working tree; false to compare against `HEAD`.
     */
    void readCompare (std::string_view hash, bool isDirty);

    /**
     * @brief Loads the active file's diff, full content, or binary/large metadata stub from `TITModel::getProperties()`.
     * @param minSplitDiffWidth  Minimum viewer width in columns required for side-by-side split diff formatting.
     */
    void readFilePreview (int minSplitDiffWidth);

    /**
     * @brief Formats a unified diff string into a side-by-side ANSI split diff fitted to @p totalWidth columns.
     * @param unifiedDiff  Raw unified diff output.
     * @param totalWidth   Target viewer width in terminal columns.
     * @return ANSI-formatted side-by-side diff string.
     */
    static jam::String getSplitDiff (std::string_view unifiedDiff, int totalWidth);

    /** @brief Drains pending records from the lock-free `records` FIFO onto `TITModel::getProperties()` on the message thread. */
    void setRecords();

    /**
     * @brief Writes a TIT state marker file inside `.git/`.
     * @param fileName  Marker filename inside `.git/`.
     * @param text      Marker payload text.
     */
    void setMarker (std::string_view fileName, std::string_view text);

    /**
     * @brief Sets the rebase action (`pick`, `squash`, `fixup`, `reword`) for the selected rebase commit.
     * @param action  Action keyword string.
     */
    void setRebaseAction (std::string_view action);

    /**
     * @brief Updates the commit message text for the selected rebase commit.
     * @param message  New commit message.
     */
    void setRebaseMessage (std::string_view message);

    /** @brief Writes `.git/TIT_REBASE/todo` and reword message files for interactive rebase execution. */
    void setRebaseFiles();

    /**
     * @brief Moves the selected commit in `Id::rebase` by @p delta positions.
     * @param delta  Signed row offset (`-1` up, `+1` down).
     */
    void moveRebaseCommit (int delta);

    /**
     * @brief Creates or selects subdirectory @p name under the current directory and updates `Id::directory`.
     * @param name  Subdirectory name to create or enter.
     */
    void setRepositoryDirectory (std::string_view name);

    /** @brief Writes the default `.gitignore` into the active directory when absent. */
    void setGitIgnore() const;

    /**
     * @brief Creates or selects the clone target directory for @p url and updates `Id::directory`.
     * @param url  Remote repository URL used to derive the subdirectory name when `Id::clonePath` is empty.
     */
    void setCloneDirectory (std::string_view url);

    /**
     * @brief Generates an ed25519 SSH key pair for @p email in `~/.ssh/`.
     * @param email  Comment email embedded in the generated SSH key.
     */
    void addSshKey (std::string_view email);

    /**
     * @brief Walks upward from @p directory to locate the enclosing `.git` root.
     * @param directory  Starting working directory.
     * @return Repository root directory, or @p directory when not inside a git repository.
     */
    static jam::File getRepositoryDirectory (const jam::File& directory);

    /**
     * @brief Builds the `git push` command line for the current branch state in @p git.
     * @param git  The `Id::git` state subtree.
     * @return Full push command line.
     */
    static jam::String getPushLine (const jam::Properties& git);

    /**
     * @brief Builds the `git push --force` command line for @p git.
     * @param git  The `Id::git` state subtree.
     * @return Full force-push command line.
     */
    static jam::String getForcePushLine (const jam::Properties& git);

    /**
     * @brief Builds the `git push --force-with-lease` command line for @p git.
     * @param git  The `Id::git` state subtree.
     * @return Full force-with-lease push command line.
     */
    static jam::String getForceWithLeasePushLine (const jam::Properties& git);

    /**
     * @brief Builds the reset-hard-to-origin command sequence for @p git.
     * @param git  The `Id::git` state subtree.
     * @return Command lines to replace local history with remote.
     */
    static jam::Strings getReplaceLocalLines (const jam::Properties& git);

    /**
     * @brief Returns the upstream ref name (`@{u}` or `origin/<branch>`) for @p git.
     * @param git  The `Id::git` state subtree.
     * @return Upstream ref string.
     */
    static jam::String getUpstream (const jam::Properties& git);

    /**
     * @brief Builds the command lines to rewind HEAD to @p hash.
     * @param git   The `Id::git` state subtree.
     * @param hash  Target commit SHA.
     * @return Rewind command sequence.
     */
    static jam::Strings getRewindLines (const jam::Properties& git, std::string_view hash);

    /**
     * @brief Joins @p words with single spaces into one command line.
     * @param words  Command tokens.
     * @return Space-joined command line.
     */
    static jam::String getLine (const jam::Strings& words);

    /**
     * @brief Builds the TIT dirty-operation snapshot stash command lines for @p git.
     * @param git  The `Id::git` state subtree.
     * @return Stash push command sequence.
     */
    static jam::Strings getStashLines (const jam::Properties& git);

    /**
     * @brief Wraps @p changeSet with stash snapshot push and restore commands.
     * @param changeSet  Inner git commands to run cleanly.
     * @return Wrapped dirty-operation command sequence.
     */
    static jam::Strings getDirtyLines (const jam::Strings& changeSet);

    /**
     * @brief Builds commands to discard local changes and execute @p changeSet.
     * @param git        The `Id::git` state subtree.
     * @param changeSet  Follow-up commands after discard.
     * @return Discard-and-run command sequence.
     */
    static jam::Strings getDiscardLines (const jam::Properties& git, const jam::Strings& changeSet);

    /**
     * @brief Builds commands to return from time-travel to @p branch.
     * @param git     The `Id::git` state subtree.
     * @param branch  Original branch name to switch back to.
     * @return Return command sequence.
     */
    static jam::Strings getReturnLines (const jam::Properties& git, std::string_view branch);

    /**
     * @brief Builds commands to return from time-travel and merge into @p branch.
     * @param git     The `Id::git` state subtree.
     * @param branch  Original branch name.
     * @return Return-and-merge command sequence.
     */
    static jam::Strings getReturnMergeLines (const jam::Properties& git, std::string_view branch);

    /**
     * @brief Builds commands to abort a dirty operation and restore the TIT snapshot stash.
     * @param git  The `Id::git` state subtree.
     * @return Dirty-abort command sequence.
     */
    static jam::Strings getDirtyAbortLines (const jam::Properties& git);

    /**
     * @brief Builds commands to enter time-travel at commit @p hash.
     * @param git   The `Id::git` state subtree.
     * @param hash  Commit SHA to check out detached.
     * @return Time-travel command sequence.
     */
    static jam::Strings getTimeTravelLines (const jam::Properties& git, std::string_view hash);

    /**
     * @brief Builds commands to stage every chosen conflict resolution in @p conflict.
     * @param git       The `Id::git` state subtree.
     * @param conflict  The `Id::conflict` subtree holding per-file version choices.
     * @return Conflict resolution command sequence.
     */
    static jam::Strings getConflictLines (const jam::Properties& git, const jam::Properties& conflict);

    /**
     * @brief Builds commands to abort the active merge or rebase conflict state.
     * @param git  The `Id::git` state subtree.
     * @return Conflict abort command sequence.
     */
    static jam::Strings getConflictAbortLines (const jam::Properties& git);

    /**
     * @brief Returns the revision range for interactive rebase of unpushed commits.
     * @param git  The `Id::git` state subtree.
     * @return Rebase range argument.
     */
    static jam::String getRebaseRange (const jam::Properties& git);

    /**
     * @brief Builds the `git rebase -i` command line using TIT's generated sequence todo file.
     * @param git  The `Id::git` state subtree.
     * @return Interactive rebase command line.
     */
    static jam::String getRebaseLine (const jam::Properties& git);

    /**
     * @brief Builds fallback commands to persist the dirty-operation marker on conflict.
     * @param git  The `Id::git` state subtree.
     * @return Dirty-marker fallback command sequence.
     */
    static jam::Strings getDirtyMarkerLines (const jam::Properties& git);

    /**
     * @brief Builds commands to write the time-travel marker file.
     * @param git  The `Id::git` state subtree.
     * @return Time-travel marker command sequence.
     */
    static jam::Strings getTimeTravelMarkerLines (const jam::Properties& git);

    /**
     * @brief Builds commands to pin the branch at @p hash and record the original HEAD.
     * @param git   The `Id::git` state subtree.
     * @param hash  Commit SHA to pin at.
     * @return Pin command sequence.
     */
    static jam::Strings getPinMarkerLines (const jam::Properties& git, std::string_view hash);

    /**
     * @brief Builds commands to add or switch the `origin` remote to @p url.
     * @param git         The `Id::git` state subtree.
     * @param remoteLine  Base git remote command (`remoteAdd` or `remoteSetUrl`).
     * @param url         New remote URL.
     * @return Remote update command sequence.
     */
    static jam::Strings getRemoteLines (const jam::Properties& git, std::string_view remoteLine, std::string_view url);

    /**
     * @brief Builds the command sequence to initialize a repository on @p branch and optionally add @p remoteUrl.
     * @param branch     Initial branch name.
     * @param remoteUrl  Optional remote URL; omitted when empty.
     * @return Repository initialization command sequence.
     */
    static jam::Strings getInitLines (std::string_view branch, std::string_view remoteUrl = {});

    /**
     * @brief Builds the command sequence to clone @p url into the current directory.
     * @param url  Remote repository URL.
     * @return Repository clone command sequence.
     */
    static jam::Strings getCloneLines (std::string_view url);

    /**
     * @brief Builds a reset command sequence starting with @p resetLine.
     * @param git        The `Id::git` state subtree.
     * @param resetLine  Primary reset command line.
     * @return Reset command sequence.
     */
    static jam::Strings getResetLines (const jam::Properties& git, std::string_view resetLine);

    /**
     * @brief Builds commands to abort an in-progress merge.
     * @param git  The `Id::git` state subtree.
     * @return Merge abort command sequence.
     */
    static jam::Strings getMergeAbortLines (const jam::Properties& git);

    /**
     * @brief Extracts the repository folder name from remote @p url.
     * @param url  SSH or HTTPS git repository URL.
     * @return Repository name without `.git` suffix.
     */
    static jam::String getRepositoryName (std::string_view url);

    /**
     * @brief Checks whether @p url is a valid remote or local git repository address.
     *
     * Accepts scheme URLs (`https://`, `http://`, `ssh://`, `git://`, `file:///`),
     * SCP-style SSH (`user@host:path`), and local paths (`/`, `~/`, `./`, `../`),
     * rejecting empty strings, bare prefixes, and whitespace.
     *
     * @param url  Candidate remote or repository URL.
     * @return True when @p url matches a valid git address pattern.
     */
    static bool isValidUrl (std::string_view url);

    /**
     * @brief Checks whether @p name is a valid git branch name via `git check-ref-format --branch`.
     * @param name  Candidate branch name.
     * @return True when @p name is non-empty and accepted by git.
     */
    static bool isValidBranchName (std::string_view name);

    /**
     * @brief Returns the active user SSH private key file under `~/.ssh/`.
     * @return Existing SSH private key file, or default `id_ed25519` path.
     */
    static jam::File getSshKey();

    /**
     * @brief Reads the public key text corresponding to `getSshKey()`.
     * @return Public key contents, or empty string if absent.
     */
    static jam::String getPublicKey();

    /**
     * @brief Ensures `~/.ssh/config` contains a `github.com` host block for `getSshKey()`.
     * @return True on success.
     */
    static bool addSshConfig();

    /**
     * @brief Truncates @p hash to the 7-character short SHA display length.
     * @param hash  Full commit SHA.
     * @return 7-character prefix of @p hash.
     */
    static jam::String getShortHash (std::string_view hash);

    /**
     * @brief Replaces each `%s` placeholder in @p pattern with the corresponding entry in @p args.
     * @param pattern  Template text containing `%s` placeholders.
     * @param args     Ordered replacement strings.
     * @return Formatted string.
     */
    static jam::String formatText (std::string_view pattern, std::initializer_list<std::string_view> args);

    jam::RunProcessor console;                           ///< Foreground git command PTY chain.
    jam::RunProcessor patch;                             ///< History file diff/content PTY chain.
    std::array<jam::RunProcessor, numVersions> versions; ///< Two-way conflict preview PTY chains.
private:
    /** @brief Drains queued worker records onto `TITModel` on the message thread and fires matching `feedCompletion` handlers. */
    void handleAsyncUpdate() override;
    /** @brief Schedules a background repository-status refresh job on `pool` for the current `Id::directory`. */
    void addJob();
    /** @brief Launches the next command in `pendingCommandLines`, or closes the sequence when none remain. */
    void runNextCommandLine();
    /** @brief Switches the active working directory to `folder`, bumps `directoryGeneration`, and triggers a state refresh. @param folder Target directory. */
    void setDirectory (const jam::File& folder);
    /** @brief Populates `feedCompletion` callbacks invoked when streamed commit, branch, conflict, or preview feeds finish draining. */
    void registerFeedCompletion();
    /** @brief Queries whether `directory` lies inside a Git worktree and populates `Id::git` state accordingly. @param directory Candidate folder. */
    void setGit (const jam::File& directory) const;
    /** @brief Reads branch, HEAD, upstream, LFS, conflict, and TIT protocol markers for a verified Git `directory`. @param directory Repository root. */
    void setRepositoryGit (const jam::File& directory) const;
    /** @brief Publishes current branch, remote, and upstream tracking properties into `records`. @param directory Repo root. @param branch Active branch name if on a branch. @param hasRemote `true` if a remote exists. @param hasUpstreamBranch `true` if upstream tracking is configured. @param remoteUrl Origin URL. @param remoteHead Remote default branch ref. */
    void setBranchRows (const jam::File& directory, const std::optional<jam::String>& branch, bool hasRemote, bool hasUpstreamBranch, std::string_view remoteUrl, std::string_view remoteHead) const;
    /** @brief Publishes `HEAD` hash, detached-HEAD flag, and working-tree cleanliness properties. @param directory Repo root. @param head Resolved HEAD SHA if any. @param isDetached `true` when HEAD is detached. */
    void setCommitRows (const jam::File& directory, const std::optional<jam::String>& head, bool isDetached) const;
    /** @brief Detects Git LFS configuration and tracked pointer state under `directory`. @param directory Repository root. */
    void setLfsRows (const jam::File& directory) const;
    /** @brief Resolves active TIT time-travel, dirty-operation stash, merge, or rebase state rows. @param directory Repo root. @param titStash Matching TIT snapshot stash ref if present. */
    void setProtocolRows (const jam::File& directory, std::string_view titStash) const;
    /** @brief Publishes ahead/behind commit counts and timeline availability to model parameters. @param commitsAhead Unpushed commit count. @param commitsBehind Incoming commit count. @param hasTimeline `true` when upstream comparison succeeded. */
    void setTimeline (int commitsAhead, int commitsBehind, bool hasTimeline) const;
    /** @brief Stores an integer parameter `value` under `id` on `model`. @param id Parameter identifier. @param value Integer value. */
    void storeValue (const jam::Identifier& id, int value) const;
    /** @brief Stores a text parameter `text` under `id` on `model`. @param id Parameter identifier. @param text UTF-8 string value. */
    void storeValue (const jam::Identifier& id, std::string_view text) const;
    /** @brief Serializes one structured property record at nesting `level` and `type` into `records`. @param level Tree depth level. @param type Row type identifier. @param rows Key-value property pairs. */
    void addRecord (int level, const jam::Identifier& type, std::initializer_list<std::pair<jam::Identifier, jam::PropertyValue>> rows);
    /** @brief Commits pending bytes in `records` and triggers `AsyncUpdater` draining on the message thread. */
    void flushRecords();
    /** @brief Parses delimited `git log` `output` and streams commit rows into `records`. @param output Raw git log output. @param attributePrefix Prefix tag (`incoming`/`outgoing`). @param patchLine Diff command template. @param path Optional file filter path. */
    void addCommits (std::string_view output, std::string_view attributePrefix, std::string_view patchLine, std::string_view path);
    /** @brief Parses numstat/status `counts` output and emits changed-file rows. @param counts Raw diff stat output. @param patchLine Diff command template. */
    void addFiles (std::string_view counts, std::string_view patchLine);
    /** @brief Parses one unmerged index `record` and emits a conflict file row with `labels`. @param record Unmerged status record. @param labels Side display labels. */
    void addConflictFile (std::string_view record, const jam::Strings& labels);
    /** @brief Parses one `for-each-ref` `record` relative to `base` and emits a branch row. @param directory Repo root. @param record Formatted branch ref line. @param base Current branch/HEAD ref for ahead-behind counts. */
    void addBranch (const jam::File& directory, std::string_view record, std::string_view base);
    /** @brief Runs the commit-log query capped at `count` entries inside `directory`. @param directory Repo root. @param count Maximum commit count string. @return Raw formatted log output. */
    jam::String getHistoryText (const jam::File& directory, std::string_view count);

    /** @brief Installs process-wide non-interactive Git environment variables (`GIT_TERMINAL_PROMPT=0`, UTF-8 quoting) once. @return Dummy static-init token. */
    static int getGitEnvironment();
    /** @brief Classifies the active Git/TIT operation state (normal, merging, rebasing, time-travel, dirty-op). @param gitDirectory `.git` folder. @param records Status lines. @param isOnBranch `true` if HEAD is symbolic. @param hasTitStash `true` if a TIT snapshot stash exists. @return `map::GitOperation` value. */
    static int getOperation (const jam::File& gitDirectory, const jam::Strings& records, bool isOnBranch, bool hasTitStash);
    /** @brief Resolves the display/logical branch name across normal, rebase, bisect, and time-travel states. @param gitDirectory `.git` folder. @param branch Symbolic branch if attached. @return Resolved branch name. */
    static jam::String getCurrentBranch (const jam::File& gitDirectory, const std::optional<jam::String>& branch);
    /** @brief Cleans up leftover `.git/TIT_*` marker files whose associated operation is no longer active. @param gitDirectory `.git` folder. @param branch Symbolic branch if attached. @param head Current HEAD SHA. @param hasTitStash `true` if TIT stash exists. */
    static void removeStaleMarkers (const jam::File& gitDirectory, const std::optional<jam::String>& branch, const std::optional<jam::String>& head, bool hasTitStash);
    /** @brief Computes `(ahead, behind)` commit counts for `branch` against its upstream. @param directory Repo root. @param branch Local branch name. @return Pair of `(ahead, behind)` counts. */
    static std::pair<int, int> getCommitCounts (const jam::File& directory, std::string_view branch);
    /** @brief Runs `git rev-list --left-right --count` on `range`. @param directory Repo root. @param range Symmetric revision range (`A...B`). @return Pair of `(leftCount, rightCount)`. */
    static std::pair<int, int> getLeftRightCounts (const jam::File& directory, std::string_view range);
    /** @brief Checks whether a usable SSH private key exists under `~/.ssh/`. @return `true` if found. */
    static bool hasSshKey();
    /** @brief Spawns `git` with `arguments` in `directory`, optionally streaming stdout chunks to `onChunk`. @param directory Working directory. @param arguments Git CLI vector. @param onChunk Optional streaming chunk visitor. @return `(exitCode, fullOutput)` pair. */
    static std::pair<int, jam::String> getResult (const jam::File& directory, const jam::Strings& arguments, const jam::FixedSizeFunction<4 * jam::Function::pointerCapacity, void (std::string_view)>& onChunk = {});
    /** @brief Runs `git` with `arguments` and returns trimmed stdout only when exit code is `0`. @param directory Working directory. @param arguments Git CLI vector. @return Trimmed stdout on success, or `std::nullopt` on non-zero exit. */
    static std::optional<jam::String> getOutput (const jam::File& directory, const jam::Strings& arguments);
    /** @brief Runs `git` with `arguments` and returns raw stdout on exit `0` or empty string on failure. @param directory Working directory. @param arguments Git CLI vector. @return Raw stdout text. */
    static jam::String getOutputText (const jam::File& directory, const jam::Strings& arguments);
    /** @brief Tokenizes `commandLine` and appends `argument` when non-empty into a `ChildProcess` argv list. @param commandLine Base git command string. @param argument Optional trailing argument. @return Argument vector. */
    static jam::Strings getArguments (std::string_view commandLine, std::string_view argument);
    /** @brief Decodes a two-digit hex escape (`"1f"`, `"1e"`) into its ASCII delimiter byte. @param hexadecimal Two-character hex string. @return Decoded delimiter byte. */
    static char getSeparator (std::string_view hexadecimal);
    /** @brief Splits `output` on the ASCII record separator (`0x1e`). @param output Delimited git output. @return Non-empty record views. */
    static jam::Array<std::string_view> getRecords (std::string_view output);
    /** @brief Splits one `record` header on the ASCII unit separator (`0x1f`). @param record Single git record view. @return Field strings. */
    static jam::Strings getFields (std::string_view record);
    /** @brief Extracts the trailing body section of `record` after its newline-terminated header fields. @param record Single git record view. @return Body slice. */
    static std::string_view getBody (std::string_view record);
    /** @brief Deserializes one flat `names` token tuple from `records` back into a `jam::Properties` row. @param names Serialized record tokens. @return Reconstructed `Properties` node. */
    static jam::Properties getRecord (const jam::Strings& names);
    /** @brief Replaces all children of `target` with the children of `source`. @param target Destination tree. @param source Staged tree whose children move into `target`. */
    static void setChildren (jam::Properties target, jam::Properties source);
    /** @brief Formats human-readable tracking/ahead-behind summary text for a branch row. @param fields Parsed `for-each-ref` fields. @param isCurrent `true` when this row is the checked-out branch. @return Formatted detail label. */
    static jam::String getBranchDetails (const jam::Strings& fields, bool isCurrent);

    /**
     * @brief Evaluates ordered `(condition, value)` pairs and returns the value of the first matching condition.
     * @tparam numEntries Number of candidate rules in `entries`.
     * @param entries      Ordered `(isMatch, value)` table.
     * @param defaultValue Fallback value returned when every condition is `false`.
     * @return Matched integer value or `defaultValue`.
     */
    template <size_t numEntries>
    static int getFirstMatch (const std::array<std::pair<bool, int>, numEntries>& entries, int defaultValue)
    {
        for (const auto& [isMatch, value] : entries)
            if (isMatch) return value;

        return defaultValue;
    }

    /** @brief Parsed file-change status and line-count delta for one modified, renamed, or untracked path. */
    struct FileEntry
    {
        /** @brief Single-letter or porcelain status code (`M`, `A`, `D`, `R`, `?`). */
        jam::String status;
        /** @brief Current repository-relative file path. */
        jam::String path;
        /** @brief Previous repository-relative path for renames/copies, or empty otherwise. */
        jam::String oldPath;
        /** @brief Added line count text (`"-"` for binary files). */
        jam::String added;
        /** @brief Deleted line count text (`"-"` for binary files). */
        jam::String deleted;
        /** @brief `true` when Git numstat reported binary diff markers (`-	-`). */
        bool isBinary { false };
    };

    /** @brief Collects staged, unstaged, and untracked working-tree changes in `directory` and emits synthetic unsaved commit rows. @param directory Repository root. */
    void addUnsavedChanges (const jam::File& directory);
    /** @brief Emits serialized file rows into `records` for each item in `entries`. @param entries Parsed file deltas. @param patchLine Diff command template. */
    void addFileEntries (const jam::Array<FileEntry>& entries, std::string_view patchLine);
    /** @brief Sums integer added and deleted line counts across `entries`. @param entries Parsed file deltas. @return `(totalAdded, totalDeleted)` pair. */
    static std::pair<int, int> getDiffTotals (const jam::Array<FileEntry>& entries);
    /** @brief Parses combined `git diff --numstat` and `--raw`/`--name-status` `body` text into `FileEntry` records. @param body Raw git diff metadata block. @return Array of parsed `FileEntry` structs. */
    static jam::Array<FileEntry> getFileEntries (std::string_view body);
    /** @brief Builds the shell/git command line that renders the diff or full-file preview for `path`. @param directory Repo root. @param hash Commit SHA. @param path Repo-relative path. @param isUnsaved Working-tree entry flag. @param isUntracked Untracked file flag. @param isCompare Compare-mode flag. @param isDirty Compare-against-worktree flag. @param isFullFile Full-file view flag. @param isIgnoreWhitespace `-w` flag. @return Preview shell command string. */
    static jam::String getPreviewLine (const jam::File& directory, std::string_view hash, std::string_view path,
                                       bool isUnsaved, bool isUntracked, bool isCompare, bool isDirty,
                                       bool isFullFile, bool isIgnoreWhitespace);
    /** @brief Formats a byte count into human-readable units (`B`, `KB`, `MB`). @param bytes File size in bytes. @return Formatted size label. */
    static jam::String getSizeText (int64_t bytes);
    /** @brief Caches newly drained commit file rows onto the matching commit node in `TITModel` and refreshes the file preview. */
    void setLoadedCommitFiles();
    /** @brief Worker count (`1`) for serialized state-refresh (`pool`) and remote-fetch (`fetchPool`) pools. */
    static constexpr int threadCount { 1 };
    /** @brief Worker count (`3`) for concurrent read-only commit, branch, and preview queries (`queryPool`). */
    static constexpr int queryThreadCount { 3 };
    /** @brief Cached `Id::tit` model subtree type identifier. */
    const jam::Identifier titTag { jam::Identifier::toType (Id::tit) };
    /** @brief Cached `Id::git` model subtree type identifier. */
    const jam::Identifier gitTag { jam::Identifier::toType (Id::git) };
    /** @brief Singleton `TITModel` receiving status parameters and drained property trees. */
    TITModel& model;
    /** @brief Monotonic counter incremented on directory switches to discard stale worker results. */
    std::atomic<uint64_t> directoryGeneration { 0 };
    /** @brief Concurrent worker pool executing on-demand history, file-list, and diff queries. */
    mutable jam::ThreadPool queryPool { queryThreadCount };
    /** @brief Single-worker pool serializing working-tree status refreshes. */
    jam::ThreadPool pool { threadCount };
    /** @brief Single-worker pool running `git fetch` without blocking local status refreshes. */
    jam::ThreadPool fetchPool { threadCount };
    /** @brief Parameter attachment invoking `setDirectory()` whenever `Id::directory` changes. */
    std::optional<jam::Parameters::Attachment> directoryAttachment;
    /** @brief Remaining primary shell commands queued for sequential execution in `console`. */
    jam::Strings pendingCommandLines;
    /** @brief Fallback shell commands executed when a primary command in `console` exits non-zero. */
    jam::Strings pendingFallbackCommandLines;
    /** @brief Console line index marked as currently running in `ConsoleView`. */
    int activeCommandLine { jam::ConsoleView::noCommandLine };
    /** @brief Lock-free byte ring carrying serialized `Properties` records from background workers to `setRecords()`. */
    jam::ByteFIFO records;
    /** @brief Staging tree accumulating deserialized rows on the message thread until an end-of-feed marker arrives. */
    jam::Properties pendingRecords { jam::Identifier::toType (Id::reading) };
    /** @brief Completion handlers keyed by feed target identifier (`Id::reading`, `Id::branches`, `Id::conflict`, `Id::commitFiles`). */
    jam::Function::Map<jam::Identifier, jam::Function::pointerCapacity, void ()> feedCompletion;
    /** @brief Monotonic ticket suppressing out-of-order `readFilePreview()` completions. */
    std::atomic<uint64_t> previewRequestId { 0 };

    JAM_DECLARE_NON_COPYABLE (TITGitProcessor)
};