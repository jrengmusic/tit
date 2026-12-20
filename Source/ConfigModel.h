/**
 * @file ConfigModel.h
 * @brief User configuration, keybinding, and theme overlay model.
 */

#pragma once
#include <jam.h>
#include "TITModel.h"

/** @brief Loads and validates `~/.config/tit/settings.md` and `~/.config/tit/theme.md`, overlaying disk values onto embedded defaults and syncing them onto `TITModel`. */
class ConfigModel : public jam::Properties
{
public:
    /**
     * @brief Constructs the configuration model bound to a specific application instance.
     * @param modelToUse Reference to the parent application model
     */
    explicit ConfigModel (TITModel& modelToUse);
    /** @brief Destroys the configuration model instance. */
    ~ConfigModel() = default;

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
    static jam::File getConfigFile (const jam::String& fileName);

    /**
     * @brief Retrieves a stored preference value by identifier.
     * @param key Identifier of the preference to retrieve
     * @return The value of the preference as a `jam::PropertyValue`
     */
    jam::PropertyValue getPreference (const jam::Identifier& key) const;

    /**
     * @brief Writes one preference value to the settings file on disk.
     * @param key  The preference key.
     * @param text The new value text.
     */
    void setPreference (const jam::Identifier& key, const jam::String& text);
    /** @brief Initializes the configuration model from disk paths. */
    void loadFromPath();

private:
    static std::pair<jam::Properties, jam::String> getOrCreateConfigTree (const jam::File& file,
                                                                          const jam::ConfigDocument& defaultDocument,
                                                                          const jam::FixedSizeFunction<jam::Function::pointerCapacity, jam::String()>& getDefaultText,
                                                                          const jam::FixedSizeFunction<jam::Function::pointerCapacity, jam::Properties (const jam::ConfigDocument&)>& getTree,
                                                                          jam::Properties defaultTree);
    static jam::Properties getUserTree (const jam::ConfigDocument& document);
    static jam::Properties getStyleTree (const jam::ConfigDocument& document);
    static jam::Properties getDefaultStyleTree();
    static const jam::String& getOrCreateDefaultThemeText();

    TITModel& appModel;

    //==============================================================================
    JAM_DECLARE_NON_COPYABLE (ConfigModel)
};
