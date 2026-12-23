// Seeded unit game/Unk7F0D93E4.cpp (remaining functions are still original bytes).

#include <new>
#include "toshi/Defines.h"
#include "toshi/TObject.h"
#include "toshi/TScheduleTask.h"
#include "toshi/TScheduleEntry.h"
#include "toshi/TScheduleTable.h"
#include "game/TUnkObjBase.h"

extern TScheduleTable<2> lbl_800CD624 __asm__("lbl_800CD624");
extern const TUINT32 lbl_80136B80[] __asm__("lbl_80136B80");
extern const TUINT32 lbl_80136B88[] __asm__("lbl_80136B88");
extern const TCHAR lbl_8005957C[] __asm__("lbl_8005957C");
extern const TCHAR lbl_80059598[] __asm__("lbl_80059598");

struct TUnk7F0D93E4L3 {
    TUINT8 m_aUnk00[0x3C];
    TFLOAT m_fUnk3C;
    TFLOAT m_fUnk40;
    TFLOAT m_fUnk44;
    TUINT8 m_aUnk48[0x50 - 0x48];
    TFLOAT m_fUnk50;
    TFLOAT m_fUnk54;
    TFLOAT m_fUnk58;
    TFLOAT m_fUnk5C;
    TFLOAT m_fUnk60;
    TFLOAT m_fUnk64;
    TUINT32 m_uiUnk68;
    TUINT8 m_aUnk6C[0x8C - 0x6C];
    TFLOAT m_fUnk8C;
    TFLOAT m_fUnk90;
    TFLOAT m_fUnk94;
    TFLOAT m_fUnk98;
    TFLOAT m_fUnk9C;
    TUINT8 m_aUnkA0[0xC8 - 0xA0];
    TFLOAT m_fUnkC8;
    TFLOAT m_fUnkCC;
    TFLOAT m_fUnkD0;
    TFLOAT m_fUnkD4;
    TUINT8 m_aUnkD8[0xDC - 0xD8];
    TFLOAT m_fUnkDC;
};

struct TUnk7F0D93E4L2 {
    TUINT8 m_aUnk00[0x14];
    TUnk7F0D93E4L3 *m_pUnk14;
};

class TUnkObj : public TUnkObjBase {
public:
    virtual void Unk0();
    virtual void Unk1();
    virtual void Unk2();
    virtual void Unk3();
    virtual void Unk4();
    virtual void Unk5();
    virtual void Unk6(TINT a_iUnk);
};

class ASandMonster : public TObject {
public:
    TDECLARE_CLASS();
    virtual ~ASandMonster();

    virtual void UnkSlot03();
    virtual void UnkSlot04();
    virtual void UnkSlot05();
    virtual void UnkSlot06();
    virtual void UnkSlot07();
    virtual void UnkSlot08();
    virtual void UnkSlot09();
    virtual void UnkSlot10();
    virtual void UnkSlot11();
    virtual void UnkSlot12();
    virtual void UnkSlot13();
    virtual void UnkSlot14();
    virtual void UnkSlot15();
    virtual void UnkSlot16();
    virtual void UnkSlot17();
    virtual void UnkSlot18();
    virtual void UnkSlot19();
    virtual void UnkSlot20();
    virtual void UnkSlot21();
    virtual void UnkSlot22();
    virtual void UnkSlot23();
    virtual void UnkSlot24();
    virtual void UnkSlot25();
    virtual void UnkSlot26();
    virtual void UnkSlot27();
    virtual void UnkSlot28();
    virtual void UnkSlot29();
    virtual void UnkSlot30();
    virtual void UnkSlot31();
    virtual void UnkSlot32();
    virtual void UnkSlot33();
    virtual void UnkSlot34();
    virtual void UnkSlot35();
    virtual void UnkSlot36();
    virtual void UnkSlot37();
    virtual TUnkObj *Unk7F0C49F0() __asm__("Unk7F0C49F0__11ACharEntity");
    virtual void UnkSlot39();
    virtual void UnkSlot40();
    virtual void UnkSlot41();
    virtual void UnkSlot42();
    virtual void UnkSlot43();
    virtual void UnkSlot44();
    virtual void Unk7F0D9E90(TINT a_iUnk) __asm__("fn_7F0CDC24");

    TBOOL Unk7F0D920C() __asm__("Unk7F0D920C__12ASandMonster");
    TBOOL Unk7F0D9268() __asm__("Unk7F0D9268__12ASandMonster");
    void Unk7F0D9294() __asm__("Unk7F0D9294__12ASandMonster");

