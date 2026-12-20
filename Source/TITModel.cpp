#include "TITModel.h"

static void addParameters (jam::Model& model, const jam::Identifier& group, const jam::MarkdownDocument& document, const jam::Identifier& tableId)
{
    static const auto parameterConstruction ([]
    {
        jam::Function::Map<jam::Identifier, jam::Function::pointerCapacity, void (jam::Model&, const jam::Identifier&, const jam::MarkdownDocument&, const jam::Document::Element&)> map;

        map.add (Id::boolean, [] (const jam::Identifier&, jam::Model& owner, const jam::Identifier& rowGroup, const jam::MarkdownDocument& doc, const jam::Document::Element& row)
        {
            owner.addBool (rowGroup,
                           jam::Identifier { doc.getTableValue (row, Id::id) },
                           jam::PropertyConvert::toBool (jam::PropertyValue { doc.getTableValue (row, Id::defaultValue) }));
        });

        const auto addInt { [] (const jam::Identifier&, jam::Model& owner, const jam::Identifier& rowGroup, const jam::MarkdownDocument& doc, const jam::Document::Element& row)
        {
            owner.addInt (rowGroup, jam::Identifier { doc.getTableValue (row, Id::id) }, doc.getTableValue (row, Id::defaultValue).getIntValue());
        } };

        map.add (Id::choice, addInt);
        map.add (Id::integer, addInt);

        map.add (Id::string, [] (const jam::Identifier&, jam::Model& owner, const jam::Identifier& rowGroup, const jam::MarkdownDocument& doc, const jam::Document::Element& row)
        {
            const int maxLength { doc.getTableValue (row, Id::max).getIntValue() };
            const auto defaultValue { doc.getTableValue (row, Id::defaultValue) };
            owner.addText (rowGroup,
                           jam::Identifier { doc.getTableValue (row, Id::id) },
                           jam::Strings::getView (defaultValue),
                           maxLength > 0 ? maxLength : jam::Parameters::maxTextLength);
        });

        map.add (Id::int64, [] (const jam::Identifier&, jam::Model& owner, const jam::Identifier& rowGroup, const jam::MarkdownDocument& doc, const jam::Document::Element& row)
        {
            owner.addInt64 (rowGroup, jam::Identifier { doc.getTableValue (row, Id::id) }, doc.getTableValue (row, Id::defaultValue).getLargeIntValue());
        });

        return map;
    }());

    for (auto* row : document.getTableRows (tableId))
        parameterConstruction.get (jam::Identifier { document.getTableValue (*row, Id::type) }, model, group, document, *row);
}

TITModel* TITModel::getInstance() noexcept
{
    return jam::SharedInstance<TITModel>::getInstance();
}

TITModel::TITModel()
    : jam::Model (jam::Identifier::toType (Id::tit))
{
    const auto& document { *jam::MarkdownDocument::getOrCreate (files::parameters) };
    jam::ModelLayout::addParameters (*this, document);

    addParameters (*this, jam::Identifier::toType (Id::git), document, Id::git);

    static const jam::SharedInstance<map::Chain> chains { std::in_place };

    for (const auto& [chainKey, chainId] : chains->get())
        addParameters (*this, jam::Identifier::toType (chainId), document, Id::chain);

    const auto historyType { jam::Identifier::toType (Id::history) };
    getProperties().getOrCreateChildWithName (historyType).setProperty (Id::selectedIndex, 0);
    addInt (historyType, Id::numCommits, 0);

    getProperties().appendChild (jam::Properties { jam::Identifier::toType (Id::reading), { { Id::selectedIndex, 0 }, { Id::commandLines, {} }, { Id::argumentPrefix, {} }, { Id::argumentSuffix, {} }, { Id::path, {} } } });
    getProperties().appendChild (jam::Properties { jam::Identifier::toType (Id::conflict), { { Id::selectedIndex, 0 } } });
    getProperties().appendChild (jam::Properties { jam::Identifier::toType (Id::branches), { { Id::selectedIndex, 0 } } });
    getProperties().appendChild (jam::Properties { jam::Identifier::toType (Id::rebase), { { Id::selectedIndex, 0 } } });
    getProperties().appendChild (jam::Properties { jam::Identifier::toType (Id::allFiles), { { Id::selectedIndex, 0 } } });
    getProperties().appendChild (jam::Properties { jam::Identifier::toType (Id::metadataStub), { { Id::isActive, false }, { Id::badge, {} }, { Id::path, {} }, { Id::fileType, {} }, { Id::sizeInfo, {} } } });
}

void TITModel::resetGit()
{
    const auto& document { *jam::MarkdownDocument::getOrCreate (files::parameters) };
    const auto gitType { jam::Identifier::toType (Id::git) };

    for (auto* row : document.getTableRows (Id::git))
    {
        const jam::Identifier id { document.getTableValue (*row, Id::id) };

        if (id != Id::gitEnvironment)
        {
            if (jam::Identifier { document.getTableValue (*row, Id::type) } == Id::string)
            {
                const auto text { document.getTableValue (*row, Id::defaultValue) };
                storeValue (gitType, id, text.data(), static_cast<int> (text.size()));
            }
            else
                storeValue (gitType, id, document.getTableValue (*row, Id::defaultValue).getIntValue());
        }
    }
}

jam::Properties TITModel::getActiveCommit (const jam::Properties& stateTree)
{
    const auto source { stateTree.getChildWithName (jam::Identifier { jam::PropertyConvert::toString (stateTree.getProperty (Id::source)) }) };

    return source.getChild (jam::PropertyConvert::toInt (source.getProperty (Id::selectedIndex, 0)));
}

jam::Properties TITModel::getActiveFile (const jam::Properties& stateTree)
{
    const auto isAll { jam::PropertyConvert::toBool (stateTree.getProperty (Id::isAllFilesMode, false)) };
    const auto parent { isAll ? stateTree.getChildWithName (jam::Identifier::toType (Id::allFiles))
                              : getActiveCommit (stateTree) };

    return parent.getChild (jam::PropertyConvert::toInt (parent.getProperty (Id::selectedIndex, 0)));
}

void TITModel::setChild (jam::Properties child)
{
    getProperties().removeChild (getProperties().getChildWithName (child.getType()));
    getProperties().appendChild (child);
}
