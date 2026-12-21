#include <new>
#include "toshi/TObject.h"
#include "toshi/TVector4.h"

extern TVector4 lbl_800CFFF0 __asm__("_8TVector4.VEC_ZERO");

extern const TCHAR lbl_80059C3C[] __asm__("lbl_80059C3C");
extern const TFLOAT lbl_80059C58 __asm__("lbl_80059C58");
extern const TFLOAT lbl_80059C5C __asm__("lbl_80059C5C");
extern const TFLOAT lbl_80059C60 __asm__("lbl_80059C60");
extern const TFLOAT lbl_80059C64 __asm__("lbl_80059C64");
extern const TUINT32 lbl_80136B90[] __asm__("lbl_80136B90");

struct TScheduleTask {
    TINT m_iTask;
    TFLOAT m_fTime;
};

struct TScheduleEntry {
    const TScheduleTask *m_pTasks;
    TINT m_iNumTasks;
    TINT m_iUnk8;
    const TCHAR *m_pName;

    void Set(TINT a_iId, const TScheduleTask *a_pTasks, TINT a_iNumTasks,
             TINT a_iUnk8, const TCHAR *a_pName) __asm__("fn_7F161D44");
};

struct TScheduleTable {
    TINT m_iBase;
    TScheduleEntry m_aEntries[1];
    TScheduleTable() : m_iBase(-1) {}
};

TScheduleTable lbl_800CD678;

class TUnk7F0DA858;
class ASandGrunt;

class TUnk7F15ED1C {
public:
    ASandGrunt *m_pOwner;
    TUINT32 m_uUnk04;
    virtual ~TUnk7F15ED1C();
};

class TUnk7F0CF19C : public TUnk7F15ED1C {
public:
    TUnk7F0CF19C();
    virtual ~TUnk7F0CF19C();

    TUINT8 m_aUnk0C[0x14];
    TINT m_iUnk20;
    TUINT8 m_aUnk24[4];
    TUINT8 m_aUnk28[0xBC];
    TINT m_iUnkE4;
    TUINT8 m_aUnkE8[8];

    TVector4 Unk7F0D1848(TFLOAT a_f, TINT a_i1, TINT a_i2) __asm__("fn_7F0D1848");
    TBOOL Unk7F15F7B8(const TVector4 &a_rVec, TINT a_i) __asm__("fn_7F15F7B8");
    TBOOL Unk7F0D1AC0(TFLOAT a_f, const TVector4 &a_rVec, TINT a_i0, TINT a_i1,
                      TINT a_i2, TINT a_i3, TINT a_i4,
                      const TVector4 &a_rZero) __asm__("fn_7F0D1AC0");
};

class TUnk7F0DA858 : public TUnk7F0CF19C {
public:
    TUnk7F0DA858();
    virtual ~TUnk7F0DA858();

    virtual void UnkSlot01() __asm__("Unk7F0CF3C8__12TUnk7F0CF19Cf");
    virtual void UnkSlot02() __asm__("fn_7F0CF254");
    virtual void UnkSlot03() __asm__("fn_7F0D2AA0");
    virtual void UnkSlot04() __asm__("fn_7F0CFDD0");
    virtual void UnkSlot05() __asm__("fn_7F0D0220");
    virtual void UnkSlot06() __asm__("fn_7F0D02F0");
    virtual void UnkSlot07() __asm__("fn_7F0D04EC");
    virtual void UnkSlot08() __asm__("fn_7F0CF904");
    virtual void UnkSlot09() __asm__("fn_7F0D0038");
    virtual void UnkSlot10() __asm__("fn_7F0D2ACC");
    virtual void UnkSlot11() __asm__("fn_7F0D17C8");
    virtual void UnkSlot12() __asm__("fn_7F15F604");
    virtual void UnkSlot13() __asm__("fn_7F15FD00");
    virtual void UnkSlot14() __asm__("fn_7F15EF58");
    virtual void UnkSlot15() __asm__("Unk7F15FE18__12TUnk7F15DDE0");
    virtual void UnkSlot16() __asm__("fn_7F0CFCE4");
    virtual void UnkSlot17() __asm__("fn_7F0D00C8");
    virtual void UnkSlot18() __asm__("fn_7F15EFB8");
    virtual void UnkSlot19() __asm__("Unk7F0D2B0C__12TUnk7F0CF19C");
    virtual void UnkSlot20() __asm__("fn_7F15FE2C");
    virtual void UnkSlot21() __asm__("fn_7F15FE38");
    virtual void UnkSlot22() __asm__("fn_7F15FE44");
    virtual void UnkSlot23() __asm__("fn_7F0D132C");
    virtual void UnkSlot24() __asm__("fn_7F0D0D40");
    virtual void UnkSlot25() __asm__("fn_7F15F8C4");
    virtual void UnkSlot26() __asm__("fn_7F15F8DC");
    virtual void UnkSlot27() __asm__("fn_7F15F8F4");
    virtual void UnkSlot28() __asm__("fn_7F15F760");
    virtual void UnkSlot29() __asm__("fn_7F0D2230");
    virtual void UnkSlot30() __asm__("fn_7F0D0E74");
    virtual void UnkSlot31() __asm__("Unk7F0D2B04__12TUnk7F0CF19C");
    virtual void UnkSlot32() __asm__("fn_7F0D0F08");
    virtual TINT UnkSlot33();
    virtual TINT UnkSlot34();
    virtual void UnkSlot35() __asm__("fn_7F0D0C30");
    virtual void UnkSlot36() = 0;
    virtual void UnkSlot37() = 0;
    virtual void UnkSlot38() = 0;
    virtual void UnkSlot39() __asm__("fn_7F0D26DC");
    virtual void UnkSlot40() __asm__("Unk7F0D2B14__12TUnk7F0CF19C");
    virtual void UnkSlot41() __asm__("fn_7F0D06F8");
    virtual void UnkSlot42() __asm__("Unk7F0D2B1C__12TUnk7F0CF19C");

