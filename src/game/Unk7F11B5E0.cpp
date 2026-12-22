// Registers class APropCatapult.
// Partly decompiled: some class layouts may still be placeholders of the right size.
#include <new>
#include "toshi/TObject.h"
#include "game/APropCatapult.h"
#include "game/AProp.h"
#include "toshi/TTRB.h"
#include "toshi/TVector4.h"

struct APropCatapultFloatData {
    TUINT8 m_aUnk00[0x4];
    TFLOAT m_fUnk04;
    TUINT8 m_aUnk08[0x4];
    TFLOAT m_fUnk0C;
    TUINT8 m_aUnk10[0x4];
    TFLOAT m_fUnk14;
    TUINT8 m_aUnk18[0x18];
    TFLOAT m_fUnk30;
    TFLOAT m_fUnk34;
    TFLOAT m_fUnk38;
    TUINT8 m_aUnk3C[0x8];
    TFLOAT m_fUnk44;
    TFLOAT m_fUnk48;
    TFLOAT m_fUnk4C;
};

struct APropCatapultHolder {
    TUINT8 m_aUnk00[0x14];
    APropCatapultFloatData *m_pUnk14;
};

class AShakerComponentData {
public:
    TUINT8 m_aUnk00[0xc];
    TINT m_iUnk0C;
    TUINT8 m_aUnk10[0x2c];
    TINT m_iUnk3C;

    void Unk7F11C1F4();
};

TClass *APropCatapult::GetClass() const { return &ms_oClass; }
TObject *APropCatapult::CreateTObject() { return (TObject *)new APropCatapult(); }
TObject *APropCatapult::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropCatapult(); }
void APropCatapult::InitialiseClass() {}
void APropCatapult::DeinitialiseClass() {}
TClass APropCatapult::ms_oClass("APropCatapult", &AProp::ms_oClass, APropCatapult::CreateTObject, APropCatapult::CreateTObjectInPlace,
                       APropCatapult::InitialiseClass, APropCatapult::DeinitialiseClass, 0x10000,
                       sizeof(APropCatapult), 16);

extern TTRB *lbl_80136978 __asm__("lbl_80136978");
extern void *lbl_8013697C __asm__("lbl_8013697C");
extern TTRB *lbl_80136980 __asm__("lbl_80136980");
extern void *lbl_80136984 __asm__("lbl_80136984");

class TUnk7F11B7A8 {
public:
    void Unk7F11B7A8() __asm__("fn_7F11B7A8");

    TUINT8 m_aUnk00[0xC];
    TINT m_iUnk0C;
    void *m_pUnk10;
    TUINT8 m_aUnk14[0x40 - 0x14];
    TFLOAT m_fUnk40;
};

class TUnk7F11C494 {
public:
    TINT Unk7F11C494(const TVector4 &a_rcDirection) __asm__("fn_7F11C494");
};

void fn_7F11B76C() __asm__("fn_7F11B76C");
void fn_7F11C1B8() __asm__("fn_7F11C1B8");

void fn_7F11B76C()
{
    delete lbl_80136978;
    lbl_80136978 = TNULL;
    lbl_8013697C = TNULL;
}

void TUnk7F11B7A8::Unk7F11B7A8()
{
    m_iUnk0C = 0;
    m_fUnk40 = 0.0f;
    m_pUnk10 = TNULL;
}

void fn_7F11C1B8()
{
    delete lbl_80136980;
    lbl_80136980 = TNULL;
    lbl_80136984 = TNULL;
}

// Which axis the direction is closest to: 0 +X, 1 -X, 2 -Z, 3 +Z.
TINT TUnk7F11C494::Unk7F11C494(const TVector4 &a_rcDirection)
{
    TINT iAxis = 0;
    TFLOAT fBest = TVector4::DotProduct4(a_rcDirection, TVector4::VEC_POSX);
    TFLOAT fDot = TVector4::DotProduct4(a_rcDirection, TVector4::VEC_NEGX);
    if (!(fDot <= fBest)) {
        fBest = fDot;
        iAxis = 1;
    }
    fDot = TVector4::DotProduct4(a_rcDirection, TVector4::VEC_NEGZ);
    if (!(fDot <= fBest)) {
        fBest = fDot;
        iAxis = 2;
    }
    fDot = TVector4::DotProduct4(a_rcDirection, TVector4::VEC_POSZ);
    if (!(fDot <= fBest))
        iAxis = 3;
    return iAxis;
}

void AShakerComponentData::Unk7F11C1F4()
{
    m_iUnk0C = -1;
    m_iUnk3C = -1;
}

TBOOL APropCatapult::Unk7F11E844() { return TTRUE; }
TFLOAT APropCatapult::Unk7F11E84C() { return m_pUnk78->m_pUnk14->m_fUnk04; }
TFLOAT APropCatapult::Unk7F11E85C() { return m_pUnk78->m_pUnk14->m_fUnk0C; }
TFLOAT APropCatapult::Unk7F11E86C() { return m_pUnk78->m_pUnk14->m_fUnk14; }
TFLOAT APropCatapult::Unk7F11E87C() { return m_pUnk78->m_pUnk14->m_fUnk48; }
TFLOAT APropCatapult::Unk7F11E88C() { return m_pUnk78->m_pUnk14->m_fUnk44; }
TFLOAT APropCatapult::Unk7F11E89C() { return m_pUnk78->m_pUnk14->m_fUnk4C; }
TFLOAT APropCatapult::Unk7F11E8AC() { return m_pUnk78->m_pUnk14->m_fUnk30; }
const TCHAR *APropCatapult::Unk7F11E8DC() { return "ALL_coconuke.trb"; }
