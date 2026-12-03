#include "TITModel.h"

static void addParameters (jam::Model& model, juce::ValueTree& target, const jam::MarkdownDocument& document, const juce::Identifier& tableId)
{
    static const auto parameterConstruction ([]
    {
        jam::Function::Map<juce::Identifier, jam::Function::pointerCapacity, void (jam::Model&, juce::ValueTree&, const jam::MarkdownDocument&, const jam::Document::Element&)> map;

        auto addInt = [] (const juce::Identifier&, jam::Model& owner, juce::ValueTree& rowTarget, const jam::MarkdownDocument& doc, const jam::Document::Element& row)
        {
            owner.createAndAddParameter<jam::Parameter<int>> (rowTarget, juce::Identifier { doc.getTableValue (row, Id::id) }, doc.getTableValue (row, Id::defaultValue).getIntValue());
        };

        map.add (Id::boolean, addInt);
        map.add (Id::choice, addInt);
        map.add (Id::integer, addInt);

        map.add (Id::string, [] (const juce::Identifier&, jam::Model& owner, juce::ValueTree& rowTarget, const jam::MarkdownDocument& doc, const jam::Document::Element& row)
        {
            owner.createAndAddParameter<jam::ParameterText> (rowTarget, juce::Identifier { doc.getTableValue (row, Id::id) }, doc.getTableValue (row, Id::defaultValue), doc.getTableValue (row, Id::max).getIntValue());
        });

        map.add (Id::int64, [] (const juce::Identifier&, jam::Model& owner, juce::ValueTree& rowTarget, const jam::MarkdownDocument& doc, const jam::Document::Element& row)
        {
            owner.createAndAddParameter<jam::Parameter<int64_t>> (rowTarget, juce::Identifier { doc.getTableValue (row, Id::id) }, doc.getTableValue (row, Id::defaultValue).getLargeIntValue());
        });

        return map;
    }());

    for (auto* row : document.getTableRows (tableId))
        parameterConstruction.get (juce::Identifier { document.getTableValue (*row, Id::type) }, model, target, document, *row);
}

TITModel* TITModel::getInstance() noexcept
{
    return jam::SharedInstance<TITModel>::getInstance();
}

TITModel::TITModel()
    : jam::Model (jam::Format::toType (Id::tit))
{
    const auto& document { *jam::MarkdownDocument::getOrCreate (juce::Identifier { files::parameters }) };
    jam::ModelLayout::addParameters (*this, document);

    auto gitRow { getOrCreateChildWithName (jam::Format::toType (Id::git)) };
    addParameters (*this, gitRow, document, Id::git);

    static const jam::SharedInstance<map::Chain> chains { std::in_place };

    for (const auto& [chainKey, chainId] : chains->get())
    {
        juce::ignoreUnused (chainKey);
        auto chainRow { getOrCreateChildWithName (jam::Format::toType (chainId)) };
        addParameters (*this, chainRow, document, Id::chain);
    }

    auto historyRow { getOrCreateChildWithName (jam::Format::toType (Id::history)) };
    historyRow.setProperty (Id::selectedIndex, 0, nullptr);
    createAndAddParameter<jam::Parameter<int>> (historyRow, Id::numCommits, 0);

    state.appendChild (juce::ValueTree { jam::Format::toType (Id::reading), { { Id::selectedIndex, 0 }, { Id::commandLines, {} }, { Id::argumentPrefix, {} }, { Id::argumentSuffix, {} }, { Id::path, {} } } }, nullptr);
    state.appendChild (juce::ValueTree { jam::Format::toType (Id::conflict), { { Id::selectedIndex, 0 } } }, nullptr);
    state.appendChild (juce::ValueTree { jam::Format::toType (Id::branches), { { Id::selectedIndex, 0 } } }, nullptr);
    state.appendChild (juce::ValueTree { jam::Format::toType (Id::rebase), { { Id::selectedIndex, 0 } } }, nullptr);
    state.appendChild (juce::ValueTree { jam::Format::toType (Id::allFiles), { { Id::selectedIndex, 0 } } }, nullptr);
    state.appendChild (juce::ValueTree { jam::Format::toType (Id::metadataStub), { { Id::isActive, false }, { Id::badge, {} }, { Id::path, {} }, { Id::fileType, {} }, { Id::sizeInfo, {} } } }, nullptr);
}

void TITModel::resetGit()
{
    const auto& document { *jam::MarkdownDocument::getOrCreate (juce::Identifier { files::parameters }) };
    const auto gitType { jam::Format::toType (Id::git) };

    for (auto* row : document.getTableRows (Id::git))
    {
        const juce::Identifier id { document.getTableValue (*row, Id::id) };

        if (id != Id::gitEnvironment)
        {
            if (juce::Identifier { document.getTableValue (*row, Id::type) } == Id::string)
                storeValue (gitType, id, "", 0);
            else
                storeValue (gitType, id, document.getTableValue (*row, Id::defaultValue).getIntValue());
        }
    }
}

juce::ValueTree TITModel::getActiveCommit (const juce::ValueTree& stateTree)
{
    const auto source { stateTree.getChildWithName (juce::Identifier { stateTree.getProperty (Id::source).toString() }) };

    return source.getChild (static_cast<int> (source.getProperty (Id::selectedIndex, 0)));
}

juce::ValueTree TITModel::getActiveFile (const juce::ValueTree& stateTree)
{
    const auto isAll { static_cast<bool> (stateTree.getProperty (Id::isAllFilesMode, false)) };
    const auto parent { isAll ? stateTree.getChildWithName (jam::Format::toType (Id::allFiles))
                              : getActiveCommit (stateTree) };

    return parent.getChild (static_cast<int> (parent.getProperty (Id::selectedIndex, 0)));
}

void TITModel::setChild (juce::ValueTree child)
{
    state.removeChild (state.getChildWithName (child.getType()), nullptr);
    state.appendChild (child, nullptr);
}