    TINT Unk7F0D0734() __asm__("fn_7F0D0734");
    TINT Unk7F0D0A70() __asm__("fn_7F0D0A70");
};

class TUnk158 {
public:
    TUINT8 m_aUnk00[0x1C];
    void *m_pUnk1C;
};

class AEnemy : public TObject {
public:
    virtual ~AEnemy();
    virtual void Unk7F0D9E14(TFLOAT a_fDeltaTime) __asm__("fn_7F0CCA5C");
    virtual void Unk7F0CCCF0() __asm__("fn_7F0CCCF0");
    virtual void Unk7F0E7D74() __asm__("fn_7F0CC740");
    virtual void Unk7F0CC7CC() __asm__("Unk7F0CC7CC__6AEnemy");
    virtual void Unk7F0C2130() __asm__("Destroy__11ABaseEntity");
    virtual void Unk7F0E7DCC() __asm__("fn_7F0CC7D0");
    virtual void Unk7F0C23A4() __asm__("fn_7F0C23A4");
    virtual void Unk7F0C27FC() __asm__("fn_7F0C27FC");
    virtual void Unk7F0CCBB0() __asm__("fn_7F0CCBB0");
    virtual void Unk7F0C4280() __asm__("fn_7F0C4280");
    virtual void Unk7F0C2870() __asm__("fn_7F0C2870");
    virtual void Unk7F0C289C() __asm__("fn_7F0C289C");
    virtual void Unk7F0CC3F0() __asm__("fn_7F0CC3F0");
    virtual void Unk7F0CC3F8() __asm__("fn_7F0CC3F8");
    virtual TUnk158 *Unk7F0C4A00() __asm__("Unk7F0C4A00__11ACharEntity");
    virtual void Unk7F0CC400() __asm__("fn_7F0CC400");
    virtual void Unk7F0CDE50() __asm__("fn_7F0CDE50");
    virtual void Unk7F0C457C() __asm__("fn_7F0C457C");
    virtual void Unk7F0C296C() __asm__("OnTouched__11ABaseEntityPvN21");
    virtual void Unk7F0CC1B8() __asm__("fn_7F0CC1B8");
    virtual void Unk7F0C4A08() __asm__("Unk7F0C4A08__11ACharEntity");
    virtual void Unk7F0C4A10() __asm__("Unk7F0C4A10__11ACharEntity");
    virtual void Unk7F0CE2BC() __asm__("fn_7F0CE2BC");
    virtual void Unk7F0CED54() __asm__("fn_7F0CED54");
    virtual void Unk7F0C29C4() __asm__("fn_7F0C29C4");
    virtual void Unk7F0C2990() __asm__("Unk7F0C2990__11ABaseEntity");
    virtual void Unk7F0C2998() __asm__("Unk7F0C2998__11ABaseEntity");
    virtual void Unk7F0C29A0() __asm__("fn_7F0C29A0");
    virtual void Unk7F0CF084() __asm__("Unk7F0CF084__6AEnemy");
    virtual void Unk7F0CF08C() __asm__("Unk7F0CF08C__6AEnemy");
    virtual void Unk7F0C22DC() __asm__("fn_7F0C22DC");
    virtual void Unk7F0DA12C(TINT a_iUnk) __asm__("fn_7F0CD228");
    virtual void Unk7F0D9F88(TINT a_iUnk) __asm__("fn_7F0CCE84");
    virtual void Unk7F0CC408() __asm__("fn_7F0CC408");
    virtual void UnkPure37() = 0;
    virtual void Unk7F0C49F0() __asm__("Unk7F0C49F0__11ACharEntity");
    virtual void Unk7F0C49F8() __asm__("Unk7F0C49F8__11ACharEntity");
    virtual void Unk7F0C4848() __asm__("Unk7F0C4848__11ACharEntity");
    virtual void Unk7F0C4A1C() __asm__("Unk7F0C4A1C__11ACharEntity");
    virtual void Unk7F0C4A28() __asm__("Unk7F0C4A28__11ACharEntity");
    virtual void Unk7F0C4A34() __asm__("Unk7F0C4A34__11ACharEntity");
    virtual void Unk7F0CED24() __asm__("Unk7F0CED24__6AEnemy");
    virtual void Unk7F0D9E90(TINT a_iUnk) __asm__("fn_7F0CDC24");

