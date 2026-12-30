/**
 * @file FixtureStage.h
 * @brief Hermetic per-case `HOME`, SSH key, and Git repository staging for TIT end-to-end tests.
 */
#pragma once
#include "BaselineStore.h"

/**
 * @class FixtureStage
 * @brief Provisions isolated temporary `HOME` and Git worktree fixtures and collects post-exit repository assertions.
 *
 * Integration tests that touch `~/.config/tit`, `~/.ssh`, or `.git` state must never read or mutate the developer's
 * host environment. `FixtureStage` creates a clean temp session root, seeds a synthetic `HOME` and SSH key per case,
 * runs `switch-state.sh` to materialize deterministic Git states, records generated commit hashes so `TextNormalizer`
 * can scrub non-deterministic SHAs, and captures `git status`, `git log`, and lock/config assertions after `tit` exits.
 *
 * @code{.cpp}
 * FixtureStage stage { testDirectory };
 * stage.prepareCase ("commit-amend");
 * stage.stageRepository ("dirty", {});
 * @endcode
 *
 * @see Harness, BaselineStore, TextNormalizer
 */
class FixtureStage
{
public:
    /**
     * @brief Creates a fresh temporary `tit-test` session directory and registers post-exit and invalid-config hooks.
     * @param testDirectoryFile `test/` directory whose sibling `tests/` folder contains `switch-state.sh`.
     */
    explicit FixtureStage (const jam::File& testDirectoryFile);

    /** @brief Recursively deletes the temporary `sessionDirectory` tree. */
    ~FixtureStage();

    /**
     * @brief Resets captured commit hashes and creates clean `<session>/<caseName>/home` and `.ssh/id_ed25519` fixtures.
     * @param caseName Unique case folder name from `cases.md`.
     */
    void prepareCase (std::string_view caseName);

    /**
     * @brief Executes `switch-state.sh` for `stateName`, applies optional malformed-config fixtures for `checkName`, and records commit SHAs.
     * @param stateName Repository fixture state argument passed to `switch-state.sh`.
     * @param checkName Optional check tag (`invalid-settings`, `invalid-theme`, etc.).
     */
    void stageRepository (std::string_view stateName, std::string_view checkName);

    /**
     * @brief Appends post-run `git-status.txt`, `git-log.txt`, and named `check.txt` presence entries into `entries`.
     * @param caseType  Case runner kind (`state`, `cli`, `pty-cli`, `fuzzy`).
     * @param checkName Optional post-exit check identifier (`no-index-lock`, `no-time-travel`, `config-created`).
     * @param entries   Artifact map receiving post-exit verification files.
     */
    void addPostExitEntries (std::string_view caseType, std::string_view checkName, BaselineStore::Entries& entries);

    /** @brief Deletes the current case's temporary directory after recording or verification finishes. */
    void cleanCase();
    /** @brief Deletes the entire temporary session directory tree at suite completion. */
    void cleanSession();

    /**
     * @brief Builds the isolated `(key, value)` environment pairs (`HOME`, `PATH`, Git author/committer overrides) for child runs.
     * @return Key-value environment pairs isolating `tit` from host user config.
     */
    jam::Array<std::pair<jam::String, jam::String>> getIsolatedEnvironment() const;
    /** @brief Returns the root scratch directory for the active test case. @return Case scratch folder. */
    const jam::File& getCaseDirectory() const noexcept;
    /** @brief Returns the isolated `HOME` directory for the active test case. @return Case `HOME` folder. */
    const jam::File& getCaseHomeDirectory() const noexcept;
    /** @brief Returns the staged Git repository working directory (`<case>/repo`). @return Case repo folder. */
    const jam::File& getCaseRepoDirectory() const noexcept;
    /** @brief Returns 40-character commit SHAs captured from the staged repository in chronological order. @return Full commit hashes. */
    const jam::Strings& getLongHashes() const noexcept;
    /** @brief Returns 7-character short commit SHAs paired with `getLongHashes()`. @return Short commit hashes. */
    const jam::Strings& getShortHashes() const noexcept;

    /**
     * @brief Formats the `env` command-line argument string binding `HOME` and isolated Git variables before `executable`.
     * @param homeDirectory  Isolated `HOME` directory for the child process.
     * @param executable     Path to the `tit` binary under test.
     * @param extraArguments Optional CLI arguments appended after `executable`.
     * @return Argument string passed to `getEnvExecutable()`.
     */
    static jam::String getEnvCommandArguments (const jam::File& homeDirectory, const jam::File& executable, std::string_view extraArguments);
    /** @brief Returns the platform `env` launcher name (`"/usr/bin/env"` on POSIX, `"env"` on Windows). @return Executable name. */
    static std::string_view getEnvExecutable() noexcept;

private:
    /** @brief Registers post-exit filesystem assertion callbacks (`no-index-lock`, `no-time-travel`, `config-created`). */
    void registerPostExitChecks();
    /** @brief Registers pre-run malformed `settings.md` and `theme.md` writers for config-resilience cases. */
    void registerInvalidConfigWriters();
    /** @brief Writes a deterministic dummy `~/.ssh/id_ed25519` file inside `caseHomeDirectory`. */
    void createSshKey() const;
    /** @brief Copies `switch-state.sh` into `caseDirectory` and executes it via `bash` to build `stateName`. @param stateName Target repo fixture name. */
    void stageSwitchScript (std::string_view stateName) const;
    /** @brief Populates `longHashes` and `shortHashes` from `git log --reverse` in `caseRepoDirectory` if a `.git` folder exists. */
    void loadRepoHashes();
    /** @brief Runs `git` with `arguments` inside `caseRepoDirectory` and stores normalized output under `entryName`. @param entryName Artifact key. @param arguments Git CLI args. @param entries Destination map. */
    void addGitCapture (std::string_view entryName, const jam::Strings& arguments, BaselineStore::Entries& entries) const;

    /** @brief Repository `tests/` directory holding `switch-state.sh`. */
    jam::File sourceTestsDirectory;
    /** @brief Per-run temporary root directory (`<temp>/tit-test`). */
    jam::File sessionDirectory;
    /** @brief Scratch root directory for the currently executing test case. */
    jam::File caseDirectory;
    /** @brief Synthetic `HOME` folder inside `caseDirectory`. */
    jam::File caseHomeDirectory;
    /** @brief Staged Git repository path (`<caseDirectory>/repo`). */
    jam::File caseRepoDirectory;
    /** @brief Full 40-hex-character commit hashes present in `caseRepoDirectory` prior to running `tit`. */
    jam::Strings longHashes;
    /** @brief Short 7-hex-character commit hashes paired with `longHashes`. */
    jam::Strings shortHashes;
    /** @brief Post-exit check handlers keyed by `check` column identifier. */
    jam::Function::Map<jam::Identifier, jam::Function::pointerCapacity, void (BaselineStore::Entries&)> postExitChecks;
    /** @brief Pre-run invalid-config fixture writers keyed by `check` column identifier. */
    jam::Function::Map<jam::Identifier, jam::Function::pointerCapacity, void()> invalidConfigWriters;

    JAM_DECLARE_NON_COPYABLE (FixtureStage)
};
