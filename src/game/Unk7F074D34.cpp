// Seeded unit game/Unk7F074D34.cpp (remaining functions are still original bytes).

#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/Defines.h"
#include "toshi/TMemory.h"
#include "toshi/TTRB.h"
#include "toshi/TString8.h"

class TUnk7F074D34 {
public:
    void Unk7F076030(TUINT32 a_uiVal) __asm__("fn_7F076030");
    TUINT8 m_aPad[0x14];
    TUINT32 m_uiUnk14;
};

void TUnk7F074D34::Unk7F076030(TUINT32 a_uiVal) { m_uiUnk14 = a_uiVal; }

extern const TCHAR lbl_80053014[] __asm__("lbl_80053014");
extern const TCHAR lbl_80053034[] __asm__("lbl_80053034");

struct TUnk7F074D34Data {
    void Unk7F07641C() __asm__("fn_7F07641C");

    TUINT8 m_aUnk00[0x4EC];
    TTRB *m_pTRB;
    void *m_pSymbol;
};

void TUnk7F074D34Data::Unk7F07641C()
{
    TString8 oPath(lbl_80053014);
    TString8 *pPath = &oPath;
    m_pTRB = new TTRB();
    if (m_pTRB->Load(pPath->m_pBuffer, 0) != 0)
        return;
    m_pSymbol = m_pTRB->GetSymbolAddress(lbl_80053034);
}
