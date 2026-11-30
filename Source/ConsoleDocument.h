/**
 * @file ConsoleDocument.h
 * @brief Git console output tokenizer subclassing `jam::CodeDocument`.
 */

#pragma once
#include <JuceHeader.h>
#include "generated/Generated.h"

/**
 * @struct ConsoleDocument
 * @brief Classifies one plain git console line into syntax and git-status tokens for LAF materialisation.
 */
struct ConsoleDocument : jam::CodeDocument
{
    /** @brief Git console token types extending `map::SyntaxTokenType`. */
    enum TokenType
    {
        command = map::SyntaxTokenType::base + 1, ///< Echoed command header line starting with `$ `.
        finishSuccess,                             ///< Chain completion line starting with `✓`.
        finishFailure,                             ///< Chain failure or abort line starting with `✗`.
        diffAdded,                                 ///< Diff addition line starting with `+`.
        diffRemoved,                               ///< Diff removal line starting with `-`.
        diffHunk,                                  ///< Diff hunk header line starting with `@@`.
        hash                                       ///< Lowercase 7-to-40 character hexadecimal commit SHA.
    };

    /**
     * @brief Tokenizes one plain console line into a `ConsoleDocument`.
     * @param lineText  Plain UTF-8 line text extracted from `jam::AnsiDocument::getText()`.
     * @return Parsed document whose root holds `Id::tokens`.
     */
    static std::unique_ptr<ConsoleDocument> parse (std::string_view lineText);

    /**
     * @brief Returns the byte-classification vocabulary shared by console lines.
     * @return Reference to the static console `Vocabulary`.
     */
    const Vocabulary& getVocabulary() const override;

    /**
     * @brief Returns the `map::ConsoleKeyword` bimap for git status and command keywords.
     * @return Reference to the static console keyword bimap.
     */
    const jam::Bimap<int>& getKeywords() const override;

    /**
     * @brief Lexes line-level git prefixes and commit SHAs before delegating to `jam::CodeDocument::getToken()`.
     * @param cursor       Cursor at the current byte offset.
     * @param segmentType  Segment classification from `getVocabulary()`.
     * @return Consumed token length in bytes.
     */
    size_t getToken (Cursor& cursor, int segmentType) override;

private:
    /**
     * @brief Matches a full-line console prefix (`$ `, `✓`, `✗`, `@@`, `+`, `-`).
     * @param source  Full line text.
     * @return Matching `TokenType`, or empty when no line prefix matches.
     */
    static std::optional<int> getLineTokenType (std::string_view source);

    /**
     * @brief Measures a word-bounded lowercase hexadecimal SHA at @p offset.
     * @param source  Full line text.
     * @param offset  Starting byte offset.
     * @return Byte length in `[7, 40]` when a valid SHA starts at @p offset, otherwise `0`.
     */
    static size_t getHashLength (std::string_view source, size_t offset);
};