    TUINT8 m_aUnk04[8];
    TINT16 m_iState;
    TUINT8 m_aUnk0E[0x40 - 0x0E];
    TVector4 m_vUnk40;
    TUINT8 m_aUnk50[0x150 - 0x50];
    TINT m_iUnk150;
    TUINT8 m_aUnk154[0x1F0 - 0x154];
};

class ASandGrunt : public AEnemy {
public:
    TBOOL Unk7F0DA534() __asm__("fn_7F0DA534");
    TBOOL Unk7F0DA53C(const TVector4 &a_rVec) __asm__("fn_7F0DA53C");

    TFLOAT m_fUnk1F0;
    TINT m_iUnk1F4;
    TUINT8 m_aUnk1F8[8];
    TVector4 m_vUnk200;
};

class TUnkRootData {
public:
    ASandGrunt *m_pOwner;
    TINT m_uiUnk04;
};

class TUnk7F0C4B38 : public TUnkRootData {
public:
    virtual ~TUnk7F0C4B38();
};

class TUnk7F0DDC88Base : public TUnk7F0C4B38 {
public:
    TUnk7F0DDC88Base();
    virtual ~TUnk7F0DDC88Base();

    virtual void UnkSlot01() __asm__("fn_7F160544");
    virtual void UnkSlot02() __asm__("fn_7F1604B0");
    virtual void UnkSlot03() __asm__("fn_7F0D4328");
    virtual void UnkSlot04() __asm__("Unk7F0C4B9C__12TUnk7F0C4B38");
    virtual TScheduleEntry *UnkSlot05(TINT a_iId) __asm__("fn_7F0D429C");
    virtual void UnkSlot06() __asm__("fn_7F0D41F4");
    virtual void UnkSlot07() __asm__("fn_7F161390");
    virtual TBOOL UnkSlot08(TINT a_iState) __asm__("fn_7F0D2F14");
    virtual void UnkSlot09(TINT a_iState, TFLOAT a_fDelta) __asm__("fn_7F0D3638");
    virtual void UnkSlot10(TINT a_iState) __asm__("fn_7F0D3E94");
    virtual void UnkSlot11(TINT a_iState, TBOOL a_bUnk) __asm__("fn_7F0D3F6C");
    virtual TFLOAT UnkSlot12() __asm__("fn_7F0D41C4");
    virtual TFLOAT UnkSlot13() __asm__("fn_7F0D41D4");
    virtual TFLOAT UnkSlot14() __asm__("fn_7F0D41E4");
    virtual void UnkSlot15(TINT a_iEvent, TVector4 *a_pVec) __asm__("fn_7F0D4188");

    ASandGrunt *Unk7F0D41BC() const __asm__("fn_7F0D41BC");
    void Unk7F161A28() __asm__("fn_7F161A28");

    TUINT8 m_aUnk0C[0x0C];
    void *m_pUnk18;
    TUINT8 m_aUnk1C[0x20];
    TINT m_iUnk3C;
    TUnk7F0DA858 *m_pUnk40;
    TINT m_iUnk44;
    TINT m_iUnk48;
};

class TUnk7F0DA93C : public TUnk7F0DDC88Base {
public:
    TUnk7F0DA93C();
    virtual ~TUnk7F0DA93C();

    virtual TScheduleEntry *UnkSlot05(TINT a_iId);
    virtual TBOOL UnkSlot08(TINT a_iState);
    virtual void UnkSlot09(TINT a_iState, TFLOAT a_fDelta);
    virtual void UnkSlot11(TINT a_iState, TBOOL a_bUnk);
    virtual void UnkSlot15(TINT a_iEvent, TVector4 *a_pVec);
};

void Unk7F0DA9A8();
TINT fn_7F147284(void *a_p0, TFLOAT a_f, TVector4 *a_p1, const TVector4 &a_rVec,
                 TINT a_i0, TINT a_i1, TINT a_i2, TINT a_i3) __asm__("fn_7F147284");
void fn_7F146AB8(void *a_p, TINT a_i) __asm__("fn_7F146AB8");

TUnk7F0DA858::TUnk7F0DA858() : TUnk7F0CF19C() {}

