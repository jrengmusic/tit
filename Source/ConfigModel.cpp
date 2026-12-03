#include "ConfigModel.h"

ConfigModel::ConfigModel (TITModel& modelToUse)
    : jam::Model (jam::Format::toType (Id::config))
    , appModel (modelToUse)
{
    state.appendChild (jam::ConfigDocument::getOrCreate (juce::Identifier { files::titSettings })
                           ->getValueTree (jam::Format::toType (Id::config))
                           .getChildWithName (jam::Format::toType (Id::preferences))
                           .createCopy(),
                       nullptr);
}

ConfigModel* ConfigModel::getInstance() noexcept
{
    return jam::SharedInstance<ConfigModel>::getInstance();
}

juce::File ConfigModel::getConfigFile (const juce::String& fileName)
{
    return juce::File::getSpecialLocation (juce::File::userHomeDirectory)
        .getChildFile (files::configDirectory)
        .getChildFile (fileName);
}

juce::var ConfigModel::getPreference (const juce::Identifier& key) const
{
    return state.getChildWithName (jam::Format::toType (Id::preferences))
        .getProperty (jam::Format::toType (key));
}

std::pair<juce::ValueTree, juce::String> ConfigModel::getOrCreateConfigTree (const juce::File& file,
                                                                             const jam::ConfigDocument& defaultDocument,
                                                                             const std::function<juce::String()>& getDefaultText,
                                                                             const std::function<juce::ValueTree (const jam::ConfigDocument&)>& getTree,
                                                                             juce::ValueTree defaultTree)
{
    const auto fileDocument { jam::ConfigDocument::getOrCreateFileDocument (file, defaultDocument, getDefaultText) };
    jam::Document::Validator::Rules rules {};

    jam::ConfigValidator::addRules (rules, defaultDocument);
    jam::ConfigValidator::addTableRules (rules, defaultDocument);

    const auto result { fileDocument != nullptr ? jam::Document::Validator::isValid (rules, *fileDocument)
                                                : jam::ConfigDocument::isValid (file.loadFileAsString(), file.getFullPathName()) };

    if (result.wasOk()) return { getTree (*fileDocument), {} };
    return { defaultTree, result.getErrorMessage() };
}

static bool hasOverlappingMode (const juce::ValueTree& keys, const juce::ValueTree& candidate)
{
    const auto candidateType { jam::Format::toType (candidate.getType()) };
    const auto candidateModes (juce::StringArray::fromTokens (candidate.getProperty (Id::mode).toString(), false));

    for (const auto& existing : keys)
    {
        if (existing.hasType (candidateType))
        {
            const auto existingModes (juce::StringArray::fromTokens (existing.getProperty (Id::mode).toString(), false));

            if (existingModes.isEmpty() or candidateModes.isEmpty()) return true;

            for (const auto& mode : candidateModes)
                if (existingModes.contains (mode)) return true;
        }
    }

    return false;
}

juce::ValueTree ConfigModel::getUserTree (const jam::ConfigDocument& document)
{
    static constexpr const char* globalQuitKey { "ctrl+c" };
    auto tree { document.getValueTree (jam::Format::toType (Id::config)) };
    auto keys { tree.getChildWithName (jam::Format::toType (Id::keys)) };

    for (const auto& child : jam::TextEditor::getDefaultKeys())
        if (not hasOverlappingMode (keys, child))
            keys.appendChild (child.createCopy(), nullptr);

    keys.appendChild (juce::ValueTree { jam::Format::toType (Id::quit), { { Id::value, globalQuitKey } } }, nullptr);
    return tree;
}

juce::ValueTree ConfigModel::getStyleTree (const jam::ConfigDocument& document)
{
    auto merged { getDefaultStyleTree() };
    const auto disk { jam::CssDocument::parse (jam::CssWriter {}.getText (document))
                          ->getValueTree (jam::Format::toType (Id::config), jam::CssDocument::getSheetType (files::styleSheet)) };

    jam::Model::setValuesFrom (merged, disk);
    jam::Model::addChildrenFrom (merged, disk);
    return merged;
}

juce::ValueTree ConfigModel::getDefaultStyleTree()
{
    return jam::CssDocument::getOrCreate (juce::Identifier { files::styleSheet })
        ->getValueTree (jam::Format::toType (Id::config), jam::CssDocument::getSheetType (files::styleSheet));
}

const juce::String& ConfigModel::getOrCreateDefaultThemeText()
{
    static const juce::String defaultText { BinaryData::getString (files::theme) + juce::String::charToString (Chars::newline)
                                            + jam::MarkdownWriter {}.getText (jam::ConfigDocument::toDocument (*jam::CssDocument::getOrCreate (juce::Identifier { files::styleSheet }))) };

    return defaultText;
}

void ConfigModel::loadFromPath()
{
    const auto& userDocument { *jam::ConfigDocument::getOrCreate (juce::Identifier { files::titSettings }) };
    const auto& themeDocument { *jam::ConfigDocument::getOrCreate (juce::Identifier { files::theme }, getOrCreateDefaultThemeText()) };
    auto [userTree, userError] { getOrCreateConfigTree (getConfigFile (files::titSettings), userDocument,
                                                        [] { return BinaryData::getString (files::titSettings); },
                                                        getUserTree, getUserTree (userDocument)) };
    auto keys { userTree.getChildWithName (jam::Format::toType (Id::keys)) };

    userTree.removeChild (keys, nullptr);
    setValuesFrom (userTree);
    appModel.setChild (state.getChildWithName (jam::Format::toType (Id::preferences)).createCopy());
    appModel.setChild (keys);

    const auto themeFile { getConfigFile (files::theme) };
    auto [theme, themeError] { getOrCreateConfigTree (themeFile, themeDocument, getOrCreateDefaultThemeText, getStyleTree, getDefaultStyleTree()) };

    appModel.setChild (theme);

    juce::StringArray errors { userError, themeError };

    errors.removeEmptyStrings();
    appModel.state.setProperty (Id::message, errors.joinIntoString (juce::String::charToString (Chars::newline)), nullptr);
}

void ConfigModel::setPreference (const juce::Identifier& key, const juce::String& text)
{
    const auto file { getConfigFile (files::titSettings) };
    const auto document { jam::ConfigDocument::parse (file.loadFileAsString(), file.getFullPathName()) };

    if (document != nullptr)
    {
        if (const auto* row { document->getConfigRow (Id::preferences, key) }; row != nullptr)
        {
            file.replaceWithText (jam::MarkdownWriter { jam::MarkdownWriter::defaultLineWrap, {}, { { row->getChildByID (Id::value), text } } }.getText (*document));
            loadFromPath();
        }
    }
}
