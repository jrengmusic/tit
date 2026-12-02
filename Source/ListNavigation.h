/**
 * @file ListNavigation.h
 * @brief Shared keyboard row-navigation helper for list and tree panes.
 */

#pragma once
#include <JuceHeader.h>

/**
 * @namespace ListNavigation
 * @brief Translates unmodified Vim and arrow row-movement keys into signed row deltas.
 */
namespace ListNavigation
{
/*____________________________________________________________________________*/

/**
 * @brief Returns `+1` for `j`/Down, `-1` for `k`/Up, or `0` for all other keys.
 * @param key  Keyboard event delivered to a list or tree pane.
 * @return Signed row step (`-1`, `0`, or `+1`).
 */
int getRowDelta (const juce::KeyPress& key) noexcept;

/**______________________________END OF NAMESPACE______________________________*/
}// namespace ListNavigation
