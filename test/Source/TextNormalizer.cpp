#include "TextNormalizer.h"
#include "generated/ProjectInfo.h"

#if JAM_WINDOWS
#include <windows.h>
#endif

static constexpr std::string_view caseToken { "<CASE>" };

static bool isBannerLine (std::string_view line) noexcept
{
    static constexpr std::string_view bannerGlyphRun { "\xe2\x96\x91\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88" };
    return line.find (bannerGlyphRun) != std::string_view::npos;
}

static bool isBlankLine (std::string_view line) noexcept
{
    return jam::String::trim (line).empty();
}

static size_t findNextLineEnd (std::string_view text, size_t lineStart) noexcept
{
    const size_t newlinePos { text.find (static_cast<char> (Chars::newline), lineStart) };
    return newlinePos != std::string_view::npos ? newlinePos + 1 : text.size();
}

static jam::String getTrimmedLeadingBlankLines (std::string_view text)
{
    size_t lineStart { 0 };

    while (lineStart < text.size())
    {
        const size_t lineEnd { findNextLineEnd (text, lineStart) };

        if (not isBlankLine (text.substr (lineStart, lineEnd - lineStart)))
            return jam::String { text.substr (lineStart) };

        lineStart = lineEnd;
    }

    return {};
}

static constexpr size_t monthPrefixLength { 4 };
static constexpr size_t yearDigits { 4 };

static size_t countDigits (std::string_view text, size_t position, size_t maxCount) noexcept
{
    size_t count { 0 };

    while (position + count < text.size() and count < maxCount and jam::Codec::Ascii::isDigit (text.at (position + count)))
        ++count;

    return count;
}

static bool matchesMonthPrefix (std::string_view text, size_t position) noexcept
{
    static constexpr std::array<std::string_view, 12> monthPrefixes {
        "Jan ", "Feb ", "Mar ", "Apr ", "May ", "Jun ",
        "Jul ", "Aug ", "Sep ", "Oct ", "Nov ", "Dec "
    };

    return std::any_of (monthPrefixes.begin(), monthPrefixes.end(), [text, position] (std::string_view prefix)
    {
        return text.substr (position, monthPrefixLength).compare (prefix) == 0;
    });
}

static bool matchesYearDigits (std::string_view text, size_t position) noexcept
{
    return position + yearDigits <= text.size() and countDigits (text, position, yearDigits) == yearDigits;
}

static jam::String replaceVersionCommit (std::string_view text)
{
    static constexpr std::string_view productPrefix { "tit " };
    static constexpr std::string_view openParen { " (" };
    static constexpr std::string_view commitToken { "<commit>)" };

    const jam::String versionPrefix { jam::String { productPrefix } + ProjectInfo::versionString + openParen };
    const size_t start { text.find (versionPrefix) };

    if (start != std::string_view::npos)
    {
        const size_t valueStart { start + versionPrefix.size() };
        const size_t closeParen { text.find (static_cast<char> (Chars::closeParen), valueStart) };

        if (closeParen != std::string_view::npos)
        {
            jam::String result {};
            result += text.substr (0, valueStart);
            result += commitToken;
            result += text.substr (closeParen + 1);
            return result;
        }
    }

    return jam::String { text };
}

static size_t getTimestampLength (std::string_view text, size_t position) noexcept
{
    static constexpr size_t timestampLength { 16 };
    static constexpr size_t pairDigits { 2 };
    static constexpr size_t firstDashOffset { 4 };
    static constexpr size_t monthOffset { 5 };
    static constexpr size_t secondDashOffset { 7 };
    static constexpr size_t dayOffset { 8 };
    static constexpr size_t spaceOffset { 10 };
    static constexpr size_t hourOffset { 11 };
    static constexpr size_t colonOffset { 13 };
    static constexpr size_t minuteOffset { 14 };
    static constexpr char dateSeparator { '-' };
    static constexpr char timeSeparator { ':' };

    if (position + timestampLength > text.size())
        return 0;

    const bool shapeOk { countDigits (text, position, yearDigits) == yearDigits
                         and text.at (position + firstDashOffset) == dateSeparator
                         and countDigits (text, position + monthOffset, pairDigits) == pairDigits
                         and text.at (position + secondDashOffset) == dateSeparator
                         and countDigits (text, position + dayOffset, pairDigits) == pairDigits
                         and text.at (position + spaceOffset) == static_cast<char> (Chars::space)
                         and countDigits (text, position + hourOffset, pairDigits) == pairDigits
                         and text.at (position + colonOffset) == timeSeparator
                         and countDigits (text, position + minuteOffset, pairDigits) == pairDigits };

    return shapeOk ? timestampLength : 0;
}

