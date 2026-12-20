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
 * @brief Executes git queries on a single-thread pool and streams foreground PTY commands into `TITModel`.
 *
 * Background jobs serialize commit, file, branch, conflict, rebase, and preview records
 * through a lock-free `jam::ByteFIFO` (`records`) drained onto `TITModel::getProperties()` by `setRecords()`.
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
     * @brief Writes a TIT state marker file inside `.git/` (or deletes it when @p text is empty).
     * @param fileName  Marker filename inside `.git/`.
     * @param text      Marker payload text.
     */
    void setMarker (std::string_view fileName, std::string_view text);

    /**
     * @brief Sets the rebase action (`pick`, `squash`, `fixup`, `reword`) for the selected rebase commit.
     * @param action  Action keyword string.
     */
    void setRebaseAction (const char* action);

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
    void handleAsyncUpdate() override;
    void addJob();
    void runNextCommandLine();
    void setDirectory (const jam::File& folder);
    void registerFeedCompletion();
    void setGit (const jam::File& directory) const;
    void setRepositoryGit (const jam::File& directory) const;
    void setBranchRows (const jam::File& directory, const std::optional<jam::String>& branch, bool hasRemote, bool hasUpstreamBranch, std::string_view remoteUrl, std::string_view remoteHead) const;
    void setCommitRows (const jam::File& directory, const std::optional<jam::String>& head, bool isDetached) const;
    void setLfsRows (const jam::File& directory) const;
    void setProtocolRows (const jam::File& directory, std::string_view titStash) const;
    void setTimeline (int commitsAhead, int commitsBehind, bool hasTimeline) const;
    void storeValue (const jam::Identifier& id, int value) const;
    void storeValue (const jam::Identifier& id, std::string_view text) const;
    void addRecord (int level, const jam::Identifier& type, std::initializer_list<std::pair<jam::Identifier, jam::PropertyValue>> rows);
    void flushRecords();
    void addCommits (std::string_view output, std::string_view attributePrefix, std::string_view patchLine, std::string_view path);
    void addFiles (std::string_view counts, std::string_view patchLine);
    void addConflictFile (std::string_view record, const jam::Strings& labels);
    void addBranch (const jam::File& directory, std::string_view record, std::string_view base);
    jam::String getHistoryText (const jam::File& directory, std::string_view count);

    static int getGitEnvironment();
    static int getOperation (const jam::File& gitDirectory, const jam::Strings& records, bool isOnBranch, bool hasTitStash);
    static jam::String getCurrentBranch (const jam::File& gitDirectory, const std::optional<jam::String>& branch);
    static void removeStaleMarkers (const jam::File& gitDirectory, const std::optional<jam::String>& branch, const std::optional<jam::String>& head, bool hasTitStash);
    static std::pair<int, int> getCommitCounts (const jam::File& directory, std::string_view branch);
    static std::pair<int, int> getLeftRightCounts (const jam::File& directory, std::string_view range);
    static bool hasSshKey();
    static std::pair<int, jam::String> getResult (const jam::File& directory, const jam::Strings& arguments, const jam::FixedSizeFunction<4 * jam::Function::pointerCapacity, void (std::string_view)>& onChunk = {});
    static std::optional<jam::String> getOutput (const jam::File& directory, const jam::Strings& arguments);
    static jam::String getOutputText (const jam::File& directory, const jam::Strings& arguments);
    static jam::Strings getArguments (std::string_view commandLine, std::string_view argument);
    static char getSeparator (const char* hexadecimal);
    static jam::Array<std::string_view> getRecords (std::string_view output);
    static jam::Strings getFields (std::string_view record);
    static std::string_view getBody (std::string_view record);
    static jam::Properties getRecord (const jam::Strings& names);
    static void setChildren (jam::Properties target, jam::Properties source);
    static jam::String getBranchDetails (const jam::Strings& fields, bool isCurrent);

    template <size_t numEntries>
    static int getFirstMatch (const std::array<std::pair<bool, int>, numEntries>& entries, int defaultValue)
    {
        for (const auto& [isMatch, value] : entries)
            if (isMatch) return value;

        return defaultValue;
    }

    struct FileEntry
    {
        jam::String status;
        jam::String path;
        jam::String oldPath;
        jam::String added;
        jam::String deleted;
        bool isBinary { false };
    };

    void addUnsavedChanges (const jam::File& directory);
    void addFileEntries (const jam::Array<FileEntry>& entries, std::string_view patchLine);
    static std::pair<int, int> getDiffTotals (const jam::Array<FileEntry>& entries);
    static jam::Array<FileEntry> getFileEntries (std::string_view body);
    static jam::String getPreviewLine (const jam::File& directory, std::string_view hash, std::string_view path,
                                       bool isUnsaved, bool isUntracked, bool isCompare, bool isDirty,
                                       bool isFullFile, bool isIgnoreWhitespace);
    static jam::String getSizeText (int64_t bytes);
    static constexpr int threadCount { 1 };
    static constexpr int queryThreadCount { 3 };
    static constexpr int branchLine { 0 };
    static constexpr int originalHeadLine { 1 };
    static constexpr int stashLine { 1 };
    static constexpr int pinnedHashLine { 2 };
    static constexpr int recordsCapacity { 4 * 1024 * 1024 };
    static constexpr int64_t maxPreviewBytes { 1024 * 1024 };
    static constexpr int maxPreviewLines { 20000 };
    static constexpr int recordLevel { 0 };
    static constexpr int childLevel { 1 };
    static constexpr int levelName { 0 };
    static constexpr int typeName { 1 };
    static constexpr int firstRowName { 2 };
    static constexpr int namesPerRow { 2 };
    static constexpr int hashField { 0 };
    static constexpr int shortHashLogField { 1 };
    static constexpr int parentsField { 2 };
    static constexpr int authorLogField { 3 };
    static constexpr int emailField { 4 };
    static constexpr int dateField { 5 };
    static constexpr int relativeDateField { 6 };
    static constexpr int refsField { 7 };
    static constexpr int subjectLogField { 8 };
    static constexpr int bodyField { 9 };
    static constexpr int numCommitFields { 10 };
    static constexpr int valueField { 2 };
    static constexpr int addedField { 0 };
    static constexpr int deletedField { 1 };
    static constexpr int pathField { 2 };
    static constexpr int numCountFields { 3 };
    static constexpr int firstStage { 2 };
    static constexpr int firstStageHashField { 8 };
    static constexpr int unmergedPathField { 10 };
    static constexpr int messageField { 3 };
    static constexpr int nameField { 0 };
    static constexpr int currentField { 1 };
    static constexpr int shortHashField { 2 };
    static constexpr int subjectField { 3 };
    static constexpr int authorField { 4 };
    static constexpr int commitDateField { 5 };
    static constexpr int upstreamField { 6 };
    static constexpr int trackField { 7 };
    static constexpr const char* lineEnding { "\n" };
    const jam::Identifier titTag { jam::Identifier::toType (Id::tit) };
    const jam::Identifier gitTag { jam::Identifier::toType (Id::git) };
    TITModel& model;
    static constexpr int maxRecordsPerTick { 64 };
    static constexpr int shutdownTimeoutMs { 5000 };
    std::atomic<uint64_t> directoryGeneration { 0 };
    mutable jam::ThreadPool queryPool { queryThreadCount };
    jam::ThreadPool pool { threadCount };
    jam::ThreadPool fetchPool { threadCount };
    std::optional<jam::Parameters::Attachment> directoryAttachment;
    jam::Strings pendingCommandLines;
    jam::Strings pendingFallbackCommandLines;
    int activeCommandLine { jam::ConsoleView::noCommandLine };
    jam::ByteFIFO records;
    jam::Properties pendingRecords { jam::Identifier::toType (Id::reading) };
    jam::Function::Map<jam::Identifier, jam::Function::pointerCapacity, void ()> feedCompletion;
    std::atomic<uint64_t> previewRequestId { 0 };

    JAM_DECLARE_NON_COPYABLE (TITGitProcessor)
};