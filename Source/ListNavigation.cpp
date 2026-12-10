#include "ListNavigation.h"

namespace ListNavigation
{
/*____________________________________________________________________________*/

int getRowDelta (const jam::KeyPress& key) noexcept
{
    if (not key.getModifiers().isAnyModifierKeyDown())
    {
        const auto ch { key.getTextCharacter() };
        const auto code { key.getKeyCode() };

        if (ch == Chars::lowerJ or code == jam::KeyPress::downKey) return 1;
        if (ch == Chars::lowerK or code == jam::KeyPress::upKey) return -1;
    }

    return 0;
}

/**______________________________END OF NAMESPACE______________________________*/
}// namespace ListNavigation