static size_t getRelativeAgeLength (std::string_view text, size_t position) noexcept
{
    static constexpr std::string_view justNowToken { "just now" };
    static constexpr std::array<std::string_view, 14> ageSuffixes {
        " seconds ago",
        " second ago",
        " minutes ago",
        " minute ago",
        " hours ago",
        " hour ago",
        " days ago",
        " day ago",
        " weeks ago",
        " week ago",
        " months ago",
        " month ago",
        " years ago",
        " year ago"
    };

    if (text.substr (position, justNowToken.size()).compare (justNowToken) == 0)
        return justNowToken.size();

    const size_t digitCount { countDigits (text, position, text.size() - position) };

    if (digitCount == 0)
        return 0;

    const size_t digitsEnd { position + digitCount };

    for (const auto suffix : ageSuffixes)
    {
        if (text.substr (digitsEnd, suffix.size()).compare (suffix) == 0)
            return digitCount + suffix.size();
    }

    return 0;
}

static size_t getMonthDateLength (std::string_view text, size_t position) noexcept
{
    static constexpr size_t maxDayDigits { 2 };
    static constexpr std::string_view yearSeparator { ", " };

    if (not matchesMonthPrefix (text, position))
        return 0;

    const size_t dayDigits { countDigits (text, position + monthPrefixLength, maxDayDigits) };
    const size_t separatorPosition { position + monthPrefixLength + dayDigits };

    if (dayDigits > 0
        and text.substr (separatorPosition, yearSeparator.size()).compare (yearSeparator) == 0
        and matchesYearDigits (text, separatorPosition + yearSeparator.size()))
        return (separatorPosition + yearSeparator.size() + yearDigits) - position;

    return 0;
}

static jam::String replaceDates (std::string_view text)
{
    static constexpr std::string_view dateToken { "<DATE>" };
    jam::String result {};
    size_t cursor { 0 };

    while (cursor < text.size())
    {
        const size_t timestampLength { getTimestampLength (text, cursor) };
        const size_t monthDateLength { timestampLength > 0 ? 0 : getMonthDateLength (text, cursor) };
        const size_t matchLength { timestampLength > 0 ? timestampLength : (monthDateLength > 0 ? monthDateLength : getRelativeAgeLength (text, cursor)) };

        if (matchLength > 0)
        {
            result += dateToken;
            cursor += matchLength;
        }
        else
        {
            result.pushBack (text.at (cursor));
            ++cursor;
        }
    }

    return result;
}

jam::String TextNormalizer::getWithoutBanners (std::string_view text)
{
    jam::String result {};
    jam::String pendingBlank {};
    bool removedAny { false };
    size_t lineStart { 0 };

    while (lineStart < text.size())
    {
        const size_t lineEnd { findNextLineEnd (text, lineStart) };
        const std::string_view line { text.substr (lineStart, lineEnd - lineStart) };

        if (isBannerLine (line))
        {
            pendingBlank.clear();
            removedAny = true;
        }
        else if (isBlankLine (line) and pendingBlank.isEmpty())
            pendingBlank = line;
        else
        {
            result += pendingBlank;
            pendingBlank.clear();
            result += line;
        }

        lineStart = lineEnd;
    }

    result += pendingBlank;
    return isBlankLine (result) ? jam::String {} : (removedAny ? getTrimmedLeadingBlankLines (result) : result);
}

