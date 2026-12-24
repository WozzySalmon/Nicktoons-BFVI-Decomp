// A menu that goes away after a time.
#include <new>
#include "toshi/TMemory.h"
#include "game/GUICommon.h"
#include "game/AGUIMessageMenu.h"

AGUITimedMenu::~AGUITimedMenu()
{
}

void AGUITimedMenu::Tick(TFLOAT a_fDeltaTime)
{
    m_fTimeLeft -= a_fDeltaTime;
    if (m_fTimeLeft <= 0.0f) {
        if (IsVisible() == TTRUE) {
            SetVisible(TFALSE);
            SetEnabled(TFALSE);
        }
    } else {
        if (!IsVisible())
            SetVisible(TTRUE);
    }
    AGUIMenu::Tick(a_fDeltaTime);
}
