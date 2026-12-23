// Seeded unit game/Unk7F090A98.cpp (remaining functions are still original bytes).

#include <new>
#include "game/AModelFactory.h"
#include "toshi/TMemory.h"

extern const TFLOAT lbl_80054C28[];
extern const TFLOAT lbl_80054C2C[];
TFLOAT lbl_80136250 = lbl_80054C28[0] * lbl_80054C2C[0];


struct TUnk7F090A98Base {
    TUINT32 m_uiUnk00;
    AModelInstance *m_pUnk04;
    TUINT8 m_aUnk08[0x18];
};

class TUnk7F090A98 : public TUnk7F090A98Base {
public:
    virtual ~TUnk7F090A98();
};

TUnk7F090A98::~TUnk7F090A98()
{
    if (m_pUnk04)
        AModelFactory::ms_pSingleton->DestroyInstance(m_pUnk04);
}
