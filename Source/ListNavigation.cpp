#include "ListNavigation.h"

namespace ListNavigation
{
/*____________________________________________________________________________*/

int getRowDelta (const juce::KeyPress& key) noexcept
{
    if (not key.getModifiers().isAnyModifierKeyDown())
    {
        const auto ch { key.getTextCharacter() };
        const auto code { key.getKeyCode() };

        if (ch == Chars::lowerJ or code == juce::KeyPress::downKey) return 1;
        if (ch == Chars::lowerK or code == juce::KeyPress::upKey) return -1;
    }

    return 0;
}

/**______________________________END OF NAMESPACE______________________________*/
}// namespace ListNavigation
