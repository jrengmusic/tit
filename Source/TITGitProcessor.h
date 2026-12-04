/**
 * @file TITGitProcessor.h
 * @brief Background git query, mutation, and lock-free record streaming processor.
 */

#pragma once
#include <JuceHeader.h>
#include "generated/Generated.h"
#include "TITModel.h"

/**
 * @class TITGitProcessor
 * @brief Executes git queries on a single-thread pool and streams foreground PTY commands into `TITModel`.
 *
 * Background jobs serialize commit, file, branch, conflict, rebase, and preview records
 * through a lock-free `jam::ByteFIFO` (`records`) drained onto `TITModel::state` by `setRecords()`.
 */
class TITGitProcessor : private juce::AsyncUpdater
{
public:
    static constexpr int numVersions { 3 }; ///< Number of merge conflict stages (base, ours, theirs).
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
    void run (const juce::StringArray& commandLines, const juce::StringArray& fallbackCommandLines);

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
    void setCommitMessage (const juce::String& message);

    /**
     * @brief Runs a custom git log @p commandLine with @p argument and streams commits into `Id::reading`.
     * @param commandLine  Git log command template from `text::Git`.
     * @param argument     Query argument appended to @p commandLine.
     * @param path         Optional file path when running function-history queries.
     */
    void read (const juce::String& commandLine, const juce::String& argument, const juce::String& path);

    /** @brief Loads uncommitted working-tree and untracked changes into `Id::reading`. */
    void readChanges();

    /**
     * @brief Loads incoming and outgoing commits relative to @p upstream into `Id::reading`.
     * @param upstream  Upstream ref name (for example `@{u}`).
     */
    void readIncomingOutgoing (const juce::String& upstream);

    /**
     * @brief Loads unmerged conflict files and their three stage commands into `Id::conflict`.
     * @param labels  Display labels for the base, ours, and theirs conflict stages.
     */
    void readConflicts (const juce::StringArray& labels);

    /** @brief Loads local branches and tracking metadata into `Id::branches`. */
    void readBranches();

    /**
     * @brief Loads interactive-rebase commits in @p range into `Id::rebase`.
     * @param range  Git revision range to rewrite.
     */
    void readRebase (const juce::String& range);

    /**
     * @brief Launches the three conflict-stage preview commands in `versions`.
     * @param patchLines  Three command lines corresponding to base, ours, and theirs.
     */
    void readVersions (const juce::StringArray& patchLines);

    /**
     * @brief Loads file statuses and diff stats for commit @p hash on demand and caches them in `TITModel::state`.
     * @param hash  Full commit SHA to inspect.
     */
    void readCommitFiles (const juce::String& hash);

    /**
     * @brief Loads all repository file paths at revision @p rev into `Id::allFiles`.
     * @param rev  Commit hash or ref (defaults to `HEAD` when empty).
     */
    void readAllFiles (const juce::String& rev);

    /**
     * @brief Loads `--follow` commit history for @p path into `Id::reading`.
     * @param path  Repository-relative file path.
     */
    void readFileHistory (const juce::String& path);

    /**
     * @brief Loads file diffs comparing commit @p hash against `HEAD` or the dirty working tree into `Id::reading`.
     * @param hash     Base commit SHA to compare from.
     * @param isDirty  True to compare against the working tree; false to compare against `HEAD`.
     */
    void readCompare (const juce::String& hash, bool isDirty);

    /**
     * @brief Loads the active file's diff, full content, or binary/large metadata stub from `TITModel::state`.
     * @param minSplitDiffWidth  Minimum viewer width in columns required for side-by-side split diff formatting.
     */
    void readFilePreview (int minSplitDiffWidth);

    /**
     * @brief Formats a unified diff string into a side-by-side ANSI split diff fitted to @p totalWidth columns.
     * @param unifiedDiff  Raw unified diff output.
     * @param totalWidth   Target viewer width in terminal columns.
     * @return ANSI-formatted side-by-side diff string.
     */
    static std::string getSplitDiff (std::string_view unifiedDiff, int totalWidth);

