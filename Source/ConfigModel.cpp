#include "ConfigModel.h"

ConfigModel::ConfigModel (TITModel& modelToUse)
    : jam::Model (jam::Identifier::toType (Id::config))
    , appModel (modelToUse)
{
    state.appendChild (jam::ConfigDocument::getOrCreate (files::titSettings)
                           ->getValueTree (jam::Identifier::toType (Id::config))
                           .getChildWithName (jam::Identifier::toType (Id::preferences).toJuceIdentifier())
                           .createCopy(),
                       nullptr);
}

ConfigModel* ConfigModel::getInstance() noexcept
{
    return jam::SharedInstance<ConfigModel>::getInstance();
}

juce::File ConfigModel::getConfigFile (const jam::String& fileName)
{
    return juce::File::getSpecialLocation (juce::File::userHomeDirectory)
        .getChildFile (files::configDirectory.toString().toJuceString())
        .getChildFile (fileName.toJuceString());
}

juce::var ConfigModel::getPreference (const jam::Identifier& key) const
{
    return state.getChildWithName (jam::Identifier::toType (Id::preferences).toJuceIdentifier())
        .getProperty (jam::Identifier::toType (key).toJuceIdentifier());
}

std::pair<juce::ValueTree, jam::String> ConfigModel::getOrCreateConfigTree (const juce::File& file,
                                                                             const jam::ConfigDocument& defaultDocument,
                                                                             const std::function<jam::String()>& getDefaultText,
                                                                             const std::function<juce::ValueTree (const jam::ConfigDocument&)>& getTree,
                                                                             juce::ValueTree defaultTree)
{
    const auto fileDocument { jam::ConfigDocument::getOrCreateFileDocument (file, defaultDocument, getDefaultText) };
    jam::Document::Validator::Rules rules {};

    jam::ConfigValidator::addRules (rules, defaultDocument);
    jam::ConfigValidator::addTableRules (rules, defaultDocument);

    const auto result { fileDocument != nullptr ? jam::Document::Validator::isValid (rules, *fileDocument)
                                                : jam::ConfigDocument::isValid (jam::String { file.loadFileAsString() }, jam::String { file.getFullPathName() }) };

    if (result.wasOk()) return { getTree (*fileDocument), {} };
    return { defaultTree, jam::String { result.getErrorMessage() } };
}

static bool hasOverlappingMode (const juce::ValueTree& keys, const juce::ValueTree& candidate)
{
    const auto candidateType { jam::Identifier::toType (jam::Identifier { candidate.getType() }).toJuceIdentifier() };
    const auto candidateModes (jam::Strings::fromTokens (jam::String { candidate.getProperty (Id::mode.toJuceIdentifier()).toString() }, false));

    for (const auto& existing : keys)
    {
        if (existing.hasType (candidateType))
        {
            const auto existingModes (jam::Strings::fromTokens (jam::String { existing.getProperty (Id::mode.toJuceIdentifier()).toString() }, false));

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
    auto tree { document.getValueTree (jam::Identifier::toType (Id::config)) };
    auto keys { tree.getChildWithName (jam::Identifier::toType (Id::keys).toJuceIdentifier()) };

    for (const auto& child : jam::TextEditor::getDefaultKeys())
        if (not hasOverlappingMode (keys, child))
            keys.appendChild (child.createCopy(), nullptr);

    keys.appendChild (juce::ValueTree { jam::Identifier::toType (Id::quit).toJuceIdentifier(), { { Id::value.toJuceIdentifier(), globalQuitKey } } }, nullptr);
    return tree;
}

juce::ValueTree ConfigModel::getStyleTree (const jam::ConfigDocument& document)
{
    auto merged { getDefaultStyleTree() };
    const auto disk { jam::CssDocument::parse (jam::CssWriter {}.getText (document))
                          ->getValueTree (jam::Identifier::toType (Id::config), jam::CssDocument::getSheetType (files::styleSheet)) };

    jam::Model::setValuesFrom (merged, disk);
    jam::Model::addChildrenFrom (merged, disk);
    return merged;
}

juce::ValueTree ConfigModel::getDefaultStyleTree()
{
    return jam::CssDocument::getOrCreate (files::styleSheet)
        ->getValueTree (jam::Identifier::toType (Id::config), jam::CssDocument::getSheetType (files::styleSheet));
}

const jam::String& ConfigModel::getOrCreateDefaultThemeText()
{
    static const jam::String defaultText { BinaryData::getString (files::theme) + static_cast<char> (Chars::newline)
                                           + jam::MarkdownWriter {}.getText (jam::ConfigDocument::toDocument (*jam::CssDocument::getOrCreate (files::styleSheet))) };

    return defaultText;
}

void ConfigModel::loadFromPath()
{
    const auto& userDocument { *jam::ConfigDocument::getOrCreate (files::titSettings) };
    const auto& themeDocument { *jam::ConfigDocument::getOrCreate (files::theme, getOrCreateDefaultThemeText()) };
    auto [userTree, userError] { getOrCreateConfigTree (getConfigFile (files::titSettings.toString()), userDocument,
                                                        [] { return BinaryData::getString (files::titSettings); },
                                                        getUserTree, getUserTree (userDocument)) };
    auto keys { userTree.getChildWithName (jam::Identifier::toType (Id::keys).toJuceIdentifier()) };

    userTree.removeChild (keys, nullptr);
    setValuesFrom (userTree);
    appModel.setChild (state.getChildWithName (jam::Identifier::toType (Id::preferences).toJuceIdentifier()).createCopy());
    appModel.setChild (keys);

    const auto themeFile { getConfigFile (files::theme.toString()) };
    auto [theme, themeError] { getOrCreateConfigTree (themeFile, themeDocument, getOrCreateDefaultThemeText, getStyleTree, getDefaultStyleTree()) };
    jam::StyleManager::setFlex (theme, themeFile.getParentDirectory());

    appModel.setChild (theme);

    jam::Strings errors { userError, themeError };

    errors.removeEmptyStrings();
    appModel.state.setProperty (Id::message.toJuceIdentifier(), errors.joinIntoString (jam::String::charToString (Chars::newline)).toJuceString(), nullptr);
}

void ConfigModel::setPreference (const jam::Identifier& key, const jam::String& text)
{
    const auto file { getConfigFile (files::titSettings.toString()) };
    const auto document { jam::ConfigDocument::parse (jam::String { file.loadFileAsString() }, jam::String { file.getFullPathName() }) };

    if (document != nullptr)
    {
        if (const auto* row { document->getConfigRow (Id::preferences, key) }; row != nullptr)
        {
            file.replaceWithText (jam::MarkdownWriter { jam::MarkdownWriter::defaultLineWrap, {}, { { row->getChildByID (Id::value), text } } }.getText (*document).toJuceString());
            loadFromPath();
        }
    }
}
