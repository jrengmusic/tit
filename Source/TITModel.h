/**
 * @file TITModel.h
 * @brief Application state model, user preference persistence, and theme overlay loader.
 */

#pragma once
#include <JuceHeader.h>
#include "generated/Generated.h"

/**
 * @class TITModel
 * @brief Single source of truth `juce::ValueTree` (`TIT`) for git state, preferences, key bindings, and theme styles.
 *
 * Loads parameter schemas from `Source/parameters.md`, validates `~/.config/tit/settings.md`
 * and `~/.config/tit/theme.md` on disk with per-property fallback to embedded defaults,
 * and exposes atomic parameter storage for background processors.
 */
class TITModel : public jam::Model
{
public:
    /** @brief Constructs the model and registers all parameters from `Source/parameters.md`. */
    TITModel();

    /** @brief Default destructor. */
    ~TITModel() override = default;
    /**
     * @brief Returns the active `TITModel` shared instance, or `nullptr` if none exists.
     * @return Active `TITModel` pointer, or `nullptr`.
     */
    static TITModel* getInstance() noexcept;

    /**
     * @brief Returns the default integer git state parameter pairs.
     * @return Fixed array of `(identifier, defaultValue)` pairs.
     */
    static const std::array<std::pair<juce::Identifier, int>, 15>& getDefaultGitValues();

    /**
     * @brief Returns the list of text parameter identifiers under the `Id::git` subtree.
     * @return Fixed array of text parameter identifiers.
     */
    static const std::array<juce::Identifier, 11>& getGitTexts();

    /**
     * @brief Builds a default `Id::preferences` `ValueTree` from embedded `Source/settings.md`.
     * @return Default preferences `ValueTree`.
     */
    static juce::ValueTree getDefaultPreferences();

    /**
     * @brief Converts a space-separated key name (for example `"reset discard changes"`) to an `UPPER_SNAKE` `juce::Identifier`.
     * @param name  Key name from `settings.md` or `menu.md`.
     * @return Normalized `juce::Identifier`.
     */
    static juce::Identifier toKeyType (std::string_view name);

    /**
     * @brief Returns the currently selected commit `ValueTree` from the active History source.
     * @param state  Root `TITModel::state` tree.
     * @return Selected commit `ValueTree`, or invalid tree if none.
     */
    static juce::ValueTree getActiveCommit (const juce::ValueTree& state);

    /**
     * @brief Returns the currently selected file `ValueTree` from the active commit or `allFiles` tree.
     * @param state  Root `TITModel::state` tree.
     * @return Selected file `ValueTree`, or invalid tree if none.
     */
    static juce::ValueTree getActiveFile (const juce::ValueTree& state);
    /**
     * @brief Resolves @p fileName inside `~/.config/tit/` (or returns the directory when empty).
     * @param fileName  Relative filename inside the TIT config directory.
     * @return The resolved `juce::File`.
     */
    static juce::File getConfigFile (const juce::String& fileName);

    /**
     * @brief Reads the current value of preference @p key.
     * @param key  Preference identifier (`Id::autoUpdate`, `Id::updateInterval`, `Id::historyCount`).
     * @return The stored preference value.
     */
    juce::var getPreference (const juce::Identifier& key) const;

    /**
     * @brief Writes preference @p key to `~/.config/tit/settings.md` and reloads the model.
     * @param key   Preference identifier to update.
     * @param text  Serialized value to write.
     */
    void setPreference (const juce::Identifier& key, const juce::String& text);

    /**
     * @brief Adjusts `Id::updateInterval` by @p delta minutes, clamped to `[1, 60]`.
     * @param delta  Signed minute offset to apply.
     */
    void setInterval (int delta);

    /**
     * @brief Replaces any existing child of `state` matching @p child's type and appends @p child.
     * @param child  Replacement `ValueTree` child.
     */
    void setChild (juce::ValueTree child);

    /** @brief Loads and validates `~/.config/tit/settings.md` and `~/.config/tit/theme.md` into `state`. */
    void loadFromPath();

private:
    /** @brief Reads and validates @p file against @p defaultDocument, creating it from @p getDefaultText if missing. */
    static std::pair<juce::ValueTree, juce::String> getOrCreateConfigTree (const juce::File& file,
                                                                           const jam::ConfigDocument& defaultDocument,
                                                                           const std::function<juce::String()>& getDefaultText,
                                                                           const std::function<juce::ValueTree (const jam::ConfigDocument&)>& getTree,
                                                                           juce::ValueTree defaultTree);

    /** @brief Extracts table @p tableId from @p document as a `ValueTree`. */
    static juce::ValueTree getConfigTable (const jam::ConfigDocument& document, const juce::Identifier& tableId);

    /** @brief Builds the `Id::keys` `ValueTree` by overlaying @p document onto embedded defaults. */
    static juce::ValueTree getKeysTree (const jam::ConfigDocument& document);

    /** @brief Builds the `Id::config` style `ValueTree` by overlaying @p document onto `Source/style.css` defaults. */
    static juce::ValueTree getStyleTree (const jam::ConfigDocument& document);

    /** @brief Parses embedded `Source/style.css` into the baseline style `ValueTree`. */
    static juce::ValueTree getDefaultStyleTree();

    /** @brief Returns the cached default `theme.md` text generated from embedded `Source/style.css`. */
    static const juce::String& getOrCreateDefaultThemeText();
    //==============================================================================
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (TITModel)
};