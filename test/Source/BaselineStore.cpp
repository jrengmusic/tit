#include "BaselineStore.h"
#include "TextNormalizer.h"

static void addEntryMismatch (jam::Strings& mismatches,
                              const jam::String& caseName,
                              const jam::String& entryKey,
                              const jam::MemoryBlock& observedBlock,
                              const BaselineStore::Entries& baseline)
{
    static constexpr std::string_view missingPrefix { ": missing " };
    static constexpr std::string_view mismatchPrefix { ": mismatch " };
    static constexpr std::string_view linePrefix { " line " };
    static constexpr std::string_view expectedLabel { "  expected: " };
    static constexpr std::string_view observedLabel { "  observed: " };

    const auto found { baseline.find (entryKey) };

    if (found != baseline.end())
    {
        const auto& [baselineKey, baselineBlock] { *found };
        jam::ignoreUnused (baselineKey);

        if (not baselineBlock.matches (observedBlock.getData(), observedBlock.getSize()))
        {
            const int diffLine { TextNormalizer::findFirstDifferingLine (baselineBlock.getView(), observedBlock.getView()) };
            mismatches.add (caseName + mismatchPrefix + entryKey + linePrefix + jam::String { diffLine });
            mismatches.add (jam::String { expectedLabel } + TextNormalizer::getLineAt (baselineBlock.getView(), diffLine));
            mismatches.add (jam::String { observedLabel } + TextNormalizer::getLineAt (observedBlock.getView(), diffLine));
        }
    }
    else
    {
        mismatches.add (caseName + missingPrefix + entryKey);
    }
}

jam::MemoryBlock BaselineStore::getBlock (std::string_view text)
{
    return { text.data(), text.size() };
}

void BaselineStore::setBaseline (const jam::File& caseBaseline, const Entries& observed)
{
    caseBaseline.deleteRecursively();

    for (const auto& [entryKey, entryBlock] : observed)
    {
        const auto entryFile { caseBaseline.getChildFile (entryKey) };
        [[maybe_unused]] const auto created { entryFile.getParentDirectory().createDirectory() };
        EXPECT (created.wasOk());
        [[maybe_unused]] const auto writeResult { entryFile.replaceWithText (entryBlock.getView()) };
        EXPECT (writeResult.wasOk());
    }
}

BaselineStore::Entries BaselineStore::getBaseline (const jam::File& directory, const jam::String& prefix)
{
    Entries baseline;

    if (directory.isDirectory())
    {
        for (const auto& entry : jam::RangedDirectoryIterator (directory))
        {
            const jam::String entryName { entry.getName() };
            const jam::String entryKey { prefix + entryName };
            const auto entryFile { directory.getChildFile (entryName) };

            if (entry.isDirectory())
            {
                auto childEntries (getBaseline (entryFile, entryKey + static_cast<char> (Chars::slash)));

                for (auto& [childKey, childBlock] : childEntries)
                    baseline.set (childKey, std::move (childBlock));
            }
            else
            {
                baseline.set (entryKey, entryFile.loadFileAsData());
            }
        }
    }

    return baseline;
}

jam::Strings BaselineStore::getMismatches (const Entries& observed, const Entries& baseline, const jam::String& caseName)
{
    static constexpr std::string_view extraPrefix { ": extra " };
    jam::Strings mismatches;

    for (const auto& [entryKey, entryBlock] : observed)
        addEntryMismatch (mismatches, caseName, entryKey, entryBlock, baseline);

    for (const auto& [baselineKey, baselineBlock] : baseline)
    {
        jam::ignoreUnused (baselineBlock);

        if (observed.find (baselineKey) == observed.end())
            mismatches.add (caseName + extraPrefix + baselineKey);
    }

    return mismatches;
}