    /** @brief Drains pending records from the lock-free `records` FIFO onto `TITModel::state` on the message thread. */
    void setRecords();

    /**
     * @brief Writes a TIT state marker file inside `.git/` (or deletes it when @p text is empty).
     * @param fileName  Marker filename inside `.git/`.
     * @param text      Marker payload text.
     */
    void setMarker (const juce::String& fileName, const juce::String& text);

    /**
     * @brief Sets the rebase action (`pick`, `squash`, `fixup`, `reword`) for the selected rebase commit.
     * @param action  Action keyword string.
     */
    void setRebaseAction (const char* action);

    /**
     * @brief Updates the commit message text for the selected rebase commit.
     * @param message  New commit message.
     */
    void setRebaseMessage (const juce::String& message);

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
    void setRepositoryDirectory (const juce::String& name);

    /** @brief Writes the default `.gitignore` into the active directory when absent. */
    void setGitIgnore() const;

    /**
     * @brief Creates or selects the clone target directory for @p url and updates `Id::directory`.
     * @param url  Remote repository URL used to derive the subdirectory name when `Id::clonePath` is empty.
     */
    void setCloneDirectory (const juce::String& url);

    /** @brief Registers global Git LFS filters (`git lfs install`). */
    void setLfsFilters();

    /**
     * @brief Checks whether the active directory has no visible files or subdirectories.
     * @return True when the active directory is empty.
     */
    bool isEmptyDirectory() const;

    /**
     * @brief Generates an ed25519 SSH key pair for @p email in `~/.ssh/`.
     * @param email  Comment email embedded in the generated SSH key.
     */
    void addSshKey (const juce::String& email);

    /**
     * @brief Walks upward from @p directory to locate the enclosing `.git` root.
     * @param directory  Starting working directory.
     * @return Repository root directory, or @p directory when not inside a git repository.
     */
    static juce::File getRepositoryDirectory (const juce::File& directory);

    /**
     * @brief Builds the `git push` command line for the current branch state in @p git.
     * @param git  The `Id::git` state subtree.
     * @return Full push command line.
     */
    static juce::String getPushLine (const juce::ValueTree& git);

    /**
     * @brief Builds the `git push --force` command line for @p git.
     * @param git  The `Id::git` state subtree.
     * @return Full force-push command line.
     */
    static juce::String getForcePushLine (const juce::ValueTree& git);

    /**
     * @brief Builds the reset-hard-to-origin command sequence for @p git.
     * @param git  The `Id::git` state subtree.
     * @return Command lines to replace local history with remote.
     */
    static juce::StringArray getReplaceLocalLines (const juce::ValueTree& git);

    /**
     * @brief Returns the upstream ref name (`@{u}` or `origin/<branch>`) for @p git.
     * @param git  The `Id::git` state subtree.
     * @return Upstream ref string.
     */
    static juce::String getUpstream (const juce::ValueTree& git);

    /**
     * @brief Builds the command lines to rewind HEAD to @p hash.
     * @param git   The `Id::git` state subtree.
     * @param hash  Target commit SHA.
     * @return Rewind command sequence.
     */
    static juce::StringArray getRewindLines (const juce::ValueTree& git, const juce::String& hash);

    /**
     * @brief Joins @p words with single spaces into one command line.
     * @param words  Command tokens.
     * @return Space-joined command line.
     */
    static juce::String getLine (const juce::StringArray& words);

    /**
     * @brief Builds the TIT dirty-operation snapshot stash command lines for @p git.
     * @param git  The `Id::git` state subtree.
     * @return Stash push command sequence.
     */
    static juce::StringArray getStashLines (const juce::ValueTree& git);

    /**
     * @brief Wraps @p changeSet with stash snapshot push and restore commands.
     * @param changeSet  Inner git commands to run cleanly.
     * @return Wrapped dirty-operation command sequence.
     */
    static juce::StringArray getDirtyLines (const juce::StringArray& changeSet);

