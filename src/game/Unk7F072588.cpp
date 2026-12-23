// A menu that goes away after a time.
#include <new>
#include "toshi/TMemory.h"
#include "game/GUICommon.h"
#include "game/TUnk7F07237C.h"

TUnk7F072588::~TUnk7F072588()
{
}

void TUnk7F072588::Tick(TFLOAT a_fDeltaTime)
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
    TUnk7F06B4D4::Tick(a_fDeltaTime);
}
