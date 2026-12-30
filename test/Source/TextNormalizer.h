/**
 * @file TextNormalizer.h
 * @brief Scrubbers turning host- and run-dependent paths, commit SHAs, timestamps, and line endings into canonical golden text.
 */
#pragma once
#include <jam.h>

/**
 * @struct TextNormalizer
 * @brief Stateless text-canonicalization helpers for deterministic cross-platform golden-baseline comparisons.
 *
 * Raw TUI screens and Git outputs embed ephemeral temp directories, Windows backslashes or 8.3 short paths, freshly
 * generated commit hashes, wall-clock timestamps, and build commit stamps. `TextNormalizer` replaces those volatile
 * tokens with stable placeholders (`<HOME>`, `<CASE>`, `<HASH_N>`, `<TIMESTAMP>`, `<commit>`) and normalizes line
 * endings and trailing whitespace so macOS and Windows runs compare byte-for-byte against one committed `baseline/`.
 *
 * @code{.cpp}
 * const jam::String clean { TextNormalizer::getNormalized (rawScreen, homeDir, caseDir, longShas, shortShas) };
 * const int diffLine { TextNormalizer::findFirstDifferingLine (expected, clean) };
 * @endcode
 *
 * @see BaselineStore, FixtureStage, Harness
 */
struct TextNormalizer
{
    /**
     * @brief Removes block-glyph debug banner lines and trims leading blank lines left behind.
     * @param text Captured screen or stdout text.
     * @return Text with debug banner lines stripped.
     */
    static jam::String getWithoutBanners (std::string_view text);

    /**
     * @brief Replaces temporary `HOME`/case paths, full and short commit SHAs, timestamps, and version build hashes with canonical tokens.
     * @param text              Raw captured stdout, stderr, screen, or git output.
     * @param caseHomeDirectory Isolated per-case `HOME` path replaced with `<HOME>`.
     * @param caseDirectory     Per-case scratch root path replaced with `<CASE>`.
     * @param longHashes        Ordered 40-character commit SHAs replaced with positional hash placeholders.
     * @param shortHashes       Ordered 7-character short commit SHAs replaced with positional short-hash placeholders.
     * @return Normalized UTF-8 text suitable for golden persistence.
     */
    static jam::String getNormalized (std::string_view text,
                                      const jam::File& caseHomeDirectory,
                                      const jam::File& caseDirectory,
                                      const jam::Strings& longHashes,
                                      const jam::Strings& shortHashes);

    /**
     * @brief Canonicalizes CRLF/LF line endings and per-line trailing whitespace before comparing two normalized artifacts.
     * @param text Golden or observed artifact text.
     * @return Comparison-ready canonical UTF-8 text.
     */
    static jam::String getNormalizedForComparison (std::string_view text);

    /**
     * @brief Finds the 1-based line number of the first line where `left` and `right` diverge.
     * @param left  Expected canonical text.
     * @param right Observed canonical text.
     * @return 1-based line index of the first difference (or `0` when both views are identical).
     */
    static int findFirstDifferingLine (std::string_view left, std::string_view right) noexcept;

    /**
     * @brief Returns a view of the 1-based `targetLine` inside `text` without its trailing newline.
     * @param text       Multi-line UTF-8 text.
     * @param targetLine 1-based line number to extract.
     * @return Substring view of `targetLine`, or an empty view when `targetLine` exceeds the line count.
     */
    static std::string_view getLineAt (std::string_view text, int targetLine) noexcept;
};