    TUINT8 m_aUnk04[0x78 - 0x04];
    TUnk7F0D93E4L2 *m_pUnk78;
    TUINT8 m_aUnk7C[0x150 - 0x7C];
    TINT m_iUnk150;
};

class TUnkRootData {
public:
    ASandMonster *m_pOwner;
    TINT m_uiUnk04;
};

class TUnk7F15ED1C : public TUnkRootData {
public:
    virtual ~TUnk7F15ED1C();
};

class AEnemyBehaviour : public TUnk7F15ED1C {
public:
    virtual ~AEnemyBehaviour();

    TUINT8 m_aUnk0C[0x14];
    TINT m_iUnk20;
    TINT m_iUnk24;
    TUINT8 m_aUnk28[0xBC];
    TINT m_iUnkE4;
    TUINT8 m_aUnkE8[8];

    TBOOL Unk7F0D0668() __asm__("Unk7F0D0668__15AEnemyBehaviour");
    ASandMonster *Unk7F0D26D4() const __asm__("GetEnemyOwner__15AEnemyBehaviour");
};

class ASandGruntBehaviour : public AEnemyBehaviour {
public:
    virtual ~ASandGruntBehaviour();

    virtual void UnkSlot01();
    virtual void UnkSlot02();
    virtual void UnkSlot03();
    virtual void UnkSlot04();
    virtual void UnkSlot05();
    virtual void UnkSlot06(TINT a_iUnk, TBOOL a_bUnk) __asm__("OnScheduleFinished__15AEnemyBehaviourii");
    virtual void UnkSlot07() __asm__("SelectSchedule__15AEnemyBehaviour");
    virtual void UnkSlot08();
    virtual void UnkSlot09();
    virtual void UnkSlot10();
    virtual void UnkSlot11();
    virtual void UnkSlot12();
    virtual void UnkSlot13();
    virtual void UnkSlot14();
    virtual void UnkSlot15();
    virtual void UnkSlot16();
    virtual void UnkSlot17();
    virtual void UnkSlot18();
    virtual void UnkSlot19();
    virtual void UnkSlot20();
    virtual void UnkSlot21();
    virtual void UnkSlot22();
    virtual void UnkSlot23();
    virtual void UnkSlot24();
    virtual TBOOL UnkSlot25(TFLOAT *a_pOut1, TFLOAT *a_pOut2, TINT a_iUnk) __asm__("GetChooseAttackRange__12AAIBehaviourPfT1i");
    virtual TBOOL UnkSlot26(TFLOAT *a_pOut1, TFLOAT *a_pOut2, TINT a_iUnk) __asm__("GetChooseAttackRange__12AAIBehaviourPfT1i");
    virtual TFLOAT UnkSlot27() __asm__("GetAttackRangeOptimal__12AAIBehaviour");
    virtual void UnkSlot28();
    virtual void UnkSlot29();
    virtual void UnkSlot30();
    virtual void UnkSlot31();
    virtual void UnkSlot32();
    virtual void UnkSlot33();
    virtual void UnkSlot34();
    virtual void UnkSlot35();
    virtual TUINT32 UnkSlot36() const = 0;
    virtual TUINT32 UnkSlot37() const = 0;
    virtual TUINT32 UnkSlot38() const = 0;
    virtual void UnkSlot39(TFLOAT *a_p0, TFLOAT *a_p1, TFLOAT *a_p2,
                           TFLOAT *a_p3, TFLOAT *a_p4, TFLOAT *a_p5) __asm__("GetThreatFactors__15AEnemyBehaviourPfN51");
    virtual void UnkSlot40();
    virtual void UnkSlot41();
    virtual void UnkSlot42() = 0;
};

class TUnk7F0D93E4 : public ASandGruntBehaviour {
public:
    virtual ~TUnk7F0D93E4();
    virtual void UnkSlot06(TINT a_iUnk, TBOOL a_bUnk);
    virtual void UnkSlot07();
    virtual TBOOL UnkSlot25(TFLOAT *a_pOut1, TFLOAT *a_pOut2, TINT a_iUnk);
    virtual TBOOL UnkSlot26(TFLOAT *a_pOut1, TFLOAT *a_pOut2, TINT a_iUnk);
    virtual TFLOAT UnkSlot27();
    virtual TUINT32 UnkSlot36() const __asm__("fn_7F0D9490");
    virtual void UnkSlot39(TFLOAT *a_p0, TFLOAT *a_p1, TFLOAT *a_p2,
                           TFLOAT *a_p3, TFLOAT *a_p4, TFLOAT *a_p5);
};

class TUnk7F0C4B38 : public TUnkRootData {
public:
    virtual ~TUnk7F0C4B38();
    virtual void UnkSlot1();
    virtual void UnkSlot2();
    virtual TBOOL UnkSlot3();
    virtual void UnkSlot4();
};

