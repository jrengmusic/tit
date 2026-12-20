#pragma once
#include <jam.h>

struct TextNormalizer
{
    static jam::String getWithoutBanners (std::string_view text);

    static jam::String getNormalized (std::string_view text,
                                      const jam::File& caseHomeDirectory,
                                      const jam::File& caseDirectory,
                                      const jam::Strings& longHashes,
                                      const jam::Strings& shortHashes);

    static int findFirstDifferingLine (std::string_view left, std::string_view right) noexcept;

    static std::string_view getLineAt (std::string_view text, int targetLine) noexcept;
};
