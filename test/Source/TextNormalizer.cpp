#include "TextNormalizer.h"
#include "generated/ProjectInfo.h"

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

static size_t countDigits (std::string_view text, size_t pos, size_t maxCount) noexcept
{
    size_t count { 0 };

    while (pos + count < text.size() and count < maxCount and jam::Codec::Ascii::isDigit (text.at (pos + count)))
        ++count;

    return count;
}

static bool matchesMonthPrefix (std::string_view text, size_t pos) noexcept
{
    static constexpr std::array<std::string_view, 12> monthPrefixes {
        "Jan ", "Feb ", "Mar ", "Apr ", "May ", "Jun ",
        "Jul ", "Aug ", "Sep ", "Oct ", "Nov ", "Dec "
    };
    static constexpr size_t prefixLength { 4 };

    return std::any_of (monthPrefixes.begin(), monthPrefixes.end(), [text, pos] (std::string_view prefix)
    {
        return text.substr (pos, prefixLength).compare (prefix) == 0;
    });
}

static bool matchesYearDigits (std::string_view text, size_t pos) noexcept
{
    static constexpr size_t yearDigits { 4 };
    return pos + yearDigits <= text.size() and countDigits (text, pos, yearDigits) == yearDigits;
}

static jam::String replaceVersionCommit (const jam::String& text)
{
    static constexpr std::string_view productPrefix { "tit " };
    static constexpr std::string_view openParen { " (" };
    static constexpr std::string_view commitToken { "<commit>)" };

    const jam::String versionPrefix { jam::String { productPrefix } + ProjectInfo::versionString + openParen };
    const std::string_view view { text };
    const size_t start { view.find (versionPrefix) };

    if (start == std::string_view::npos)
        return text;

    const size_t valueStart { start + versionPrefix.size() };
    const size_t closeParen { view.find (static_cast<char> (Chars::closeParen), valueStart) };

    if (closeParen == std::string_view::npos)
        return text;

    jam::String result;
    result += view.substr (0, valueStart);
    result += commitToken;
    result += view.substr (closeParen + 1);
    return result;
}

static size_t getTimestampLength (std::string_view text, size_t pos) noexcept
{
    static constexpr size_t timestampLength { 16 };
    static constexpr size_t yearDigits { 4 };
    static constexpr size_t pairDigits { 2 };

    if (pos + timestampLength > text.size())
        return 0;

    const bool shapeOk { countDigits (text, pos, yearDigits) == yearDigits
                         and text.at (pos + 4) == '-'
                         and countDigits (text, pos + 5, pairDigits) == pairDigits
                         and text.at (pos + 7) == '-'
                         and countDigits (text, pos + 8, pairDigits) == pairDigits
                         and text.at (pos + 10) == ' '
                         and countDigits (text, pos + 11, pairDigits) == pairDigits
                         and text.at (pos + 13) == ':'
                         and countDigits (text, pos + 14, pairDigits) == pairDigits };

    return shapeOk ? timestampLength : 0;
}

static size_t getRelativeAgeLength (std::string_view text, size_t pos) noexcept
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

    if (text.substr (pos, justNowToken.size()).compare (justNowToken) == 0)
        return justNowToken.size();

    const size_t digitCount { countDigits (text, pos, text.size() - pos) };

    if (digitCount == 0)
        return 0;

    const size_t digitsEnd { pos + digitCount };

    for (const auto suffix : ageSuffixes)
    {
        if (text.substr (digitsEnd, suffix.size()).compare (suffix) == 0)
            return digitCount + suffix.size();
    }

    return 0;
}

static size_t getMonthDateLength (std::string_view text, size_t pos) noexcept
{
    static constexpr size_t prefixLength { 4 };
    static constexpr size_t maxDayDigits { 2 };
    static constexpr std::string_view yearSeparator { ", " };
    static constexpr size_t yearDigits { 4 };

    if (not matchesMonthPrefix (text, pos))
        return 0;

    const size_t dayDigits { countDigits (text, pos + prefixLength, maxDayDigits) };
    const size_t sepPos { pos + prefixLength + dayDigits };

    if (dayDigits > 0
        and text.substr (sepPos, yearSeparator.size()).compare (yearSeparator) == 0
        and matchesYearDigits (text, sepPos + yearSeparator.size()))
        return (sepPos + yearSeparator.size() + yearDigits) - pos;

    return 0;
}

static jam::String replaceDates (std::string_view text)
{
    static constexpr std::string_view dateToken { "<DATE>" };
    jam::String result;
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

static bool consumeBannerLine (std::string_view line, jam::String& result, jam::String& pendingBlank)
{
    if (isBannerLine (line))
    {
        pendingBlank.clear();
        return true;
    }

    if (isBlankLine (line) and pendingBlank.isEmpty())
        pendingBlank = line;
    else
    {
        result += pendingBlank;
        pendingBlank.clear();
        result += line;
    }

    return false;
}

jam::String TextNormalizer::getWithoutBanners (std::string_view text)
{
    jam::String result;
    jam::String pendingBlank;
    bool removedAny { false };
    size_t lineStart { 0 };

    while (lineStart < text.size())
    {
        const size_t lineEnd { findNextLineEnd (text, lineStart) };
        removedAny = consumeBannerLine (text.substr (lineStart, lineEnd - lineStart), result, pendingBlank) or removedAny;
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
    static constexpr std::string_view caseToken { "<CASE>" };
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

int TextNormalizer::findFirstDifferingLine (std::string_view left, std::string_view right) noexcept
{
    int lineNumber { 1 };
    size_t index { 0 };
    const size_t minSize { left.size() < right.size() ? left.size() : right.size() };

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
