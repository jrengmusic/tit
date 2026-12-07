#include "TITModel.h"

static void addParameters (jam::Model& model, juce::ValueTree& target, const jam::MarkdownDocument& document, const jam::Identifier& tableId)
{
    static const auto parameterConstruction ([]
    {
        jam::Function::Map<jam::Identifier, jam::Function::pointerCapacity, void (jam::Model&, juce::ValueTree&, const jam::MarkdownDocument&, const jam::Document::Element&)> map;

        auto addInt = [] (const jam::Identifier&, jam::Model& owner, juce::ValueTree& rowTarget, const jam::MarkdownDocument& doc, const jam::Document::Element& row)
        {
            owner.createAndAddParameter<jam::Parameter<int>> (rowTarget, jam::Identifier { doc.getTableValue (row, Id::id) }, doc.getTableValue (row, Id::defaultValue).getIntValue());
        };

        map.add (Id::boolean, addInt);
        map.add (Id::choice, addInt);
        map.add (Id::integer, addInt);

        map.add (Id::string, [] (const jam::Identifier&, jam::Model& owner, juce::ValueTree& rowTarget, const jam::MarkdownDocument& doc, const jam::Document::Element& row)
        {
            owner.createAndAddParameter<jam::ParameterText> (rowTarget, jam::Identifier { doc.getTableValue (row, Id::id) }, doc.getTableValue (row, Id::defaultValue), doc.getTableValue (row, Id::max).getIntValue());
        });

        map.add (Id::int64, [] (const jam::Identifier&, jam::Model& owner, juce::ValueTree& rowTarget, const jam::MarkdownDocument& doc, const jam::Document::Element& row)
        {
            owner.createAndAddParameter<jam::Parameter<int64_t>> (rowTarget, jam::Identifier { doc.getTableValue (row, Id::id) }, doc.getTableValue (row, Id::defaultValue).getLargeIntValue());
        });

        return map;
    }());

    for (auto* row : document.getTableRows (tableId))
        parameterConstruction.get (jam::Identifier { document.getTableValue (*row, Id::type) }, model, target, document, *row);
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

    auto gitRow { getOrCreateChildWithName (jam::Identifier::toType (Id::git)) };
    addParameters (*this, gitRow, document, Id::git);

    static const jam::SharedInstance<map::Chain> chains { std::in_place };

    for (const auto& [chainKey, chainId] : chains->get())
    {
        juce::ignoreUnused (chainKey);
        auto chainRow { getOrCreateChildWithName (jam::Identifier::toType (chainId)) };
        addParameters (*this, chainRow, document, Id::chain);
    }

    auto historyRow { getOrCreateChildWithName (jam::Identifier::toType (Id::history)) };
    historyRow.setProperty (Id::selectedIndex.toJuceIdentifier(), 0, nullptr);
    createAndAddParameter<jam::Parameter<int>> (historyRow, Id::numCommits, 0);

    state.appendChild (juce::ValueTree { jam::Identifier::toType (Id::reading).toJuceIdentifier(), { { Id::selectedIndex.toJuceIdentifier(), 0 }, { Id::commandLines.toJuceIdentifier(), {} }, { Id::argumentPrefix.toJuceIdentifier(), {} }, { Id::argumentSuffix.toJuceIdentifier(), {} }, { Id::path.toJuceIdentifier(), {} } } }, nullptr);
    state.appendChild (juce::ValueTree { jam::Identifier::toType (Id::conflict).toJuceIdentifier(), { { Id::selectedIndex.toJuceIdentifier(), 0 } } }, nullptr);
    state.appendChild (juce::ValueTree { jam::Identifier::toType (Id::branches).toJuceIdentifier(), { { Id::selectedIndex.toJuceIdentifier(), 0 } } }, nullptr);
    state.appendChild (juce::ValueTree { jam::Identifier::toType (Id::rebase).toJuceIdentifier(), { { Id::selectedIndex.toJuceIdentifier(), 0 } } }, nullptr);
    state.appendChild (juce::ValueTree { jam::Identifier::toType (Id::allFiles).toJuceIdentifier(), { { Id::selectedIndex.toJuceIdentifier(), 0 } } }, nullptr);
    state.appendChild (juce::ValueTree { jam::Identifier::toType (Id::metadataStub).toJuceIdentifier(), { { Id::isActive.toJuceIdentifier(), false }, { Id::badge.toJuceIdentifier(), {} }, { Id::path.toJuceIdentifier(), {} }, { Id::fileType.toJuceIdentifier(), {} }, { Id::sizeInfo.toJuceIdentifier(), {} } } }, nullptr);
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

juce::ValueTree TITModel::getActiveCommit (const juce::ValueTree& stateTree)
{
    const auto source { stateTree.getChildWithName (juce::Identifier { stateTree.getProperty (Id::source.toJuceIdentifier()).toString() }) };

    return source.getChild (static_cast<int> (source.getProperty (Id::selectedIndex.toJuceIdentifier(), 0)));
}

juce::ValueTree TITModel::getActiveFile (const juce::ValueTree& stateTree)
{
    const auto isAll { static_cast<bool> (stateTree.getProperty (Id::isAllFilesMode.toJuceIdentifier(), false)) };
    const auto parent { isAll ? stateTree.getChildWithName (jam::Identifier::toType (Id::allFiles).toJuceIdentifier())
                              : getActiveCommit (stateTree) };

    return parent.getChild (static_cast<int> (parent.getProperty (Id::selectedIndex.toJuceIdentifier(), 0)));
}

void TITModel::setChild (juce::ValueTree child)
{
    state.removeChild (state.getChildWithName (child.getType()), nullptr);
    state.appendChild (child, nullptr);
}