    /**
     * @brief Builds commands to discard local changes and execute @p changeSet.
     * @param git        The `Id::git` state subtree.
     * @param changeSet  Follow-up commands after discard.
     * @return Discard-and-run command sequence.
     */
    static juce::StringArray getDiscardLines (const juce::ValueTree& git, const juce::StringArray& changeSet);

    /**
     * @brief Builds commands to return from time-travel to @p branch.
     * @param git     The `Id::git` state subtree.
     * @param branch  Original branch name to switch back to.
     * @return Return command sequence.
     */
    static juce::StringArray getReturnLines (const juce::ValueTree& git, const juce::String& branch);

    /**
     * @brief Builds commands to return from time-travel and merge into @p branch.
     * @param git     The `Id::git` state subtree.
     * @param branch  Original branch name.
     * @return Return-and-merge command sequence.
     */
    static juce::StringArray getReturnMergeLines (const juce::ValueTree& git, const juce::String& branch);

    /**
     * @brief Builds commands to abort a dirty operation and restore the TIT snapshot stash.
     * @param git  The `Id::git` state subtree.
     * @return Dirty-abort command sequence.
     */
    static juce::StringArray getDirtyAbortLines (const juce::ValueTree& git);

    /**
     * @brief Builds commands to enter time-travel at commit @p hash.
     * @param git   The `Id::git` state subtree.
     * @param hash  Commit SHA to check out detached.
     * @return Time-travel command sequence.
     */
    static juce::StringArray getTimeTravelLines (const juce::ValueTree& git, const juce::String& hash);

    /**
     * @brief Builds commands to stage every chosen conflict resolution in @p conflict.
     * @param git       The `Id::git` state subtree.
     * @param conflict  The `Id::conflict` subtree holding per-file version choices.
     * @return Conflict resolution command sequence.
     */
    static juce::StringArray getConflictLines (const juce::ValueTree& git, const juce::ValueTree& conflict);

    /**
     * @brief Builds commands to abort the active merge or rebase conflict state.
     * @param git  The `Id::git` state subtree.
     * @return Conflict abort command sequence.
     */
    static juce::StringArray getConflictAbortLines (const juce::ValueTree& git);

    /**
     * @brief Returns the revision range for interactive rebase of unpushed commits.
     * @param git  The `Id::git` state subtree.
     * @return Rebase range argument.
     */
    static juce::String getRebaseRange (const juce::ValueTree& git);

    /**
     * @brief Builds the `git rebase -i` command line using TIT's generated sequence todo file.
     * @param git  The `Id::git` state subtree.
     * @return Interactive rebase command line.
     */
    static juce::String getRebaseLine (const juce::ValueTree& git);

    /**
     * @brief Builds fallback commands to persist the dirty-operation marker on conflict.
     * @param git  The `Id::git` state subtree.
     * @return Dirty-marker fallback command sequence.
     */
    static juce::StringArray getDirtyMarkerLines (const juce::ValueTree& git);

    /**
     * @brief Builds commands to write the time-travel marker file.
     * @param git  The `Id::git` state subtree.
     * @return Time-travel marker command sequence.
     */
    static juce::StringArray getTimeTravelMarkerLines (const juce::ValueTree& git);

    /**
     * @brief Builds commands to pin the branch at @p hash and record the original HEAD.
     * @param git   The `Id::git` state subtree.
     * @param hash  Commit SHA to pin at.
     * @return Pin command sequence.
     */
    static juce::StringArray getPinMarkerLines (const juce::ValueTree& git, const juce::String& hash);

    /**
     * @brief Builds commands to add or switch the `origin` remote to @p url.
     * @param git         The `Id::git` state subtree.
     * @param remoteLine  Base git remote command (`remoteAdd` or `remoteSetUrl`).
     * @param url         New remote URL.
     * @return Remote update command sequence.
     */
    static juce::StringArray getRemoteLines (const juce::ValueTree& git, const juce::String& remoteLine, const juce::String& url);

