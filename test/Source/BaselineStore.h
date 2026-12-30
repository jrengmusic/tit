/**
 * @file BaselineStore.h
 * @brief Golden-file snapshot persistence and line-level mismatch diffing for TIT integration tests.
 */
#pragma once
#include <jam.h>

/**
 * @struct BaselineStore
 * @brief Reads, writes, and compares per-case golden artifact trees (`screen.txt`, `git-status.txt`, `exit.txt`).
 *
 * Stores each test case's expected files as relative-path keys inside an `Entries` map, writes updated golden trees
 * atomically in `--record` mode via `setBaseline()`, and produces first-differing-line diagnostics after applying
 * `TextNormalizer::getNormalizedForComparison()` in verification mode.
 *
 * @code{.cpp}
 * const auto baseline { BaselineStore::getBaseline (caseBaselineDir, {}) };
 * const auto mismatches { BaselineStore::getMismatches (observed, baseline, "smoke") };
 * @endcode
 *
 * @see TextNormalizer, Harness, FixtureStage
 */
struct BaselineStore
{
    /** @brief Map from slash-separated relative artifact filename to raw UTF-8 file bytes. */
    using Entries = jam::HashMap<jam::String, jam::MemoryBlock>;

    /**
     * @brief Copies a UTF-8 `text` view into an owning `jam::MemoryBlock` for insertion into `Entries`.
     * @param text Source UTF-8 artifact content.
     * @return `MemoryBlock` holding a copy of `text`.
     */
    static jam::MemoryBlock getBlock (std::string_view text);

    /**
     * @brief Replaces `caseBaseline` on disk with every `(relativePath, content)` artifact in `observed`.
     * @param caseBaseline Root golden directory for one test case (deleted recursively before writing).
     * @param observed     Recorded artifacts captured during the test run.
     */
    static void setBaseline (const jam::File& caseBaseline, const Entries& observed);

    /**
     * @brief Recursively loads all golden files under `directory` into an `Entries` map prefixed with `prefix`.
     * @param directory Directory tree to scan; returns an empty map when absent.
     * @param prefix    Relative key prefix prepended to child entries (`""` at the case root).
     * @return Loaded golden artifacts keyed by relative forward-slash path.
     */
    static Entries getBaseline (const jam::File& directory, std::string_view prefix);

    /**
     * @brief Compares `observed` artifacts against `baseline` and formats missing, extra, and first-differing-line diagnostics.
     * @param observed Artifacts captured by the active test case.
     * @param baseline Golden artifacts loaded from disk.
     * @param caseName Test case identifier prefixing each diagnostic line.
     * @return Human-readable mismatch lines; empty when `observed` matches `baseline`.
     */
    static jam::Strings getMismatches (const Entries& observed, const Entries& baseline, std::string_view caseName);
};
