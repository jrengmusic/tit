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
    static juce::File getConfigFile (const jam::String& fileName);

    /**
     * @brief Retrieves a stored preference value by identifier.
     * @param key Identifier of the preference to retrieve
     * @return The value of the preference as a JUCE var object
     */
    juce::var getPreference (const jam::Identifier& key) const;

    /**
     * @brief Writes one preference value to the settings file on disk.
     * @param key  The preference key.
     * @param text The new value text.
     */
    void setPreference (const jam::Identifier& key, const jam::String& text);
    /** @brief Initializes the configuration model from disk paths. */
    void loadFromPath();

private:
    static std::pair<juce::ValueTree, jam::String> getOrCreateConfigTree (const juce::File& file,
                                                                          const jam::ConfigDocument& defaultDocument,
                                                                          const std::function<jam::String()>& getDefaultText,
                                                                          const std::function<juce::ValueTree (const jam::ConfigDocument&)>& getTree,
                                                                          juce::ValueTree defaultTree);
    static juce::ValueTree getUserTree (const jam::ConfigDocument& document);
    static juce::ValueTree getStyleTree (const jam::ConfigDocument& document);
    static juce::ValueTree getDefaultStyleTree();
    static const jam::String& getOrCreateDefaultThemeText();

    TITModel& appModel;

    //==============================================================================
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (ConfigModel)
};
