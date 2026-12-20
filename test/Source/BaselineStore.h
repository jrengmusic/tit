#pragma once
#include <jam.h>

struct BaselineStore
{
    using Entries = jam::HashMap<jam::String, jam::MemoryBlock>;

    static jam::MemoryBlock getBlock (std::string_view text);

    static void setBaseline (const jam::File& caseBaseline, const Entries& observed);

    static Entries getBaseline (const jam::File& directory, const jam::String& prefix);

    static jam::Strings getMismatches (const Entries& observed, const Entries& baseline, const jam::String& caseName);
};