    /**
     * @brief Builds the command sequence to initialize a repository on @p branch and optionally add @p remoteUrl.
     * @param branch     Initial branch name.
     * @param remoteUrl  Optional remote URL; omitted when empty.
     * @return Repository initialization command sequence.
     */
    static juce::StringArray getInitLines (const juce::String& branch, const juce::String& remoteUrl = {});

    /**
     * @brief Builds the command sequence to clone @p url into the current directory.
     * @param url  Remote repository URL.
     * @return Repository clone command sequence.
     */
    static juce::StringArray getCloneLines (const juce::String& url);

    /**
     * @brief Builds a reset command sequence starting with @p resetLine.
     * @param git        The `Id::git` state subtree.
     * @param resetLine  Primary reset command line.
     * @return Reset command sequence.
     */
    static juce::StringArray getResetLines (const juce::ValueTree& git, const juce::String& resetLine);

    /**
     * @brief Builds commands to abort an in-progress merge.
     * @param git  The `Id::git` state subtree.
     * @return Merge abort command sequence.
     */
    static juce::StringArray getMergeAbortLines (const juce::ValueTree& git);

    /**
     * @brief Extracts the repository folder name from remote @p url.
     * @param url  SSH or HTTPS git repository URL.
     * @return Repository name without `.git` suffix.
     */
    static juce::String getRepositoryName (const juce::String& url);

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
    static bool isValidUrl (const juce::String& url);

    /**
     * @brief Checks whether @p name is a valid git branch name via `git check-ref-format --branch`.
     * @param name  Candidate branch name.
     * @return True when @p name is non-empty and accepted by git.
     */
    static bool isValidBranchName (const juce::String& name);

    /**
     * @brief Returns the active user SSH private key file under `~/.ssh/`.
     * @return Existing SSH private key file, or default `id_ed25519` path.
     */
    static juce::File getSshKey();

    /**
     * @brief Reads the public key text corresponding to `getSshKey()`.
     * @return Public key contents, or empty string if absent.
     */
    static juce::String getPublicKey();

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
    static juce::String getShortHash (const juce::String& hash);

    jam::RunProcessor console;                           ///< Foreground git command PTY chain.
    jam::RunProcessor patch;                             ///< History file diff/content PTY chain.
    std::array<jam::RunProcessor, numVersions> versions; ///< Three-way conflict preview PTY chains.

private:
    void handleAsyncUpdate() override;
    void addJob();
    void runNextCommandLine();
    void setDirectory (const juce::File& folder);
    void registerFeedCompletion();
    void setGit (const juce::File& directory) const;
    void setRepositoryGit (const juce::File& directory) const;
    void setBranchRows (const juce::File& directory, const std::optional<juce::String>& branch, bool hasRemote, bool hasUpstreamBranch, const juce::String& remoteUrl, const juce::String& remoteHead) const;
    void setCommitRows (const juce::File& directory, const std::optional<juce::String>& head, bool isDetached) const;
    void setLfsRows (const juce::File& directory) const;
    void setProtocolRows (const juce::File& directory, const juce::String& titStash) const;
    void setTimeline (int commitsAhead, int commitsBehind, bool hasTimeline) const;
    void storeValue (const juce::Identifier& id, int value) const;
    void storeValue (const juce::Identifier& id, const juce::String& text) const;
    void addRecord (int level, const juce::Identifier& type, const juce::NamedValueSet& rows);
    void flushRecords();
    void addCommits (std::string_view output, const juce::String& attributePrefix, const juce::String& patchLine, const juce::String& path);
    void addFiles (std::string_view counts, const juce::String& patchLine);
    void addConflictFile (const juce::String& record, const juce::StringArray& labels);
    void addBranch (const juce::File& directory, const juce::String& record, const juce::String& base);
    std::string getHistoryText (const juce::File& directory, const juce::String& count);

