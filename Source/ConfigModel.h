/**
 * @file ConfigModel.h
 * @brief User configuration, keybinding, and theme overlay model.
 */

#pragma once
#include <JuceHeader.h>
#include "TITModel.h"

/** @brief Loads and validates `~/.config/tit/settings.md` and `~/.config/tit/theme.md`, overlaying disk values onto embedded defaults and syncing them onto `TITModel`. */
class ConfigModel : public jam::Model
{
public:
    /**
     * @brief Constructs the configuration model bound to a specific application instance.
     * @param modelToUse Reference to the parent application model
     */
    explicit ConfigModel (TITModel& modelToUse);
    /** @brief Destroys the configuration model instance. */
    ~ConfigModel() override = default;

    /**
     * @brief Returns the active `ConfigModel` shared instance, or `nullptr` if none exists.
     * @return Active `ConfigModel` pointer, or `nullptr`.
     */
    static ConfigModel* getInstance() noexcept;
    /**
     * @brief Resolves a config file path relative to the user home directory.
     * @param fileName Name of the configuration file to resolve
     * @return Full path to the configuration file
     */
    static juce::File getConfigFile (const juce::String& fileName);

    /**
     * @brief Retrieves a stored preference value by identifier.
     * @param key Identifier of the preference to retrieve
     * @return The value of the preference as a JUCE var object
     */
    juce::var getPreference (const juce::Identifier& key) const;
    /**
     * @brief Writes preference @p key to `~/.config/tit/settings.md` and reloads from disk.
     * @param key  Identifier of the preference to update.
     * @param text String value to write for @p key.
     */
    void setPreference (const juce::Identifier& key, const juce::String& text);
    /** @brief Initializes the configuration model from disk paths. */
    void loadFromPath();

private:
    static std::pair<juce::ValueTree, juce::String> getOrCreateConfigTree (const juce::File& file,
                                                                           const jam::ConfigDocument& defaultDocument,
                                                                           const std::function<juce::String()>& getDefaultText,
                                                                           const std::function<juce::ValueTree (const jam::ConfigDocument&)>& getTree,
                                                                           juce::ValueTree defaultTree);
    static juce::ValueTree getUserTree (const jam::ConfigDocument& document);
    static juce::ValueTree getStyleTree (const jam::ConfigDocument& document);
    static juce::ValueTree getDefaultStyleTree();
    static const juce::String& getOrCreateDefaultThemeText();

    TITModel& appModel;

    //==============================================================================
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (ConfigModel)
};
