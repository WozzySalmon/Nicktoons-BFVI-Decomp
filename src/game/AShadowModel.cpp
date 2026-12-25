// Unit 0x7F090A98-0x7F090B58: a shadow: only its destructor and an angle are
// left of it.
#pragma implementation "AShadowGroundFunctor.h"

#include <new>
#include "game/AModelFactory.h"
#include "toshi/TMemory.h"

struct AShadowModelBase {
    TUINT32 m_uiUnused00;
    AModelInstance *m_pModelInstance;
    TUINT8 m_aUnk08[0x18];
};

class AShadowModel : public AShadowModelBase {
public:
    virtual ~AShadowModel();
};

// After the class: the original has their tables in this order.
#include "game/AShadowGroundFunctor.h"

static inline TFLOAT DegToRad(TFLOAT a_fDegrees)
{
    return a_fDegrees * 0.017453294f;
}

// As in game/AProjectileSavageCabbage.cpp; nothing that is left uses it.
static const TFLOAT s_fMaxSlope = DegToRad(50.0f);

// Left out by the original linker; only their constants are left.
static TSTRIPPED void Unk7F090A98_Stripped1(TFLOAT *a_pOut) { a_pOut[0] = 6.0f; a_pOut[1] = -1.0f; a_pOut[2] = 0.1f; }
static TSTRIPPED void Unk7F090A98_Stripped2(TFLOAT *a_pOut) { a_pOut[0] = 0.1f; a_pOut[1] = -0.1f; a_pOut[2] = -1.0f; }

AShadowModel::~AShadowModel()
{
    if (m_pModelInstance)
        AModelFactory::ms_pSingleton->DestroyInstance(m_pModelInstance);
}