class TUnk7F1603B0 : public TUnk7F0C4B38 {
public:
    virtual ~TUnk7F1603B0();
    virtual void UnkSlot1() __asm__("Unk7F0C4B8C__11AAISchedulef");
    virtual void UnkSlot2() __asm__("Unk7F0C4B90__11AAISchedule");
    virtual TScheduleEntry *UnkSlot5(TINT a_iId) __asm__("TranslateSchedule__11AAISchedulei");
    virtual void UnkSlot6(void *a_pUnk) __asm__("StartSchedule__11AAISchedulei");
    virtual void UnkSlot7() __asm__("CanScheduleInterrupt__11AAISchedulei");
    virtual TBOOL UnkSlot8(TINT a_iState) __asm__("StartTask__11AAISchedulei");
    virtual void UnkSlot9(TINT a_iState, TFLOAT a_fDelta) __asm__("UpdateTask__11AAIScheduleif");
    virtual void UnkSlot10(TINT a_i) __asm__("OnTaskFailed__11AAISchedulei");
    virtual void UnkSlot11(TINT a_iState, TBOOL a_bUnk) __asm__("OnTaskFinished__11AAIScheduleii");
    virtual TFLOAT UnkSlot12() = 0;
    virtual TFLOAT UnkSlot13() = 0;
    virtual TFLOAT UnkSlot14() = 0;
    virtual void UnkSlot15(TINT a_iEvent, void *a_pVec) = 0;

    void OverrideTaskTime(TFLOAT a_fTime) __asm__("OverrideTaskTime__11AAISchedulef");
    TINT GetActiveSchedule() const __asm__("GetActiveSchedule__C11AAISchedule");

    TUINT8 m_aUnk0C[0x40 - 0x0C];
};

class AEnemySchedule : public TUnk7F1603B0 {
public:
    virtual ~AEnemySchedule();

    ASandMonster *Unk7F0D41BC() const __asm__("fn_7F0D41BC");

    void *m_pUnk40;
    TINT m_iUnk44;
    TINT m_iUnk48;
};

class ASandGruntSchedule : public AEnemySchedule {
public:
    virtual ~ASandGruntSchedule();
    virtual TScheduleEntry *UnkSlot5(TINT a_iId) __asm__("TranslateSchedule__18ASandGruntSchedulei");
    virtual TBOOL UnkSlot8(TINT a_iState) __asm__("StartTask__18ASandGruntSchedulei");
    virtual void UnkSlot9(TINT a_iState, TFLOAT a_fDelta) __asm__("UpdateTask__18ASandGruntScheduleif");
    virtual void UnkSlot11(TINT a_iState, TBOOL a_bUnk) __asm__("OnTaskFinished__18ASandGruntScheduleii");
};

class TUnk7F0D98B4 : public ASandGruntSchedule {
public:
    virtual ~TUnk7F0D98B4();
    virtual TScheduleEntry *UnkSlot5(TINT a_iId);
    virtual TBOOL UnkSlot8(TINT a_iState);
    virtual void UnkSlot9(TINT a_iState, TFLOAT a_fDelta);
};

void Unk7F0D9920();

TUINT32 TUnk7F0D93E4::UnkSlot36() const
{
    return m_pOwner->m_pUnk78->m_pUnk14->m_uiUnk68;
}

TBOOL TUnk7F0D93E4::UnkSlot25(TFLOAT *a_pOut1, TFLOAT *a_pOut2, TINT a_iUnk)
{
    if (a_iUnk == -1)
        a_iUnk = m_iUnk24;

    switch (a_iUnk) {
    case 0:
        *a_pOut1 = m_pOwner->m_pUnk78->m_pUnk14->m_fUnk8C;
        *a_pOut2 = m_pOwner->m_pUnk78->m_pUnk14->m_fUnk90;
        break;
    case 1:
        *a_pOut1 = m_pOwner->m_pUnk78->m_pUnk14->m_fUnkC8;
        *a_pOut2 = m_pOwner->m_pUnk78->m_pUnk14->m_fUnkCC;
        break;
    default:
        return ASandGruntBehaviour::UnkSlot25(a_pOut1, a_pOut2, a_iUnk);
    }
    return TTRUE;
}

