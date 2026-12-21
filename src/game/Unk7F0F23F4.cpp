// Stub written by tools/gen_class_stubs.py: only the registration of
// class ASavageCabbage: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"
#include "toshi/TVector4.h"
#include "toshi/TMatrix44.h"

class ABaseEntity {
public:
    static TClass ms_oClass;
};

class TUnk7F0F0AC {
public:
    TUINT8 m_aUnk[0xC];
    void *m_pUnk0C;
};

class TUnk7F0F2C0 {
public:
    TUINT8 m_aUnk[0x10];
    TVector4 m_vUnk10;
    TUINT8 m_aUnk20[0x6C];
    TINT m_iUnk8C;
};

class ASavageCabbageTentacle {
public:
    TUINT8 m_aUnk[0xC];
    TINT16 m_iUnk0C;
};

class ASavageCabbage {
    TDECLARE_CLASS();

public:
    ASavageCabbage() __asm__("fn_7F0F2464");

    void Unk7F0F3538();
    TINT Unk7F0F35A0();
    void Unk7F0F369C();
    void Unk7F0F5354(TINT a_iUnk);
    void Unk7F0F6408(const TVector4 &a_rcVec);
    void Unk7F0F7388();
    TUnk7F0F2C0 *Unk7F0F751C();
    void *Unk7F0F7524();
    TBOOL Unk7F0F752C();

    TUINT8 m_aUnk00[0x40];
    TVector4 m_vUnk40;
    TUINT8 m_aUnk50[0x4];
    TFLOAT m_fUnk54;
    TUINT8 m_aUnk58[0x10];
    TFLOAT m_fUnk68;
    TUINT8 m_aUnk6C[0x40];
    TUnk7F0F0AC *m_pUnkAC;
    TUINT8 m_aUnk0B0[0x210];
    TUnk7F0F2C0 *m_pUnk2C0;
    TUINT8 m_aUnk2C4[0x14];
    ASavageCabbageTentacle *m_apTentacle[3];
    ASavageCabbageTentacle *m_apTentacle2[3];
    void *m_aLocator[3];
    void *m_pUnk2FC;
    TUINT8 m_aUnk300[0x2CC];
};

void Unk7F0C2090(void *a_pThis, TINT a_iUnk) __asm__("fn_7F0C2090");
void Unk7F0C2284(void *a_pThis, TVector4 a_v) __asm__("fn_7F0C2284");
void Unk7F026A38(void *a_pUnk, void *a_pLocator, TMatrix44 *a_pOut) __asm__("fn_7F026A38");
void Unk7F16CFA4(TMatrix44 *a_pMatrix, TFLOAT a_fValue) __asm__("Unk7F2932B8__9TMatrix44f");
void Unk7F0F7E6C(void *a_pTentacle) __asm__("fn_7F0F7E6C");
void Unk7F0F91A8(void *a_pTentacle, const TMatrix44 &a_rcMatrix) __asm__("Unk7F0F91A8__22ASavageCabbageTentacle");
TFLOAT Unk7F1724A4(const TVector4 &a_rcVec) __asm__("Magnitude__C8TVector4");
extern const TFLOAT lbl_80136CAC __asm__("lbl_80136CAC");

TClass *ASavageCabbage::GetClass() const { return &ms_oClass; }
TObject *ASavageCabbage::CreateTObject() { return (TObject *)new ASavageCabbage(); }
TObject *ASavageCabbage::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ASavageCabbage(); }
void ASavageCabbage::InitialiseClass() {}
void ASavageCabbage::DeinitialiseClass() {}
TClass ASavageCabbage::ms_oClass("ASavageCabbage", &ABaseEntity::ms_oClass, ASavageCabbage::CreateTObject, ASavageCabbage::CreateTObjectInPlace,
                       ASavageCabbage::InitialiseClass, ASavageCabbage::DeinitialiseClass, 0x10000,
                       sizeof(ASavageCabbage), 16);

TVector4 lbl_800CDBF0[3] = {
    TVector4(5.0f, 5.0f, 5.0f),
    TVector4(5.0f, 5.0f, 5.0f),
    TVector4(5.0f, 5.0f, 5.0f),
};

TVector4 lbl_800CDC20[4] = {
    TVector4(-5.3f, -0.2f, -19.0f),
    TVector4(-12.0f, -0.2f, -16.5f),
    TVector4(12.0f, -0.2f, -16.5f),
    TVector4(4.45f, -0.2f, -19.0f),
};

TVector4 lbl_800CDC60(0.0f, -4.6f, -2.6f);

void ASavageCabbage::Unk7F0F3538()
{
    for (int i = 0; i < 3; i++) {
        TMatrix44 mat;
        Unk7F026A38(m_pUnkAC->m_pUnk0C, m_aLocator[i], &mat);
        Unk7F16CFA4(&mat, lbl_80136CAC);
        Unk7F0F91A8(m_apTentacle2[i], mat);
    }
}

TINT ASavageCabbage::Unk7F0F35A0()
{
    TINT iCount = 0;
    for (int i = 0; i < 3; i++) {
        if (m_apTentacle2[i]->m_iUnk0C == 4)
            iCount++;
    }
    return iCount;
}

void ASavageCabbage::Unk7F0F369C()
{
    Unk7F0C2090(this, 2);
    for (int i = 0; i < 3; i++)
        Unk7F0F7E6C(m_apTentacle[i]);
}

void ASavageCabbage::Unk7F0F5354(TINT a_iUnk)
{
    if (a_iUnk == 0)
        return;
    if (a_iUnk != 0x11)
        return;
    m_pUnk2C0->m_iUnk8C = -0xB1;
}

void ASavageCabbage::Unk7F0F6408(const TVector4 &a_rcVec)
{
    Unk7F0C2284(this, a_rcVec);
    m_fUnk68 = Unk7F1724A4(a_rcVec);
}

void ASavageCabbage::Unk7F0F7388()
{
}

TUnk7F0F2C0 *ASavageCabbage::Unk7F0F751C()
{
    return m_pUnk2C0;
}

void *ASavageCabbage::Unk7F0F7524()
{
    return m_pUnk2FC;
}

TBOOL ASavageCabbage::Unk7F0F752C()
{
    return TTRUE;
}
