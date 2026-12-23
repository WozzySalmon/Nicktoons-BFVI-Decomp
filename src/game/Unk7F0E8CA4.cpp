// Registers class AGreatCarapace.
// Partly decompiled: some class layouts may still be placeholders of the right size.
#include <new>
#include "toshi/TObject.h"

#include <new>
#include "toshi/TObject.h"
#include "toshi/TVector4.h"
#include "toshi/TMatrix44.h"
#include "game/AEntityIOPacket.h"

class AVisibleEntity;
class TUnkCarapacePart;

class AVisibleEntity : public TObject {
public:
    static TClass ms_oClass;
    virtual ~AVisibleEntity();
    virtual void Unk7F0CC0A4(TFLOAT a_fUnk) __asm__("fn_7F0CC0A4");
    virtual void Unk7F0CC204(TINT a_iUnk) __asm__("fn_7F0CC204");
    virtual void Unk7F0CBEE0() __asm__("fn_7F0CBEE0");
    virtual void Unk7F0C27F4() __asm__("PostCreate__11ABaseEntity");
    virtual void Unk7F0C2130() __asm__("Destroy__11ABaseEntity");
    virtual void Unk7F0C27F8() __asm__("OnDataLoad__11ABaseEntity");
    virtual void Unk7F0C23A4(void *a_pArg) __asm__("fn_7F0C23A4");
    virtual void Unk7F0C27FC() __asm__("fn_7F0C27FC");
    virtual void Unk7F0CC2B0(TBOOL a_bFlag) __asm__("fn_7F0CC2B0");
    virtual void Unk7F0C2838(const TVector4 &a_rcVec) __asm__("fn_7F0C2838");
    virtual void Unk7F0C2870() __asm__("fn_7F0C2870");
    virtual void Unk7F0C289C(const class TMatrix44 &a_rcMatrix) __asm__("fn_7F0C289C");
    virtual void Unk7F0CC3F0() __asm__("fn_7F0CC3F0");
    virtual void Unk7F0CC3F8() __asm__("fn_7F0CC3F8");
    virtual void Unk7F0C2928() __asm__("Unk7F0C2928__11ABaseEntity");
    virtual void Unk7F0CC400() __asm__("fn_7F0CC400");
    virtual void Unk7F0C2938(void *a_pCaller, const AEntityIOPacket &a_rPacket) __asm__("HandleEntityIO__11ABaseEntityP11ABaseEntityRC15AEntityIOPacket");
};


class TUnkCarapacePart {
public:
    TUINT8 m_aUnk00[0x10];
    TVector4 m_vUnk10;
    TVector4 m_vUnk20;
    TUINT8 m_aUnk30[0x50];
    TUINT32 m_uiFlags80;
    TUINT8 m_aUnk84[0x8C - 0x84];
    TINT m_iUnk8C;
};

class AGreatCarapace : public AVisibleEntity {
    TDECLARE_CLASS();

public:
    struct TStage {
        union {
            TUINT32 m_iUnk0;
            AVisibleEntity *m_pEntity;
        };
        TFLOAT m_fUnk4;
        TFLOAT m_fUnk8;
        TUINT8 m_aUnkC[0x10 - 0xC];
        TUINT32 m_uiFlags10;
        TUINT8 m_aUnk14[0xE0 - 0x14];
        TUINT32 m_uiFlagsE0;
        TUINT8 m_aUnkE4[0x1B0 - 0xE4];
        TUINT32 m_uiFlags1B0;
        TUINT8 m_aUnk1B4[0x280 - 0x1B4];
    };

    AGreatCarapace() __asm__("fn_7F0E9064");
    ~AGreatCarapace();

