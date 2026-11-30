#include "ConsoleDocument.h"

std::unique_ptr<ConsoleDocument> ConsoleDocument::parse (std::string_view lineText)
{
    auto document { std::make_unique<ConsoleDocument>() };
    document->Document::parse (lineText.data(), static_cast<int> (lineText.size()));
    return document;
}

const jam::Document::Vocabulary& ConsoleDocument::getVocabulary() const
{
    static const Vocabulary vocabulary { map::code, {}, {}, {}, Chars::backslash };
    return vocabulary;
}

const jam::Bimap<int>& ConsoleDocument::getKeywords() const
{
    static const jam::SharedInstance<map::ConsoleKeyword> consoleKeywords { std::in_place };
    return *map::ConsoleKeyword::getInstance();
}

std::optional<int> ConsoleDocument::getLineTokenType (std::string_view source)
{
    static constexpr std::array<std::pair<std::string_view, int>, 6> linePrefixes { {
        { text::Footer::consolePromptPrefix, command },
        { text::Footer::consoleSuccessPrefix, finishSuccess },
        { text::Footer::consoleFailurePrefix, finishFailure },
        { text::Footer::consoleDiffHunkPrefix, diffHunk },
        { text::Footer::consoleDiffAddPrefix, diffAdded },
        { text::Footer::consoleDiffDelPrefix, diffRemoved },
    } };

    for (const auto& [prefix, tokenType] : linePrefixes)
        if (source.size() >= prefix.size() and source.substr (0, prefix.size()).compare (prefix) == 0)
            return tokenType;

    return {};
}

size_t ConsoleDocument::getHashLength (std::string_view source, size_t offset)
{
    static constexpr size_t minHashLength { 7 };
    static constexpr size_t maxHashLength { 40 };
    const auto isWordChar { [] (char ch) { return Document::isLetter (ch) or Document::isDigit (ch); } };
    const bool hasWordBoundaryBefore { offset == 0 or not isWordChar (source.at (offset - 1)) };

    if (hasWordBoundaryBefore)
    {
        size_t length { 0 };
        bool hasHexLetter { false };

        while (offset + length < source.size() and length <= maxHashLength)
        {
            const auto ch { static_cast<juce::juce_wchar> (static_cast<unsigned char> (source.at (offset + length))) };
            const bool isLowerHex { Document::isHexDigit (ch) and not (ch >= Chars::upperA and ch <= Chars::upperF) };

            if (not isLowerHex)
                break;

            hasHexLetter = hasHexLetter or not Document::isDigit (ch);
            ++length;
        }

        const bool hasWordBoundaryAfter { offset + length >= source.size() or not isWordChar (source.at (offset + length)) };

        if (length >= minHashLength and length <= maxHashLength and hasHexLetter and hasWordBoundaryAfter)
            return length;
    }

    return 0;
}

size_t ConsoleDocument::getToken (Cursor& cursor, int segmentType)
{
    const auto offset { cursor.getOffset() };

    if (offset == 0)
    {
        if (const auto lineType { getLineTokenType (cursor.source) }; lineType.has_value())
        {
            tokens.add ({ 0, cursor.source.size(), *lineType });
            return cursor.source.size();
        }
    }

    if (segmentType == map::DocumentTokenType::text)
    {
        if (const auto hashLength { getHashLength (cursor.source, offset) }; hashLength > 0)
        {
            tokens.add ({ offset, offset + hashLength, hash });
            return hashLength;
        }
    }

    return CodeDocument::getToken (cursor, segmentType);
}