TUnk7F0DA858::~TUnk7F0DA858() {}

TINT TUnk7F0DA858::UnkSlot33()
{
    if (m_pOwner->m_iUnk1F4 == 0)
        return Unk7F0D0734();
    return 0x1F;
}

TINT TUnk7F0DA858::UnkSlot34()
{
    if (m_pOwner->m_iUnk1F4 == 0)
        return Unk7F0D0A70();
    return 0x19;
}

TUnk7F0DA93C::TUnk7F0DA93C() : TUnk7F0DDC88Base() {}

TUnk7F0DA93C::~TUnk7F0DA93C() {}

void Unk7F0DA9A8()
{
    lbl_800CD678.m_iBase = 0x25;
    lbl_800CD678.m_aEntries[0].Set(0x25, (const TScheduleTask *)lbl_80136B90, 1, 1, lbl_80059C3C);
}

TBOOL TUnk7F0DA93C::UnkSlot08(TINT a_iState)
{
    switch (a_iState) {
    case 0x26:
        Unk7F0D41BC()->Unk7F0D9E90(0x26);
        return TTRUE;
    case 0x08: {
        TUnk7F0DA858 *pBehaviour = m_pUnk40;
        if (pBehaviour->m_iUnk20 == 0)
            return TFALSE;
        TVector4 vPos = pBehaviour->Unk7F0D1848(0.5f, 0, 0);
        if (pBehaviour->Unk7F15F7B8(vPos, -1)) {
            UnkSlot11(0x08, 0);
            return TTRUE;
        }
        if (!m_pUnk40->Unk7F0D1AC0(-1.0f, vPos, 0, 1, 1, 1, 1, lbl_800CFFF0)) {
            TUnk158 *pObj = m_pOwner->Unk7F0C4A00();
            m_iUnk3C = fn_7F147284(pObj->m_pUnk1C, 0.01f, &m_pOwner->m_vUnk40, vPos, 0, 0, 0, 0);
            return TTRUE;
        }
        if (m_pOwner->Unk7F0DA534() && m_pUnk40->m_iUnkE4 == 2) {
            fn_7F146AB8(m_pUnk18, 1);
            Unk7F161A28();
            if (m_pOwner->Unk7F0DA53C(vPos))
                return UnkSlot08(0x26);
        }
        return TFALSE;
    }
    default:
        return TUnk7F0DDC88Base::UnkSlot08(a_iState);
    }
}

void TUnk7F0DA93C::UnkSlot09(TINT a_iState, TFLOAT a_fDelta)
{
    switch (a_iState) {
    case 0x26: {
        ASandGrunt *pOwner = Unk7F0D41BC();
        TBOOL bNotInState = pOwner->m_iUnk150 != 0x26;
        if (bNotInState) {
            TUnk7F0DA858 *pBehaviour = m_pUnk40;
            TVector4 vPos = pBehaviour->Unk7F0D1848(0.5f, 0, 0);
            if (pBehaviour->Unk7F15F7B8(vPos, -1))
                UnkSlot11(0x26, 0);
            else
                UnkSlot10(0x26);
        }
        break;
    }
    case 0x08:
        if (lbl_800CFFF0.IsEqual(m_pOwner->m_vUnk200) != TTRUE)
            UnkSlot09(0x26, a_fDelta);
        else
            TUnk7F0DDC88Base::UnkSlot09(0x08, a_fDelta);
        break;
    default:
        TUnk7F0DDC88Base::UnkSlot09(a_iState, a_fDelta);
        break;
    }
}

void TUnk7F0DA93C::UnkSlot11(TINT a_iState, TBOOL a_bUnk)
{
    if (a_iState == 0x1C)
        m_pOwner->m_iUnk1F4 = 0;
    TUnk7F0DDC88Base::UnkSlot11(a_iState, a_bUnk);
}

void TUnk7F0DA93C::UnkSlot15(TINT a_iEvent, TVector4 *a_pVec)
{
    if (a_iEvent == 0x08 && m_pOwner->Unk7F0DA534()) {
        if (m_pOwner->Unk7F0DA53C(*a_pVec))
            UnkSlot08(0x26);
        else
            UnkSlot10(0x08);
    } else {
        TUnk7F0DDC88Base::UnkSlot15(a_iEvent, a_pVec);
    }
}

TScheduleEntry *TUnk7F0DA93C::UnkSlot05(TINT a_iId)
{
    TBOOL bInRange = TFALSE;
    if (a_iId >= lbl_800CD678.m_iBase)
        bInRange = a_iId < lbl_800CD678.m_iBase + 1;
    if (bInRange)
        return &lbl_800CD678.m_aEntries[a_iId - lbl_800CD678.m_iBase];
    return TUnk7F0DDC88Base::UnkSlot05(a_iId);
}
