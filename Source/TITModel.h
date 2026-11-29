#pragma once
#include <JuceHeader.h>
#include "generated/Generated.h"

class TITModel : public jam::Model
{
public:
    TITModel();
    ~TITModel() override = default;

    static TITModel* getInstance() noexcept { return jam::SharedInstance<TITModel>::getInstance(); }

    static const std::array<std::pair<juce::Identifier, int>, 15>& getDefaultGitValues();
    static const std::array<juce::Identifier, 11>& getGitTexts();
    static juce::ValueTree getDefaultPreferences();
    static juce::File getConfigFile (const juce::String& fileName);
    static juce::StringArray getThemeNames();

    juce::var getPreference (const juce::Identifier& key) const;
    void setPreference (const juce::Identifier& key, const juce::String& text);
    void setInterval (int delta);
    void loadFromPath();

private:
    void setChild (juce::ValueTree child);

    static std::pair<juce::ValueTree, juce::String> getOrCreateConfigTree (const juce::File& file,
                                                                           const jam::ConfigDocument& defaultDocument,
                                                                           const std::function<juce::String()>& getDefaultText,
                                                                           const std::function<juce::ValueTree (const jam::ConfigDocument&)>& getTree,
                                                                           juce::ValueTree defaultTree);
    static juce::ValueTree getConfigTable (const jam::ConfigDocument& document, const juce::Identifier& tableId);
    static juce::ValueTree getKeysTree (const jam::ConfigDocument& document);
    static juce::ValueTree getStyleTree (const jam::ConfigDocument& document);
    static juce::ValueTree getDefaultStyleTree();
    static const juce::String& getOrCreateDefaultThemeText();

    //==============================================================================
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (TITModel)
};