jam::String TextNormalizer::getNormalized (std::string_view text,
                                           const jam::File& caseHomeDirectory,
                                           const jam::File& caseDirectory,
                                           const jam::Strings& longHashes,
                                           const jam::Strings& shortHashes)
{
    static constexpr std::string_view homeToken { "<HOME>" };
    static constexpr std::string_view longHashToken { "<HASH40>" };
    static constexpr std::string_view shortHashToken { "<HASH7>" };

    jam::String normalized { text };
    normalized = normalized.replace (caseHomeDirectory.getFullPathName(), homeToken);
    normalized = normalized.replace (caseDirectory.getFullPathName(), caseToken);

    for (const auto& hash : longHashes)
        normalized = normalized.replace (hash, longHashToken);

    for (const auto& hash : shortHashes)
        normalized = normalized.replace (hash, shortHashToken);

    normalized = replaceVersionCommit (normalized);
    normalized = replaceDates (normalized);
    return normalized;
}

static std::string_view getIconPrefix (std::string_view content) noexcept
{
    static constexpr std::array<std::string_view, 2> iconPrefixes {
        "\xf0\x9f\x93\x81 ",
        "\xf0\x9f\x94\x97 "
    };

    for (const auto prefix : iconPrefixes)
    {
        if (content.size() >= prefix.size() and content.substr (0, prefix.size()).compare (prefix) == 0)
            return prefix;
    }

    return {};
}

static size_t findHeaderBadgeStart (std::string_view content, size_t prefixSize) noexcept
{
    static constexpr std::string_view gapToken { "  " };
    const size_t gapPos { content.find (gapToken, prefixSize) };

    if (gapPos != std::string_view::npos)
    {
        const std::string_view leftSegment { content.substr (prefixSize, gapPos - prefixSize) };
        const bool isPathSegment { leftSegment.find (static_cast<char> (Chars::slash)) != std::string_view::npos
                                   or leftSegment.find (static_cast<char> (Chars::backslash)) != std::string_view::npos
                                   or leftSegment.find (caseToken) != std::string_view::npos };

        if (isPathSegment)
        {
            size_t badgeStart { gapPos };

            while (badgeStart < content.size() and content.at (badgeStart) == static_cast<char> (Chars::space))
                ++badgeStart;

            return badgeStart;
        }
    }

    return std::string_view::npos;
}

static bool isBrailleLine (std::string_view line) noexcept
{
    static constexpr uint8_t brailleLeadByte { 0xe2u };
    static constexpr uint8_t brailleSecondMin { 0xa0u };
    static constexpr uint8_t brailleSecondMax { 0xa3u };
    static constexpr uint8_t brailleThirdMin { 0x80u };
    static constexpr uint8_t brailleThirdMax { 0xbfu };
    static constexpr size_t brailleSequenceLength { 3 };

    for (size_t index { 0 }; index + brailleSequenceLength <= line.size(); ++index)
    {
        const uint8_t first { static_cast<uint8_t> (line.at (index)) };
        const uint8_t second { static_cast<uint8_t> (line.at (index + 1)) };
        const uint8_t third { static_cast<uint8_t> (line.at (index + 2)) };

        if (first == brailleLeadByte
            and second >= brailleSecondMin and second <= brailleSecondMax
            and third >= brailleThirdMin and third <= brailleThirdMax)
            return true;
    }

    return false;
}

static size_t findCsiSgrEnd (std::string_view text, size_t start) noexcept
{
    static constexpr size_t csiPrefixLength { 2 };
    size_t end { start };

    if (start + csiPrefixLength <= text.size()
        and text.at (start) == static_cast<char> (Chars::escapeCharacter)
        and text.at (start + 1) == static_cast<char> (Chars::openBracket))
    {
        size_t scan { start + csiPrefixLength };

        while (scan < text.size()
               and (jam::Codec::Ascii::isDigit (text.at (scan)) or text.at (scan) == static_cast<char> (Chars::semicolon)))
            ++scan;

        if (scan < text.size() and text.at (scan) == static_cast<char> (Chars::lowerM))
            end = scan + 1;
    }

    return end;
}

