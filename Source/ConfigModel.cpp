#include "ConfigModel.h"

ConfigModel::ConfigModel (TITModel& modelToUse)
    : jam::Properties (jam::Identifier::toType (Id::config))
    , appModel (modelToUse)
{
    appendChild (jam::ConfigDocument::getOrCreate (files::titSettings)
                     ->getProperties (jam::Identifier::toType (Id::config))
                     .getChildWithName (jam::Identifier::toType (Id::preferences))
                     .createCopy());
}

ConfigModel* ConfigModel::getInstance() noexcept
{
    return jam::SharedInstance<ConfigModel>::getInstance();
}

jam::File ConfigModel::getConfigFile (const jam::String& fileName)
{
    return jam::File::getUserHomeDirectory()
        .getChildFile (files::configDirectory.toString())
        .getChildFile (fileName);
}

jam::PropertyValue ConfigModel::getPreference (const jam::Identifier& key) const
{
    return getChildWithName (jam::Identifier::toType (Id::preferences))
        .getProperty (jam::Identifier::toType (key));
}

std::pair<jam::Properties, jam::String> ConfigModel::getOrCreateConfigTree (const jam::File& file,
                                                                            const jam::ConfigDocument& defaultDocument,
                                                                            const jam::FixedSizeFunction<jam::Function::pointerCapacity, jam::String()>& getDefaultText,
                                                                            const jam::FixedSizeFunction<jam::Function::pointerCapacity, jam::Properties (const jam::ConfigDocument&)>& getTree,
                                                                            jam::Properties defaultTree)
{
    const auto fileDocument { jam::ConfigDocument::getOrCreateFileDocument (file, defaultDocument, getDefaultText) };
    jam::Document::Validator::Rules rules {};

    jam::ConfigValidator::addRules (rules, defaultDocument);
    jam::ConfigValidator::addTableRules (rules, defaultDocument);

    const auto result { fileDocument != nullptr ? jam::Document::Validator::isValid (rules, *fileDocument)
                                                : jam::ConfigDocument::isValid (file.loadFileAsString(), file.getFullPathName()) };

    if (fileDocument != nullptr and result.wasOk()) return { getTree (*fileDocument), {} };
    return { defaultTree, jam::String { result.getErrorMessage() } };
}

jam::Properties ConfigModel::getUserTree (const jam::ConfigDocument& document)
{
    static constexpr const char* globalQuitKey { text::Reading::globalQuitKey };
    auto tree { jam::ConfigDocument::getOrCreate (files::titSettings)->getProperties (jam::Identifier::toType (Id::config)).createCopy() };
    const auto disk { document.getProperties (jam::Identifier::toType (Id::config)) };

    jam::Properties::setValuesFrom (tree, disk);
    jam::Properties::addChildrenFrom (tree, disk);

    auto keys { tree.getChildWithName (jam::Identifier::toType (Id::keys)) };
    keys.appendChild (jam::Properties { jam::Identifier::toType (Id::quit), { { Id::value, jam::String { globalQuitKey } } } });
    return tree;
}

jam::Properties ConfigModel::getStyleTree (const jam::ConfigDocument& document)
{
    auto merged { getDefaultStyleTree() };
    const auto disk { jam::CssDocument::parse (jam::CssWriter {}.getText (document))
                          ->getProperties (jam::Identifier::toType (Id::config), jam::CssDocument::getSheetType (files::styleSheet)) };

    jam::Properties::setValuesFrom (merged, disk);
    jam::Properties::addChildrenFrom (merged, disk);
    return merged;
}

jam::Properties ConfigModel::getDefaultStyleTree()
{
    return jam::CssDocument::getOrCreate (files::styleSheet)
        ->getProperties (jam::Identifier::toType (Id::config), jam::CssDocument::getSheetType (files::styleSheet));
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
    auto keys { userTree.getChildWithName (jam::Identifier::toType (Id::keys)) };

    userTree.removeChild (keys);
    setValuesFrom (userTree);
    appModel.setChild (getChildWithName (jam::Identifier::toType (Id::preferences)).createCopy());
    appModel.setChild (keys);

    const auto themeFile { getConfigFile (files::theme.toString()) };
    auto [theme, themeError] { getOrCreateConfigTree (themeFile, themeDocument, getOrCreateDefaultThemeText, getStyleTree, getDefaultStyleTree()) };
    jam::StyleSheet::setFlex (theme, themeFile.getParentDirectory());

    appModel.setChild (theme);

    jam::Strings errors { userError, themeError };

    errors.removeEmptyStrings();
    appModel.getProperties().setProperty (Id::message, errors.joinIntoString (jam::String::charToString (Chars::newline)));
}

void ConfigModel::setPreference (const jam::Identifier& key, const jam::String& text)
{
    const auto file { getConfigFile (files::titSettings.toString()) };
    const auto document { jam::ConfigDocument::parse (file.loadFileAsString(), file.getFullPathName()) };

    if (document != nullptr)
    {
        if (const auto* row { document->getConfigRow (Id::preferences, key) }; row != nullptr)
        {
            const auto writeResult { file.replaceWithText (jam::MarkdownWriter { jam::MarkdownWriter::defaultLineWrap, {}, { { row->getChildByID (Id::value), text } } }.getText (*document)) };
            EXPECT (writeResult.wasOk());

            if (writeResult.wasOk())
                loadFromPath();
        }
    }
}