    TUINT8 m_aUnk04[0x10 - 0x04];
    TUINT8 m_aUnk10[0x10];
    TVector4 m_vUnk20;
    TUINT8 m_aUnk30[0x10];
    TVector4 m_vUnk40;
    TVector4 m_vUnk50;
    TUINT8 m_aUnk60[0x8];
    TFLOAT m_fUnk68;
    TUINT8 m_aUnk6C[0x4];
    TUINT32 *m_pUnk70;
    TUINT8 m_aUnk74[0x134 - 0x74];
    TINT m_iUnk134;
    TUINT8 m_aUnk138[0x194 - 0x138];
    TUnkCarapacePart *m_pUnk194;
    TUINT8 m_aUnk198[0x6B0 - 0x198];
    TStage m_aStages[7];
    TUINT8 m_aUnk1830[0x1880 - 0x1830];
    TUINT8 m_aUnk1880[0x1A80 - 0x1880];

    TUnkCarapacePart *Unk7F0ECEE8();
    const TCHAR *Unk7F0ECEF0();
    void Unk7F0EA6F0();
    void Unk7F0ECC64();
    TBOOL Unk7F0EC328();
    TBOOL Unk7F0EC364();
    TStage *Unk7F0EC6D0();
    TBOOL Unk7F0EC700(TINT a_iUnk);
    void Unk7F0EB68C(void *a_pCaller, AEntityIOPacket *a_pPacket);
    void Unk7F0EC67C(TStage *a_pStage);
    void Unk7F0EC19C() __asm__("fn_7F0EC19C");
};


extern const TCHAR *lbl_80135574;

