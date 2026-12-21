// Seeded unit game/Unk7F08EB40.cpp (remaining functions are still original bytes).

#include <new>
#include <string.h>
#include "toshi/Defines.h"
#include "toshi/TMemory.h"
#include "toshi/TVector4.h"
#include "toshi/TTRB.h"

class TUnk7F08EB40 {
public:
    TINT Unk7F090124() const __asm__("fn_7F090124");
};

TINT TUnk7F08EB40::Unk7F090124() const { return 8; }

extern const TFLOAT lbl_80054988[] __asm__("lbl_80054988");

class TUnk7F08FAA0 {
public:
    void Unk7F08FAA0(TINT a_iUnk) __asm__("fn_7F08FAA0");
};

class TUnk7F08EE64 {
public:
    void Unk7F08EEBC() __asm__("fn_7F08EEBC");
    void Unk7F08EE64(TUnk7F08FAA0 *a_pUnk, TINT a_iUnk) __asm__("fn_7F08EE64");
    void Unk7F08EF14() __asm__("fn_7F08EF14");

    TUINT8 m_aUnk00[0x10];
    TUnk7F08FAA0 *m_pUnk10;
    TINT m_iUnk14;
    TFLOAT m_fUnk18;
    TUINT8 m_aUnk1C[0x10];
    TINT m_iUnk2C;
};

void TUnk7F08EE64::Unk7F08EEBC()
{
    if (m_pUnk10 != TNULL) {
        m_pUnk10->Unk7F08FAA0(m_iUnk14);
        m_pUnk10 = TNULL;
        m_iUnk14 = -1;
    }
    m_fUnk18 = lbl_80054988[0];
}

void TUnk7F08EE64::Unk7F08EE64(TUnk7F08FAA0 *a_pUnk, TINT a_iUnk)
{
    Unk7F08EEBC();
    m_iUnk14 = a_iUnk;
    m_pUnk10 = a_pUnk;
    if (m_pUnk10 != TNULL)
        Unk7F08EF14();
    else
        m_iUnk2C = 1;
}

class TUnk7F08EF28 {
public:
    void Unk7F08EF28(TTRB *a_pTRB, TUnk7F08EF28 *a_pUser) __asm__("fn_7F08EF28");

    TUnk7F08EF28 *m_pUnk00;
    TINT *m_pUnk04;
    TUINT8 m_aUnk08[0x18];
    TMemory::MemBlock *m_pUnk20;
};

void *Unk7F08EF64(TTRB::AllocType a_eType, TUINT32 a_uiSize, TINT16 a_iAlignment,
                  TUINT32 a_uiUnk, void *a_pUserData) __asm__("fn_7F08EF64");
void Unk7F08EFA8(TTRB::AllocType a_eType, void *a_pMem, TINT16 a_iAlignment,
                 TUINT32 a_uiUnk, void *a_pUserData) __asm__("fn_7F08EFA8");

void *Unk7F08EF64(TTRB::AllocType a_eType, TUINT32 a_uiSize, TINT16 a_iAlignment,
                  TUINT32 a_uiUnk, void *a_pUserData)
{
    TUnk7F08EF28 *pUser = static_cast<TUnk7F08EF28 *>(a_pUserData);
    if (pUser->m_pUnk04 != TNULL)
        *pUser->m_pUnk04 += a_uiSize;
    return TMemalign(0x80, a_uiSize, pUser->m_pUnk00->m_pUnk20);
}

void TUnk7F08EF28::Unk7F08EF28(TTRB *a_pTRB, TUnk7F08EF28 *a_pUser)
{
    a_pUser->m_pUnk00 = this;
    a_pTRB->SetMemoryFunctions(Unk7F08EF64, Unk7F08EFA8, a_pUser);
}

class TUnk7F082084Target {
public:
    TBOOL Unk7F082084(void *a_pUnk, const TVector4 &a_rVec, TFLOAT *a_pVal, TINT a_iUnk)
        __asm__("fn_7F082084");
};

