// Unit 0x7F0DA93C-0x7F0DAEA4: the sand grunt's schedules (TUnk7F0DA93C).

#include <new>
#include "game/TUnk7F0DA858.h"
#include "toshi/TScheduleTask.h"
#include "toshi/TScheduleEntry.h"
#include "toshi/TScheduleTable.h"

extern TVector4 lbl_800CFFF0 __asm__("_8TVector4.VEC_ZERO");

extern const TUINT32 lbl_80136B90[] __asm__("lbl_80136B90");

TScheduleTable<1> lbl_800CD678;

class TUnkRootData {
public:
    ASandGrunt *m_pOwner;
    TINT m_uiUnk04;
};

class TUnk7F0C4B38 : public TUnkRootData {
public:
    virtual ~TUnk7F0C4B38();
};

class AEnemySchedule : public TUnk7F0C4B38 {
public:
    AEnemySchedule() __asm__("__14AEnemyScheduleP11ABaseEntity");
    virtual ~AEnemySchedule();

    virtual void UnkSlot01() __asm__("Unk7F0C4B8C__11AAISchedulef");
    virtual void UnkSlot02() __asm__("Unk7F0C4B90__11AAISchedule");
    virtual void UnkSlot03() __asm__("fn_7F0D4328");
    virtual void UnkSlot04() __asm__("Unk7F0C4B9C__12TUnk7F0C4B38");
    virtual TScheduleEntry *UnkSlot05(TINT a_iId) __asm__("fn_7F0D429C");
    virtual void UnkSlot06() __asm__("fn_7F0D41F4");
    virtual void UnkSlot07() __asm__("CanScheduleInterrupt__11AAISchedulei");
    virtual TBOOL UnkSlot08(TINT a_iState) __asm__("fn_7F0D2F14");
    virtual void UnkSlot09(TINT a_iState, TFLOAT a_fDelta) __asm__("fn_7F0D3638");
    virtual void UnkSlot10(TINT a_iState) __asm__("fn_7F0D3E94");
    virtual void UnkSlot11(TINT a_iState, TBOOL a_bUnk) __asm__("fn_7F0D3F6C");
    virtual TFLOAT UnkSlot12() __asm__("fn_7F0D41C4");
    virtual TFLOAT UnkSlot13() __asm__("fn_7F0D41D4");
    virtual TFLOAT UnkSlot14() __asm__("fn_7F0D41E4");
    virtual void UnkSlot15(TINT a_iEvent, TVector4 *a_pVec) __asm__("fn_7F0D4188");

    ASandGrunt *Unk7F0D41BC() const __asm__("fn_7F0D41BC");
    void Unk7F161A28() __asm__("CancelPathBuildJob__11AAISchedule");

    TUINT8 m_aUnk0C[0x0C];
    void *m_pUnk18;
    TUINT8 m_aUnk1C[0x20];
    TINT m_iUnk3C;
    TUnk7F0DA858 *m_pUnk40;
    TINT m_iUnk44;
    TINT m_iUnk48;
};

class TUnk7F0DA93C : public AEnemySchedule {
public:
    TUnk7F0DA93C();
    virtual ~TUnk7F0DA93C();

    virtual TScheduleEntry *UnkSlot05(TINT a_iId);
    virtual TBOOL UnkSlot08(TINT a_iState);
    virtual void UnkSlot09(TINT a_iState, TFLOAT a_fDelta);
    virtual void UnkSlot11(TINT a_iState, TBOOL a_bUnk);
    virtual void UnkSlot15(TINT a_iEvent, TVector4 *a_pVec);

    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left
};

void Unk7F0DA9A8();

TINT fn_7F147284(void *a_p0, TFLOAT a_f, TVector4 *a_p1, const TVector4 &a_rVec,
                 TINT a_i0, TINT a_i1, TINT a_i2, TINT a_i3) __asm__("BuildPath__12AAINavigatorRC8TVector4T1fiPC8TVector4ii");

void fn_7F146AB8(void *a_p, TINT a_i) __asm__("ClearGoal__12AAINavigatori");

TUnk7F0DA93C::TUnk7F0DA93C() : AEnemySchedule() {}

TUnk7F0DA93C::~TUnk7F0DA93C() {}

void Unk7F0DA9A8()
{
    lbl_800CD678.m_iBase = 0x25;
    lbl_800CD678.m_aEntries[0].Set(0x25, (const TScheduleTask *)lbl_80136B90, 1, 1, "SANDGRUNTSCHEDULE_Teleport");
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
        return AEnemySchedule::UnkSlot08(a_iState);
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
            AEnemySchedule::UnkSlot09(0x08, a_fDelta);
        break;
    default:
        AEnemySchedule::UnkSlot09(a_iState, a_fDelta);
        break;
    }
}

void TUnk7F0DA93C::UnkSlot15(TINT a_iEvent, TVector4 *a_pVec)
{
    if (a_iEvent == 0x08 && m_pOwner->Unk7F0DA534()) {
        if (m_pOwner->Unk7F0DA53C(*a_pVec))
            UnkSlot08(0x26);
        else
            UnkSlot10(0x08);
    } else {
        AEnemySchedule::UnkSlot15(a_iEvent, a_pVec);
    }
}

void TUnk7F0DA93C::UnkSlot11(TINT a_iState, TBOOL a_bUnk)
{
    if (a_iState == 0x1C)
        m_pOwner->m_iUnk1F4 = 0;
    AEnemySchedule::UnkSlot11(a_iState, a_bUnk);
}

TScheduleEntry *TUnk7F0DA93C::UnkSlot05(TINT a_iId)
{
    TBOOL bInRange = TFALSE;
    if (a_iId >= lbl_800CD678.m_iBase)
        bInRange = a_iId < lbl_800CD678.m_iBase + 1;
    if (bInRange)
        return &lbl_800CD678.m_aEntries[a_iId - lbl_800CD678.m_iBase];
    return AEnemySchedule::UnkSlot05(a_iId);
}

TFLOAT TUnk7F0DA93C::UnkStripped() { return -1.0f; }
