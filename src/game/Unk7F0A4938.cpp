// Seeded unit game/Unk7F0A4938.cpp (remaining functions are still original bytes).

#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/Defines.h"

class TUnk7F0A4938Ctx {
public:
    TUINT8 m_aPad[0x50];
    TUINT32 m_uiUnk50;
};

class TUnk7F0A4938Render {
public:
    TUnk7F0A4938Ctx *GetContext() __asm__("GetCurrentContext__16TRenderInterface");
    static TUnk7F0A4938Render *ms_pSingleton __asm__("lbl_80136944");
};

class TUnk7F0A4938 {
public:
    static TUINT32 *Unk7F0A72AC() __asm__("fn_7F0A72AC");
};

TUINT32 *TUnk7F0A4938::Unk7F0A72AC()
{
    return &TUnk7F0A4938Render::ms_pSingleton->GetContext()->m_uiUnk50;
}