class TUnk7F08EFCCInner {
public:
    TUINT8 m_aUnk00[0x4c];
    TINT m_iUnk4C;
    TUnk7F082084Target m_oUnk50;
};

class TUnk7F08EFCC {
public:
    TBOOL Unk7F08EFCC(void *a_pUnk, TFLOAT a_fValue) __asm__("fn_7F08EFCC");

    TUINT8 m_aUnk00[0x20];
    TUnk7F08EFCCInner *m_pUnk20;
};

TBOOL TUnk7F08EFCC::Unk7F08EFCC(void *a_pUnk, TFLOAT a_fValue)
{
    if (m_pUnk20 == TNULL || m_pUnk20->m_iUnk4C == 0)
        return TFALSE;
    return m_pUnk20->m_oUnk50.Unk7F082084(a_pUnk, TVector4::VEC_POSY, &a_fValue, 0x27);
}

class TUnk7F08FE90 {
public:
    void Unk7F08FE90(TINT a_iUnk14, const TCHAR *a_szName) __asm__("fn_7F08FE90");

    TUINT8 m_aUnk00[0x14];
    TINT m_iUnk14;
    TINT m_iUnk18;
    TCHAR m_szUnk1C[0x40];
    TBOOL m_bUnk5C;
};

void TUnk7F08FE90::Unk7F08FE90(TINT a_iUnk14, const TCHAR *a_szName)
{
    m_iUnk14 = a_iUnk14;
    m_iUnk18 = 0;
    m_bUnk5C = (a_szName != TNULL);
    if (m_bUnk5C)
        strcpy(m_szUnk1C, a_szName);
}

class TUnk7F090230;

extern TUnk7F090230 *lbl_8013530C __asm__("lbl_8013530C");

class TUnk7F090D4CVirtual {
public:
    TUINT8 m_aUnk00[0x41a0];
    virtual ~TUnk7F090D4CVirtual();
};

extern TUnk7F090D4CVirtual *lbl_8013531C __asm__("lbl_8013531C");

class TUnk7F090D4C {
public:
    TUnk7F090D4C() __asm__("fn_7F090D4C");

    TUINT8 m_aUnk00[0x41b0];
};

class TUnk7F090230 {
public:
    TUnk7F090230() __asm__("fn_7F090168");
    void Unk7F090254() __asm__("fn_7F090254");
};

TUnk7F090230::TUnk7F090230()
{
    lbl_8013530C = this;
    new TUnk7F090D4C;
}

void TUnk7F090230::Unk7F090254()
{
    delete lbl_8013531C;
}

class TUnk7F0227B4Mgr {
public:
    void Unk7F0227B4(TINT16 a_iUnk) __asm__("fn_7F0227B4");
};

extern TUnk7F0227B4Mgr *lbl_801350F4 __asm__("lbl_801350F4");

class TUnk7F090298 {
public:
    ~TUnk7F090298();
    void Unk7F09037C(void *a_pArg1, void *a_pArg2, bool a_bArg3) __asm__("fn_7F09037C");
    void Unk7F0903B4(void *a_pArg1, void *a_pArg2, bool a_bArg3) __asm__("fn_7F0903B4");

    TUINT8 m_aUnk00[0x20];
    TINT16 m_iUnk20;
    TUINT8 m_ucFlags;
    TUINT8 m_aUnk23[0x9];
};

TUnk7F090298::~TUnk7F090298()
{
    lbl_801350F4->Unk7F0227B4(m_iUnk20);
}

void TUnk7F090298::Unk7F09037C(void *a_pArg1, void *a_pArg2, bool a_bArg3)
{
    if (m_ucFlags & 4)
        m_ucFlags &= ~2;
    else
        Unk7F0903B4(a_pArg1, a_pArg2, a_bArg3);
}