    static int getGitEnvironment (const juce::File& directory);
    static int getOperation (const juce::File& gitDirectory, const juce::StringArray& records, bool isOnBranch, bool hasTitStash);
    static juce::String getCurrentBranch (const juce::File& gitDirectory, const std::optional<juce::String>& branch);
    static void removeStaleMarkers (const juce::File& gitDirectory, const std::optional<juce::String>& branch, const std::optional<juce::String>& head, bool hasTitStash);
    static std::pair<int, int> getCommitCounts (const juce::File& directory, const juce::String& branch);
    static std::pair<int, int> getLeftRightCounts (const juce::File& directory, const juce::String& range);
    static bool hasSshKey();
    static std::pair<int, std::string> getResult (const juce::File& directory, const jam::Strings& arguments, const std::function<void (std::string_view)>& onChunk = {});
    static std::optional<juce::String> getOutput (const juce::File& directory, const jam::Strings& arguments);
    static std::string getOutputText (const juce::File& directory, const jam::Strings& arguments);
    static jam::Strings getArguments (std::string_view commandLine, const juce::String& argument);
    static char getSeparator (const char* hexadecimal);
    static std::vector<std::string_view> getRecords (std::string_view output);
    static juce::StringArray getFields (std::string_view record);
    static std::string_view getBody (std::string_view record);
    static juce::ValueTree getRecord (const juce::StringArray& names);
    static void setChildren (juce::ValueTree target, juce::ValueTree source);
    static juce::String getBranchDetails (const juce::StringArray& fields, bool isCurrent);

    template <size_t numEntries>
    static int getFirstMatch (const std::array<std::pair<bool, int>, numEntries>& entries, int defaultValue)
    {
        for (const auto& [isMatch, value] : entries)
            if (isMatch) return value;

        return defaultValue;
    }

    struct FileEntry
    {
        juce::String status;
        juce::String path;
        juce::String oldPath;
        juce::String added;
        juce::String deleted;
        bool isBinary { false };
    };

    void addUnsavedChanges (const juce::File& directory);
    void addFileEntries (const std::vector<FileEntry>& entries, const juce::String& patchLine);
    static std::pair<int, int> getDiffTotals (const std::vector<FileEntry>& entries);
    static std::vector<FileEntry> getFileEntries (std::string_view body);
    static juce::String getPreviewLine (const juce::File& directory, const juce::String& hash, const juce::String& path,
                                        bool isUnsaved, bool isUntracked, bool isCompare, bool isDirty,
                                        bool isFullFile, bool isIgnoreWhitespace);
    static juce::String getSizeText (juce::int64 bytes);
    static constexpr int threadCount { 1 };
    static constexpr int branchLine { 0 };
    static constexpr int originalHeadLine { 1 };
    static constexpr int stashLine { 1 };
    static constexpr int pinnedHashLine { 2 };
    static constexpr int recordsCapacity { 4 * 1024 * 1024 };
    static constexpr juce::int64 maxPreviewBytes { 1024 * 1024 };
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
    static constexpr int firstStage { 1 };
    static constexpr int firstStageHashField { 7 };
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
    const juce::Identifier titTag { jam::Format::toType (Id::tit) };
    const juce::Identifier gitTag { jam::Format::toType (Id::git) };
    TITModel& model;
    static constexpr int maxRecordsPerTick { 64 };
    static constexpr int shutdownTimeoutMs { 5000 };
    std::atomic<uint64_t> directoryGeneration { 0 };
    juce::ThreadPool pool { juce::ThreadPool::Options{}.withNumberOfThreads (threadCount) };
    juce::ThreadPool fetchPool { juce::ThreadPool::Options{}.withNumberOfThreads (threadCount) };
    std::optional<jam::Model::ParameterAttachment> directoryAttachment;
    juce::StringArray pendingCommandLines;
    juce::StringArray pendingFallbackCommandLines;
    int activeCommandLine { jam::ConsoleView::noCommandLine };
    jam::ByteFIFO records;
    juce::ValueTree pendingRecords { jam::Format::toType (Id::reading) };
    jam::Function::Map<juce::Identifier, jam::Function::pointerCapacity, void ()> feedCompletion;
    std::atomic<uint64_t> previewRequestId { 0 };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (TITGitProcessor)
};