TBOOL TUnk7F0D93E4::UnkSlot26(TFLOAT *a_pOut1, TFLOAT *a_pOut2, TINT a_iUnk)
{
    if (a_iUnk == -1)
        a_iUnk = m_iUnk24;

    switch (a_iUnk) {
    case 0:
        *a_pOut1 = m_pOwner->m_pUnk78->m_pUnk14->m_fUnk94;
        *a_pOut2 = m_pOwner->m_pUnk78->m_pUnk14->m_fUnk98;
        break;
    case 1:
        *a_pOut1 = m_pOwner->m_pUnk78->m_pUnk14->m_fUnkD0;
        *a_pOut2 = m_pOwner->m_pUnk78->m_pUnk14->m_fUnkD4;
        break;
    default:
        return ASandGruntBehaviour::UnkSlot26(a_pOut1, a_pOut2, a_iUnk);
    }
    return TTRUE;
}

TFLOAT TUnk7F0D93E4::UnkSlot27()
{
    switch (m_iUnk24) {
    case 0:
        return m_pOwner->m_pUnk78->m_pUnk14->m_fUnk9C;
    case 1:
        return m_pOwner->m_pUnk78->m_pUnk14->m_fUnkDC;
    default:
        return ASandGruntBehaviour::UnkSlot27();
    }
}

void TUnk7F0D93E4::UnkSlot07()
{
    if (Unk7F0D0668()) {
        if (m_pOwner->Unk7F0D920C()) {
            Unk7F0D26D4()->Unk7F0C49F0()->Unk6(3);
        } else {
            ASandGruntBehaviour::UnkSlot07();
        }
    }
}

void TUnk7F0D93E4::UnkSlot06(TINT a_iUnk, TBOOL a_bUnk)
{
    if (a_iUnk == 5 && m_iUnk24 == 1 && a_bUnk == 1) {
        ASandMonster *pOwner = m_pOwner;
        if (!pOwner->Unk7F0D9268())
            pOwner->Unk7F0D9294();
    }
    ASandGruntBehaviour::UnkSlot06(a_iUnk, a_bUnk);
}

void TUnk7F0D93E4::UnkSlot39(TFLOAT *a_p0, TFLOAT *a_p1, TFLOAT *a_p2,
                             TFLOAT *a_p3, TFLOAT *a_p4, TFLOAT *a_p5)
{
    *a_p0 = m_pOwner->m_pUnk78->m_pUnk14->m_fUnk50;
    *a_p1 = m_pOwner->m_pUnk78->m_pUnk14->m_fUnk60;
    *a_p2 = m_pOwner->m_pUnk78->m_pUnk14->m_fUnk54;
    *a_p3 = m_pOwner->m_pUnk78->m_pUnk14->m_fUnk64;
    *a_p4 = m_pOwner->m_pUnk78->m_pUnk14->m_fUnk58;
    *a_p5 = m_pOwner->m_pUnk78->m_pUnk14->m_fUnk5C;
}

void Unk7F0D9920()
{
    TScheduleTable<2> *pTable = &lbl_800CD624;
    TScheduleEntry *pEntries = &pTable->m_aEntries[0];
    pTable->m_iBase = 0x2b;
    pEntries[0].Set(0x2b, (const TScheduleTask *)lbl_80136B80, 1, 6, lbl_8005957C);
    pEntries[0x2c - pTable->m_iBase].Set(0x2c, (const TScheduleTask *)lbl_80136B88, 1, 5, lbl_80059598);
}

TBOOL TUnk7F0D98B4::UnkSlot8(TINT a_iState)
{
    switch (a_iState) {
    case 0x28:
    case 0x29:
        Unk7F0D41BC()->Unk7F0D9E90(a_iState);
        break;
    case 9:
        OverrideTaskTime(m_pOwner->m_pUnk78->m_pUnk14->m_fUnk44);
        return ASandGruntSchedule::UnkSlot8(9);
    default:
        return ASandGruntSchedule::UnkSlot8(a_iState);
    }
    return TTRUE;
}

void TUnk7F0D98B4::UnkSlot9(TINT a_iState, TFLOAT a_fDelta)
{
    switch (a_iState) {
    case 0x28:
    case 0x29: {
        TBOOL bUnk = Unk7F0D41BC()->m_iUnk150 != a_iState;
        if (bUnk)
            UnkSlot11(a_iState, TFALSE);
        break;
    }
    default:
        ASandGruntSchedule::UnkSlot9(a_iState, a_fDelta);
        break;
    }
}

TScheduleEntry *TUnk7F0D98B4::UnkSlot5(TINT a_iId)
{
    TBOOL bInRange = TFALSE;
    if (a_iId >= lbl_800CD624.m_iBase)
        bInRange = a_iId < lbl_800CD624.m_iBase + 2;
    if (bInRange)
        return &lbl_800CD624.m_aEntries[a_iId - lbl_800CD624.m_iBase];
    return ASandGruntSchedule::UnkSlot5(a_iId);
}