static jam::String stripSgrSequences (std::string_view text)
{
    jam::String stripped {};
    size_t cursor { 0 };

    while (cursor < text.size())
    {
        const size_t sequenceEnd { findCsiSgrEnd (text, cursor) };

        if (sequenceEnd > cursor)
            cursor = sequenceEnd;
        else
        {
            stripped.pushBack (text.at (cursor));
            ++cursor;
        }
    }

    return stripped;
}

static jam::String getPrecomposed (std::string_view text)
{
#if JAM_WINDOWS
    const auto wide { jam::Codec::Utf16::toWideString (text) };

    if (not wide.empty())
    {
        const int foldedSize { FoldStringW (MAP_PRECOMPOSED, wide.data(), static_cast<int> (wide.size()), nullptr, 0) };
        EXPECT (foldedSize > 0);

        if (foldedSize > 0)
        {
            jam::Array<wchar_t> folded {};
            folded.resize (foldedSize);
            const int written { FoldStringW (MAP_PRECOMPOSED, wide.data(), static_cast<int> (wide.size()), folded.data(), foldedSize) };
            EXPECT (written > 0);

            if (written > 0)
                return jam::Codec::Utf16::fromWideString (std::wstring_view { folded.data(), static_cast<size_t> (written) });
        }
    }
#endif

    return jam::String { text };
}

static jam::String getNormalizedComparisonLine (std::string_view line)
{
    static constexpr std::string_view pathToken { "<PATH>" };
    const bool hasNewline { not line.empty() and line.at (line.size() - 1) == static_cast<char> (Chars::newline) };
    const std::string_view content { hasNewline ? line.substr (0, line.size() - 1) : line };
    const std::string_view iconPrefix { getIconPrefix (content) };
    const size_t badgeStart { iconPrefix.empty() ? std::string_view::npos : findHeaderBadgeStart (content, iconPrefix.size()) };

    if (badgeStart != std::string_view::npos)
    {
        jam::String normalized {};
        normalized += iconPrefix;
        normalized += pathToken;
        normalized.pushBack (static_cast<char> (Chars::space));
        normalized += content.substr (badgeStart);

        if (hasNewline)
            normalized.pushBack (static_cast<char> (Chars::newline));

        return normalized;
    }

    return isBrailleLine (line) ? stripSgrSequences (line) : jam::String { line };
}

jam::String TextNormalizer::getNormalizedForComparison (std::string_view text)
{
    jam::String result {};
    size_t lineStart { 0 };

    while (lineStart < text.size())
    {
        const size_t lineEnd { findNextLineEnd (text, lineStart) };
        result += getNormalizedComparisonLine (text.substr (lineStart, lineEnd - lineStart));
        lineStart = lineEnd;
    }

    return getPrecomposed (result);
}

int TextNormalizer::findFirstDifferingLine (std::string_view left, std::string_view right) noexcept
{
    int lineNumber { 1 };
    size_t index { 0 };
    const size_t minSize { jam::findMinimum (left.size(), right.size()) };

    while (index < minSize and left.at (index) == right.at (index))
    {
        if (left.at (index) == static_cast<char> (Chars::newline))
            ++lineNumber;

        ++index;
    }

    return lineNumber;
}

std::string_view TextNormalizer::getLineAt (std::string_view text, int targetLine) noexcept
{
    int lineNumber { 1 };
    size_t lineStart { 0 };

    for (size_t index { 0 }; index < text.size(); ++index)
    {
        if (text.at (index) == static_cast<char> (Chars::newline))
        {
            if (lineNumber == targetLine)
                return text.substr (lineStart, index - lineStart);

            ++lineNumber;
            lineStart = index + 1;
        }
    }

    return lineNumber == targetLine ? text.substr (lineStart) : std::string_view {};
}