TMatrix44 lbl_800CD9B0(1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
TMatrix44 lbl_800CD9F0(-1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
TMatrix44 lbl_800CDA30(1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
TMatrix44 lbl_800CDA70(-1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);

TClass *AGreatCarapace::GetClass() const { return &ms_oClass; }
TObject *AGreatCarapace::CreateTObject() { return (TObject *)new AGreatCarapace(); }
TObject *AGreatCarapace::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AGreatCarapace(); }
void AGreatCarapace::InitialiseClass() {}
void AGreatCarapace::DeinitialiseClass() {}
TClass AGreatCarapace::ms_oClass("AGreatCarapace", &AVisibleEntity::ms_oClass, AGreatCarapace::CreateTObject, AGreatCarapace::CreateTObjectInPlace,
                       AGreatCarapace::InitialiseClass, AGreatCarapace::DeinitialiseClass, 0x10000,
                       sizeof(AGreatCarapace), 16);

TVector4 lbl_800CDAE0[5] = {
    TVector4(60.5f, 2.7f, -18.0f, 1.0f),
    TVector4(59.5f, 2.7f, -7.0f, 1.0f),
    TVector4(59.0f, 2.7f, -11.0f, 1.0f),
    TVector4(59.5f, 2.7f, -15.0f, 1.0f),
    TVector4(60.5f, 2.7f, -4.0f, 1.0f),
};

struct TUnk7F0E8CA4Inner {
    TUINT8 m_aUnk00[0x24];
    TFLOAT m_fUnk24;
    TFLOAT m_fUnk28;
    TFLOAT m_fUnk2C;
    TUINT8 m_aUnk30[0x10];
    TUINT32 m_iUnk40;
    TUINT32 m_iUnk44;
    TUINT8 m_aUnk48[4];
    TUINT32 m_iUnk4C;
    TFLOAT m_fUnk50;
    TFLOAT m_fUnk54;
    TFLOAT m_fUnk58;
    TFLOAT m_fUnk5C;
    TFLOAT m_fUnk60;
    TFLOAT m_fUnk64;
    TUINT32 m_iUnk68;
    TUINT32 m_iUnk6C;
    TUINT32 m_iUnk70;
    TUINT8 m_aUnk74[0x80 - 0x74];
    TFLOAT m_fUnk80;
    TFLOAT m_fUnk84;
    TFLOAT m_fUnk88;
    TFLOAT m_fUnk8C;
    TFLOAT m_fUnk90;
};

struct TUnk7F0E8CA4Mid2 {
    TUINT8 m_aUnk[0x14];
    TUnk7F0E8CA4Inner *m_pUnk14;
};

struct TUnk7F0E8CA4Mid1 {
    TUINT8 m_aUnk[0x78];
    TUnk7F0E8CA4Mid2 *m_pUnk78;
};

class TUnk7F0E8CA4Mid1;

class TUnkRootData {
public:
    TUnk7F0E8CA4Mid1 *m_pUnk0;
    TINT m_iUnk04;
};

class TUnk7F0DD94CBase : public TUnkRootData {
public:
    virtual ~TUnk7F0DD94CBase();
};

class TUnk7F0DD94C : public TUnk7F0DD94CBase {
public:
    TUnk7F0DD94C() __asm__("fn_7F0DD94C");
    virtual ~TUnk7F0DD94C();
    TUINT8 m_aUnk0C[0x24 - 0x0C];
    TINT m_iUnk24;

    TBOOL fn_7F0DDA94(TFLOAT *a_pUnk1, TFLOAT *a_pUnk2, TINT a_iUnk) __asm__("fn_7F0DDA94");
    TBOOL fn_7F0DDB00(TFLOAT *a_pUnk1, TFLOAT *a_pUnk2, TINT a_iUnk) __asm__("fn_7F0DDB00");
    TFLOAT fn_7F0DDB6C() __asm__("fn_7F0DDB6C");
};

class TUnk7F0E8CA4 : public TUnk7F0DD94C {
public:
    TUnk7F0E8CA4();
    virtual ~TUnk7F0E8CA4();

    virtual void v1() __asm__("Unk7F0C4B8C__15AEnemyBehaviourf");
    virtual void v2() __asm__("Unk7F0C4B90__15AEnemyBehaviour");
    virtual void v3() __asm__("Unk7F0C4B94__C15AEnemyBehaviour");
    virtual void v4() __asm__("Unk7F0C4B9C__15AEnemyBehaviourP11ABaseEntityRC15AEntityIOPacket");
    virtual void v5() __asm__("OnScheduleStarted__15AEnemyBehaviouri");
    virtual void v6() __asm__("OnScheduleFinished__15AEnemyBehaviourii");
    virtual void v7() __asm__("SelectSchedule__15AEnemyBehaviour");
    virtual void v8() __asm__("UpdateEnvironment__15AEnemyBehaviour");
    virtual void v9() __asm__("OnDeath__15AEnemyBehaviour");
    virtual void v10() __asm__("SetSelectedEnemy__15AEnemyBehaviourP11ABaseEntity");
    virtual void v11() __asm__("IsEnemy__15AEnemyBehaviourP11ABaseEntity");
    virtual void v12() __asm__("ChooseAttack__12AAIBehaviourRC8TVector4ii");
    virtual void v13() __asm__("EntityGroundPosition__12AAIBehaviourP8TVector4fP12TUnk7F082750i");
    virtual void v14() __asm__("UpdateMemory__12AAIBehaviourf");
    virtual void v15() __asm__("CustomizedUpdateEnvironment__12AAIBehaviouri");
    virtual void v16() __asm__("OnEnemyInSight__15AEnemyBehaviourPQ212AAIBehaviour5Enemy");
    virtual void v17() __asm__("JustBeenAttacked__15AEnemyBehaviourP11ABaseEntity");
    virtual void v18() __asm__("BeenAttackedTimedout__12AAIBehaviour");
    virtual void v19() __asm__("GetLOSCollisionFunctor__15AEnemyBehaviour");
    virtual TFLOAT Unk7F0E8E8C() const;
    virtual TFLOAT Unk7F0E8EA0() const;
    virtual TFLOAT Unk7F0E8EB4() const;
    virtual void v23() __asm__("CalculateEnemyThreat__15AEnemyBehaviourPQ212AAIBehaviour5Enemyff");
    virtual void v24() __asm__("AddedNewEnemy__15AEnemyBehaviourPQ212AAIBehaviour5Enemy");
    virtual TBOOL Unk7F0E8D74(TFLOAT *a_pUnk1, TFLOAT *a_pUnk2, TINT a_iUnk);
    virtual TBOOL Unk7F0E8DE0(TFLOAT *a_pUnk1, TFLOAT *a_pUnk2, TINT a_iUnk);
    virtual TFLOAT Unk7F0E8E4C();
    virtual void v28() __asm__("GetAttackTypeForRanges__12AAIBehaviouri");
    virtual void v29() __asm__("GetAttackPoint__15AEnemyBehaviourP11ABaseEntityP8TVector4f");
    virtual void v30() __asm__("Unk7F0D0E74__15AEnemyBehaviourP11ABaseEntityi");
    virtual TUINT32 Unk7F0E8D4C() const;
    virtual void v32() __asm__("SelectEnemy__15AEnemyBehaviour");
    virtual TINT v33() __asm__("fn_7F0DD9B8");
    virtual TINT v34() __asm__("fn_7F0DD9F4");
    virtual void v35() __asm__("SelectAttackedSchedule__15AEnemyBehaviour");
    virtual TUINT32 Unk7F0E8D10() const;
    virtual TUINT32 Unk7F0E8D24() const;
    virtual TUINT32 Unk7F0E8D38() const;
    virtual void Unk7F0E8EDC(TFLOAT *a_pUnk1, TFLOAT *a_pUnk2, TFLOAT *a_pUnk3, TFLOAT *a_pUnk4, TFLOAT *a_pUnk5, TFLOAT *a_pUnk6);
    virtual TUINT32 Unk7F0E8D60() const;
    virtual void v41() __asm__("GetSituation__15AEnemyBehaviour");
    virtual TUINT32 Unk7F0E8EC8() const;

    TUINT8 m_aUnk[0xEC];
};

TUnk7F0E8CA4::TUnk7F0E8CA4() {}
TUnk7F0E8CA4::~TUnk7F0E8CA4() {}

TUINT32 TUnk7F0E8CA4::Unk7F0E8D10() const { return m_pUnk0->m_pUnk78->m_pUnk14->m_iUnk68; }
TUINT32 TUnk7F0E8CA4::Unk7F0E8D24() const { return m_pUnk0->m_pUnk78->m_pUnk14->m_iUnk6C; }
TUINT32 TUnk7F0E8CA4::Unk7F0E8D38() const { return m_pUnk0->m_pUnk78->m_pUnk14->m_iUnk70; }
TUINT32 TUnk7F0E8CA4::Unk7F0E8D4C() const { return m_pUnk0->m_pUnk78->m_pUnk14->m_iUnk40; }
TUINT32 TUnk7F0E8CA4::Unk7F0E8D60() const { return m_pUnk0->m_pUnk78->m_pUnk14->m_iUnk44; }

TBOOL TUnk7F0E8CA4::Unk7F0E8D74(TFLOAT *a_pUnk1, TFLOAT *a_pUnk2, TINT a_iUnk)
{
    if (a_iUnk == -1)
        a_iUnk = m_iUnk24;
    if (a_iUnk == 0) {
        *a_pUnk1 = m_pUnk0->m_pUnk78->m_pUnk14->m_fUnk80;
        *a_pUnk2 = m_pUnk0->m_pUnk78->m_pUnk14->m_fUnk84;
        return TTRUE;
    }
    return TUnk7F0DD94C::fn_7F0DDA94(a_pUnk1, a_pUnk2, a_iUnk);
}

TBOOL TUnk7F0E8CA4::Unk7F0E8DE0(TFLOAT *a_pUnk1, TFLOAT *a_pUnk2, TINT a_iUnk)
{
    if (a_iUnk == -1)
        a_iUnk = m_iUnk24;
    if (a_iUnk == 0) {
        *a_pUnk1 = m_pUnk0->m_pUnk78->m_pUnk14->m_fUnk88;
        *a_pUnk2 = m_pUnk0->m_pUnk78->m_pUnk14->m_fUnk8C;
        return TTRUE;
    }
    return TUnk7F0DD94C::fn_7F0DDB00(a_pUnk1, a_pUnk2, a_iUnk);
}

TFLOAT TUnk7F0E8CA4::Unk7F0E8E4C()
{
    if (m_iUnk24 == 0)
        return m_pUnk0->m_pUnk78->m_pUnk14->m_fUnk90;
    return TUnk7F0DD94C::fn_7F0DDB6C();
}

TFLOAT TUnk7F0E8CA4::Unk7F0E8E8C() const { return m_pUnk0->m_pUnk78->m_pUnk14->m_fUnk24; }
TFLOAT TUnk7F0E8CA4::Unk7F0E8EA0() const { return m_pUnk0->m_pUnk78->m_pUnk14->m_fUnk28; }
TFLOAT TUnk7F0E8CA4::Unk7F0E8EB4() const { return m_pUnk0->m_pUnk78->m_pUnk14->m_fUnk2C; }
TUINT32 TUnk7F0E8CA4::Unk7F0E8EC8() const { return m_pUnk0->m_pUnk78->m_pUnk14->m_iUnk4C; }

void TUnk7F0E8CA4::Unk7F0E8EDC(TFLOAT *a_pUnk1, TFLOAT *a_pUnk2, TFLOAT *a_pUnk3, TFLOAT *a_pUnk4, TFLOAT *a_pUnk5, TFLOAT *a_pUnk6)
{
    *a_pUnk1 = m_pUnk0->m_pUnk78->m_pUnk14->m_fUnk50;
    *a_pUnk2 = m_pUnk0->m_pUnk78->m_pUnk14->m_fUnk60;
    *a_pUnk3 = m_pUnk0->m_pUnk78->m_pUnk14->m_fUnk54;
    *a_pUnk4 = m_pUnk0->m_pUnk78->m_pUnk14->m_fUnk64;
    *a_pUnk5 = m_pUnk0->m_pUnk78->m_pUnk14->m_fUnk58;
    *a_pUnk6 = m_pUnk0->m_pUnk78->m_pUnk14->m_fUnk5C;
}

TUnkCarapacePart *AGreatCarapace::Unk7F0ECEE8() { return m_pUnk194; }
const TCHAR *AGreatCarapace::Unk7F0ECEF0() { return lbl_80135574; }

void AGreatCarapace::Unk7F0EB68C(void *a_pCaller, AEntityIOPacket *a_pPacket)
{
    TINT iUnk = a_pPacket->m_iUnk0;
    if (iUnk == 0xA) {
        Unk7F0EC19C();
    } else if (iUnk == 1) {
        Unk7F0CC2B0(TTRUE);
        m_iUnk134 = iUnk;
    }
}

void AGreatCarapace::Unk7F0EC67C(TStage *a_pStage)
{
    AEntityIOPacket oPacket;
    oPacket.m_iUnk0 = 6;
    oPacket.m_pUnk4 = &m_aUnk1880[0];
    a_pStage->m_pEntity->Unk7F0C2938(this, oPacket);
}
class TUnk7F0E8F68 {
public:
    TUINT8 m_aUnk0[8];

    void Unk7F0E8FD4();
    void UnkBase() __asm__("fn_7F0DDD28");
};

void TUnk7F0E8F68::Unk7F0E8FD4() { UnkBase(); }

void AGreatCarapace::Unk7F0EA6F0() {}
void AGreatCarapace::Unk7F0ECC64() {}

TBOOL AGreatCarapace::Unk7F0EC328()
{
    for (TINT i = 0; i < 7; i++) {
        if (m_aStages[i].m_fUnk4 <= 0.0f)
            continue;
        return TTRUE;
    }
    return TFALSE;
}

TBOOL AGreatCarapace::Unk7F0EC364()
{
    for (TINT i = 0; i < 7; i++) {
        if ((m_aStages[i].m_uiFlags10 & 1) == 0 ||
            (m_aStages[i].m_uiFlagsE0 & 1) == 0 ||
            (m_aStages[i].m_uiFlags1B0 & 1) == 0)
            return TTRUE;
    }
    return TFALSE;
}

AGreatCarapace::TStage *AGreatCarapace::Unk7F0EC6D0()
{
    for (TINT i = 0; i < 7; i++) {
        if (m_aStages[i].m_iUnk0 == 0)
            return &m_aStages[i];
    }
    return TNULL;
}

TBOOL AGreatCarapace::Unk7F0EC700(TINT a_iUnk)
{
    for (TINT i = 0; i < 7; i++) {
        if ((TINT)m_aStages[i].m_iUnk0 == a_iUnk)
            return TTRUE;
    }
    return TFALSE;
}
