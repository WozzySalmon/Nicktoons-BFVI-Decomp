// Registers class AWildBoar.
// Partly decompiled: some class layouts may still be placeholders of the right size.
#include <new>
#include "toshi/TObject.h"
#include "toshi/TRandom.h"
#include "toshi/TSingleton.h"
#include "toshi/TVector4.h"
#include "toshi/TMath.h"
#include "game/ARandom.h"
#include "game/TUnk7F0BE9A4.h"

class AWildBoar;

extern TVector4 lbl_800CFFF0 __asm__("_8TVector4.VEC_ZERO");
extern const TVector4 lbl_800D0040 __asm__("_8TVector4.VEC_NEGY");

class TUnk7F142298 {
public:
    TUnk7F142298(AWildBoar *a_pOwner) __asm__("fn_7F142298");

    TUINT8 m_aUnk[0xF0];
};

class TUnk7F1424D4 {
public:
    TUnk7F1424D4(AWildBoar *a_pOwner) __asm__("fn_7F1424D4");

    TUINT8 m_aUnk[0x50];
};

struct TUnk7F140DF0Sub {
    TUINT8 m_aUnk00[0x4];
    TINT m_iUnk04;
    TINT m_iUnk08;
    TUINT8 m_aUnk0C[0x4];
    TFLOAT m_fUnk10;
    TFLOAT m_fUnk14;
    TFLOAT m_fUnk18;
    TFLOAT m_fUnk1C;
    TFLOAT m_fUnk20;
    TINT m_iUnk24;
    TUINT8 m_aUnk28[0x4];
    TFLOAT m_fUnk2C;
    TUINT8 m_aUnk30[0x10];
    TINT m_iUnk40;
    TINT m_iUnk44;
    TFLOAT m_fUnk48;
    TFLOAT m_fUnk4C;
    TFLOAT m_fUnk50;
    TFLOAT m_fUnk54;
};

struct TUnk7F140DF0Ref {
    TUINT8 m_aUnk00[0x14];
    TUnk7F140DF0Sub *m_pUnk14;
};

class AEnemy : public TObject {
public:
    virtual ~AEnemy();
    virtual void Unk7F0D9E14(TFLOAT a_fDeltaTime) __asm__("Unk7F0C210C__6AEnemyf");
    virtual void Unk7F0CCCF0() __asm__("Unk7F0C27F0__6AEnemyi");
    virtual void Unk7F141710() __asm__("Unk7F0C211C__6AEnemy");
    virtual void Unk7F0CC7CC() __asm__("Unk7F0C27F4__6AEnemy");
    virtual void Unk7F0C2130() __asm__("Destroy__11ABaseEntity");
    virtual void Unk7F0CC7D0() __asm__("Unk7F0C27F8__6AEnemy");
    virtual void Unk7F0C23A4() __asm__("fn_7F0C23A4");
    virtual void Unk7F0C27FC() __asm__("fn_7F0C27FC");
    virtual void Unk7F0CCBB0(TBOOL a_bUnk) __asm__("Unk7F0C2808__6AEnemyi");
    virtual void Unk7F0C4280(const TVector4 &a_rVec) __asm__("fn_7F0C4280");
    virtual void Unk7F0C2870() __asm__("fn_7F0C2870");
    virtual void Unk7F0C289C() __asm__("fn_7F0C289C");
    virtual void Unk7F0CC3F0() __asm__("fn_7F0CC3F0");
    virtual void *Unk7F0CC3F8() __asm__("fn_7F0CC3F8");
    virtual void Unk7F0C4A00() __asm__("Unk7F0C4A00__11ACharEntity");
    virtual void *Unk7F0CC400() __asm__("fn_7F0CC400");
    virtual void Unk7F1419EC(TINT a_iUnk, TINT *a_pState) __asm__("HandleEntityIO__6AEnemyP11ABaseEntityRC15AEntityIOPacket");
    virtual void Unk7F0C457C() __asm__("fn_7F0C457C");
    virtual void Unk7F0C296C() __asm__("OnTouched__11ABaseEntityPvN21");
    virtual void Unk7F0CC1B8() __asm__("fn_7F0CC1B8");
    virtual void *Unk7F0C4A08() __asm__("Unk7F0C4A08__11ACharEntity");
    virtual void Unk7F0C4A10() __asm__("Unk7F0C4A10__11ACharEntity");
    virtual void Unk7F0CE2BC() __asm__("Unk7F0C2988__6AEnemy");
    virtual void Unk7F0CED54() __asm__("Unk7F0C2284__6AEnemyG8TVector4");
    virtual void Unk7F0C29C4() __asm__("fn_7F0C29C4");
    virtual void Unk7F0C2990() __asm__("Unk7F0C2990__11ABaseEntity");
    virtual void Unk7F0C2998() __asm__("Unk7F0C2998__11ABaseEntity");
    virtual void Unk7F0C29A0() __asm__("fn_7F0C29A0");
    virtual void Unk7F0CF084() __asm__("Unk7F0C29AC__6AEnemy");
    virtual void Unk7F0CF08C() __asm__("Unk7F0C29B4__6AEnemy");
    virtual void Unk7F0C22DC() __asm__("fn_7F0C22DC");
    virtual void Unk7F0DA12C(TINT a_iUnk) __asm__("Unk7F0C29BC__6AEnemyi");
    virtual void Unk7F0D9F88(TINT a_iUnk) __asm__("Unk7F0C29C0__6AEnemyi");
    virtual void Unk7F0CC408() __asm__("fn_7F0CC408");
    virtual TINT Unk7F141928() = 0;
    virtual void *Unk7F0C49F0() __asm__("Unk7F0C49F0__11ACharEntity");
    virtual void *Unk7F0C49F8() __asm__("Unk7F0C49F8__11ACharEntity");
    virtual TUnk7F0BE9A4 *Unk7F0C4848() __asm__("Unk7F0C4848__11ACharEntity");
    virtual TFLOAT Unk7F1419A8() __asm__("Unk7F0C4A1C__11ACharEntity");
    virtual TFLOAT Unk7F141948() __asm__("Unk7F0C4A28__11ACharEntity");
    virtual TFLOAT Unk7F14197C() __asm__("Unk7F0C4A34__11ACharEntity");
    virtual TFLOAT Unk7F1419D0() __asm__("GetFleeRange__6AEnemy");
    virtual void Unk7F0D9E90(TINT a_iUnk) __asm__("StartStatesForTask__6AEnemyi");
    virtual void Unk7F0C4A4C() __asm__("Unk7F0C4A4C__11ACharEntity");
    virtual void Unk7F0C3DF0() __asm__("HandleTaskFailed__11ACharEntityi");
    virtual void Unk7F0C3E38() __asm__("HandleTaskFinished__11ACharEntityii");
    virtual TINT Unk7F141938() = 0;
    virtual TINT Unk7F142230() __asm__("Unk7F0C4A5C__11ACharEntity");
    virtual void Unk7F142160(TINT a_iUnk, void *a_pUnk) __asm__("fn_7F0C431C");
    virtual void Unk7F0CD290(TINT a_iState) __asm__("OnRecoil__6AEnemyi");
    virtual void Unk7F141898() = 0;
    virtual void Unk7F1418E0() = 0;
    virtual void Unk7F0C2F78() __asm__("fn_7F0C2F78");
    virtual void Unk7F0C3440(TFLOAT a_f1, TINT a_i1, TINT a_i2, TFLOAT a_f2, TFLOAT a_f3,
                              TINT a_i3, TINT a_i4, TFLOAT a_f4, TFLOAT a_f5) __asm__("fn_7F0C3440");
    virtual void Unk7F0CE280() __asm__("CanHit__6AEnemyP11ABaseEntity");
    virtual void Unk7F0C3174() __asm__("fn_7F0C3174");
    virtual void Unk7F0D9F10() __asm__("UpdateCurrentStateTask__6AEnemyf");
    virtual void Unk7F0CE6C0() __asm__("UpdateFacing__6AEnemyf");
    virtual void Unk7F0C3F20() __asm__("fn_7F0C3F20");
    virtual void Unk7F0C3F50() __asm__("fn_7F0C3F50");
    virtual void Unk7F0CD31C() __asm__("UpdateKnock__6AEnemyf");
    virtual TFLOAT Unk7F1419E0() __asm__("Unk7F0C4A88__11ACharEntity");
    virtual void Unk7F0C4A94() __asm__("Unk7F0C4A94__11ACharEntity");
    virtual void Unk7F0CE4F0() __asm__("InitIdleState__6AEnemy");
    virtual TINT Unk7F141F84() __asm__("UpdateIdleState__6AEnemyf");
    virtual void Unk7F0CE5BC() __asm__("InitFidgetState__6AEnemy");
    virtual void Unk7F0CE5E0() __asm__("UpdateFidgetState__6AEnemyf");
    virtual void Unk7F141DC4() __asm__("InitMoveState__6AEnemy");
    virtual void Unk7F0CF0CC() __asm__("UpdateMoveState__6AEnemyf");
    virtual void Unk7F0C4ABC() __asm__("Unk7F0C4ABC__11ACharEntity");
    virtual void Unk7F0C4AC0() __asm__("Unk7F0C4AC0__11ACharEntity");
    virtual void Unk7F0C3380() __asm__("fn_7F0C3380");
    virtual void Unk7F0C33BC() __asm__("fn_7F0C33BC");
    virtual void Unk7F0C4AC8() __asm__("Unk7F0C4AC8__11ACharEntity");
    virtual void Unk7F0C4ACC() __asm__("Unk7F0C4ACC__11ACharEntity");
    virtual void Unk7F0CE758() __asm__("InitDeathState__6AEnemy");
    virtual void Unk7F0CE7B0() __asm__("UpdateDeathState__6AEnemyf");
    virtual TINT Unk7F142238() = 0;
    virtual void Unk7F0D9D4C(void *a_pUnk1, TBOOL a_bUnk2) __asm__("SetActive__6AEnemyii");
    virtual TBOOL Unk7F0D9E54() __asm__("IsInvulnerable__6AEnemy");
    virtual void Unk7F0CE208() __asm__("OnDeath__6AEnemyRC15AEntityIOPacket");
    virtual void Unk7F0CF094() __asm__("Unk85__6AEnemy");
    virtual TINT Unk7F1419B8() __asm__("GetMaxTasks__6AEnemy");
    virtual void Unk7F0CF0A0() __asm__("GetLeaderRange__6AEnemy");
    virtual void Unk7F0CED44() __asm__("GetFidgetFreq__6AEnemy");
    virtual void Unk7F0CE184() __asm__("Unk89__6AEnemyP11ABaseEntity");
    virtual void Unk7F0CF0AC() __asm__("TakeDamage__6AEnemyi");
    virtual void Unk7F0CF0BC() __asm__("Unk91__6AEnemy");
    virtual void Unk7F0CF0C4() __asm__("CanChangeEnemy__6AEnemy");
    virtual void Unk7F0CCE74() __asm__("OnInactiveTimeOut__6AEnemy");
    virtual void Unk7F0CCC30() __asm__("UpdateLowLOD__6AEnemyf");
    virtual void Unk7F0CCC80() __asm__("UpdateMediumLOD__6AEnemyf");
    virtual void Unk7F0CE580() __asm__("InitTask12State__6AEnemy");
    virtual void Unk7F0CE5A4() __asm__("UpdateTask12State__6AEnemyf");
    virtual void Unk7F0CF0D4() __asm__("InitTask31State__6AEnemy");
    virtual void Unk7F0CF0D8() __asm__("UpdateTask31State__6AEnemyf");
    virtual void Unk7F141F8C() __asm__("InitTask28State__6AEnemy");
    virtual TBOOL Unk7F141FB0() __asm__("UpdateTask28State__6AEnemyf");
    virtual void Unk7F0CF0EC() __asm__("InitTask34State__6AEnemy");
    virtual void Unk7F0CF0F0() __asm__("UpdateTask34State__6AEnemyf");
    virtual void Unk7F0CF0F8() __asm__("Unk104__6AEnemyf");
    virtual void Unk7F0CEB54() __asm__("InitFallState__6AEnemy");
    virtual void Unk7F0CEB78() __asm__("UpdateFallState__6AEnemyf");
    virtual void Unk7F0CD4FC() __asm__("StartJump__6AEnemyRC8TVector4i");
    virtual void Unk7F0CF0FC() __asm__("GetJumpSpeed__6AEnemy");
    virtual void Unk7F0CF108() __asm__("GetJumpMin__6AEnemy");
    virtual void Unk7F0CF114() __asm__("GetJumpMax__6AEnemy");
    virtual void Unk7F0CF120() __asm__("GetJumpExtra__6AEnemy");
    virtual void Unk7F0CF12C() __asm__("Unk112__6AEnemyP11ABaseEntity");
    virtual void Unk7F0CF134() __asm__("Unk113__6AEnemy");
    virtual TFLOAT Unk7F1419C0() __asm__("GetWidthScale__6AEnemy");
    virtual void Unk7F0CE474(TFLOAT a_fUnk) __asm__("SetAlpha__6AEnemyf");
    virtual void Unk7F0CEC04() __asm__("CanPlayFallSchedule__6AEnemy");
    virtual void Unk7F0CF138() __asm__("Unk117__6AEnemyR8TVector4i");
    virtual void Unk7F0CF140() __asm__("Unk118__6AEnemy");

    void SetState(TINT a_iState) __asm__("fn_7F0C2090");
    TBOOL Unk7F0C21CC() __asm__("fn_7F0C21CC");
    void Unk7F0CC808() __asm__("ReleaseToWrapper__6AEnemy");
    TVector4 Unk7F0CEE68() __asm__("GetPathPoint__6AEnemy");
    TBOOL Unk7F0CEF48() __asm__("IsAtLastPathPoint__6AEnemy");

    static TClass ms_oClass;
};

class AWildBoar : public AEnemy {
    TDECLARE_CLASS();

public:
    virtual ~AWildBoar();
    virtual void Unk7F0D9E14(TFLOAT a_fDeltaTime);
    virtual void Unk7F141710();
    virtual void Unk7F0CC7D0() __asm__("fn_7F14181C");
    virtual void Unk7F1419EC(TINT a_iUnk, TINT *a_pState);
    virtual void Unk7F0D9F88(TINT a_iUnk);
    virtual TINT Unk7F141928();
    virtual TFLOAT Unk7F1419A8();
    virtual TFLOAT Unk7F141948();
    virtual TFLOAT Unk7F14197C();
    virtual TFLOAT Unk7F1419D0();
    virtual TINT Unk7F141938();
    virtual TINT Unk7F142230();
    virtual void Unk7F142160(TINT a_iUnk, void *a_pUnk);
    virtual void Unk7F141898();
    virtual void Unk7F1418E0();
    virtual TFLOAT Unk7F1419E0();
    virtual TINT Unk7F141F84();
    virtual void Unk7F141DC4();
    virtual void Unk7F0CF0CC() __asm__("fn_7F141DE8");
    virtual TINT Unk7F142238();
    virtual void Unk7F0D9D4C(void *a_pUnk1, TBOOL a_bUnk2) __asm__("fn_7F141730");
    virtual TINT Unk7F1419B8();
    virtual void Unk7F141F8C();
    virtual TBOOL Unk7F141FB0();
    virtual TFLOAT Unk7F1419C0();

    AWildBoar() __asm__("fn_7F141674");
    void Unk7F142104() __asm__("fn_7F142104");

    TUINT8 m_aUnk04[0x8];
    TINT16 m_iUnk0C;
    TUINT8 m_aUnk0E[0x32];
    TVector4 m_vUnk40;
    TUINT8 m_aUnk50[0x4];
    TFLOAT m_fUnk54;
    TUINT8 m_aUnk58[0x18];
    TUINT32 *m_pUnk70;
    TUINT8 m_aUnk74[0x4];
    TUnk7F140DF0Ref *m_pUnk78;
    TUINT8 m_aUnk7C[0x15C - 0x7C];
    TUnk7F142298 *m_pUnk15C;
    TUnk7F1424D4 *m_pUnk160;
    TUINT8 m_aUnk164[0x1F0 - 0x164];
    TFLOAT m_fUnk1F0;
    TFLOAT m_fUnk1F4;
    TFLOAT m_fUnk1F8;
    TFLOAT m_fUnk1FC;
    TINT m_iUnk200;
    TINT m_iUnk204;
    TFLOAT m_fUnk208;
};

TClass *AWildBoar::GetClass() const { return &ms_oClass; }
TObject *AWildBoar::CreateTObject() { return (TObject *)new AWildBoar(); }
TObject *AWildBoar::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AWildBoar(); }
void AWildBoar::InitialiseClass() {}
void AWildBoar::DeinitialiseClass() {}
TClass AWildBoar::ms_oClass("AWildBoar", &AEnemy::ms_oClass, AWildBoar::CreateTObject, AWildBoar::CreateTObjectInPlace,
                       AWildBoar::InitialiseClass, AWildBoar::DeinitialiseClass, 0x10000,
                       sizeof(AWildBoar), 16);

AWildBoar::~AWildBoar() {}

TINT AWildBoar::Unk7F141928()
{
    return m_pUnk78->m_pUnk14->m_iUnk04;
}

TINT AWildBoar::Unk7F141938()
{
    return m_pUnk78->m_pUnk14->m_iUnk08;
}

TFLOAT AWildBoar::Unk7F1419A8()
{
    return m_pUnk78->m_pUnk14->m_fUnk10;
}

TINT AWildBoar::Unk7F1419B8()
{
    return 0;
}

TFLOAT AWildBoar::Unk7F1419C0()
{
    return m_pUnk78->m_pUnk14->m_fUnk20;
}

TFLOAT AWildBoar::Unk7F1419D0()
{
    return m_pUnk78->m_pUnk14->m_fUnk14;
}

TFLOAT AWildBoar::Unk7F1419E0()
{
    return 0.0f;
}

TINT AWildBoar::Unk7F141F84()
{
    return 1;
}

TINT AWildBoar::Unk7F142230()
{
    return 0;
}

TINT AWildBoar::Unk7F142238()
{
    return 0x16;
}

void AWildBoar::Unk7F141710()
{
    AEnemy::Unk7F141710();
}

void AWildBoar::Unk7F1419EC(TINT a_iUnk, TINT *a_pState)
{
    if (*a_pState == 5 || *a_pState == 7) {
        if (m_fUnk1FC > 0.0f)
            return;
        m_fUnk1FC = 2.5f;
    }
    AEnemy::Unk7F1419EC(a_iUnk, a_pState);
}

TFLOAT AWildBoar::Unk7F14197C()
{
    return m_pUnk78->m_pUnk14->m_fUnk18 * (1.0f - m_fUnk1F4) + m_pUnk78->m_pUnk14->m_fUnk1C * m_fUnk1F4;
}

TFLOAT AWildBoar::Unk7F141948()
{
    return Unk7F14197C();
}

void AWildBoar::Unk7F142160(TINT a_iUnk, void *a_pUnk)
{
    Unk7F0CD290(1);
}

void AWildBoar::Unk7F141898()
{
    m_pUnk15C = new TUnk7F142298(this);
}

void AWildBoar::Unk7F1418E0()
{
    m_pUnk160 = new TUnk7F1424D4(this);
}

void AWildBoar::Unk7F141DC4()
{
    SetState(3);
}

void AWildBoar::Unk7F141F8C()
{
    SetState(0x12);
}

TBOOL AWildBoar::Unk7F141FB0()
{
    return AEnemy::Unk7F0C21CC();
}

TVector4 &Fn7F140DF0(TVector4 &a_rOut, const TVector4 *a_pcBox, TINT a_iUnk1, TINT a_iUnk2, TFLOAT a_fUnk1, TFLOAT a_fUnk2) __asm__("fn_7F140DF0");
TVector4 &Fn7F140DF0(TVector4 &a_rOut, const TVector4 *a_pcBox, TINT a_iUnk1, TINT a_iUnk2, TFLOAT a_fUnk1, TFLOAT a_fUnk2)
{
    TVector4 oVec;
    TRandom *pRandom = &ARandom::GetSingleton()->m_oRandom;
    oVec = lbl_800CFFF0;

    TFLOAT fMin = a_fUnk1 / a_iUnk2;
    TFLOAT fMax = a_fUnk1 / a_iUnk1;
    oVec.x = ((fMax - fMin) * pRandom->GetFloat() + fMin) * a_pcBox->x;

    fMin = -a_fUnk2;
    fMax = -a_fUnk2 / a_iUnk1;
    oVec.y = (fMax - fMin) * pRandom->GetFloat() + fMin;

    pRandom->GetFloat();
    oVec.z = a_pcBox->z;

    a_rOut = oVec;
    return a_rOut;
}

TVector4 Fn7F141030(TINT a_iUnk1, TFLOAT a_fUnk1, TFLOAT a_fUnk2, TINT a_iUnk2) __asm__("fn_7F141030");
TVector4 Fn7F141030(TINT a_iUnk1, TFLOAT a_fUnk1, TFLOAT a_fUnk2, TINT a_iUnk2)
{
    TVector4 oVec = lbl_800CFFF0;
    TRandom *pRandom = &ARandom::GetSingleton()->m_oRandom;
    TFLOAT fMin, fMax;

    if (pRandom->GetInt(2) == 0) {
        fMin = -a_fUnk1 / a_iUnk1;
        fMax = -a_fUnk1 / a_iUnk2;
    } else {
        fMin = a_fUnk1 / a_iUnk2;
        fMax = a_fUnk1 / a_iUnk1;
    }
    oVec.x = (fMax - fMin) * pRandom->GetFloat() + fMin;

    fMin = -a_fUnk2;
    fMax = -a_fUnk2 / a_iUnk1;
    oVec.y = (fMax - fMin) * pRandom->GetFloat() + fMin;

    if (pRandom->GetInt(2) == 0) {
        fMin = -a_fUnk1 / a_iUnk1;
        fMax = -a_fUnk1 / a_iUnk2;
    } else {
        fMin = a_fUnk1 / a_iUnk2;
        fMax = a_fUnk1 / a_iUnk1;
    }
    oVec.z = (fMax - fMin) * pRandom->GetFloat() + fMin;

    return oVec;
}

void AWildBoar::Unk7F0D9E14(TFLOAT a_fDeltaTime)
{
    AEnemy::Unk7F0D9E14(a_fDeltaTime);
    if (m_fUnk1FC > 0.0f)
        m_fUnk1FC -= a_fDeltaTime;
    if ((*m_pUnk70 & 0xE00) != 0x800 && m_iUnk0C != 0x12) {
        if (m_fUnk1F8 < m_pUnk78->m_pUnk14->m_fUnk2C)
            m_fUnk1F8 += a_fDeltaTime;
        else
            Unk7F0CC808();
        return;
    }
    m_fUnk1F8 = 0.0f;
    if (m_iUnk0C == 3) {
        Unk7F0C3440(0.0f, 6, 0x1d, m_pUnk78->m_pUnk14->m_fUnk48, m_pUnk78->m_pUnk14->m_fUnk4C,
                    m_pUnk78->m_pUnk14->m_iUnk40, m_pUnk78->m_pUnk14->m_iUnk44, m_fUnk54 * 2.0f, 0.0f);
        if (Unk7F0CEF48()) {
            if (m_fUnk208 == -1.0f) {
                m_fUnk208 = TVector4::Distance(m_vUnk40, Unk7F0CEE68());
            } else {
                TFLOAT fRatio = TVector4::Distance(m_vUnk40, Unk7F0CEE68()) / m_fUnk208;
                fRatio = TMath::Max(0.0f, fRatio);
                fRatio = TMath::Min(1.0f, fRatio);
                Unk7F0CE474(fRatio);
            }
        }
    }
}

void AWildBoar::Unk7F0D9F88(TINT a_iUnk)
{
    switch (a_iUnk) {
    case 3:
        if (m_iUnk200 < m_pUnk78->m_pUnk14->m_iUnk24)
            m_fUnk1F0 = 0.0f;
        AEnemy::Unk7F0D9F88(3);
        break;
    case 4:
        if (m_iUnk204 == 0) {
            Unk7F142104();
            m_iUnk204 = 1;
        }
        {
            TUnk7F0BE9A4 *pObj = Unk7F0C4848();
            TVector4 vDir = lbl_800D0040 * m_pUnk78->m_pUnk14->m_fUnk54;
            pObj->Launch(vDir, 0.0f, 0.0f, TTRUE);
        }
        AEnemy::Unk7F0D9F88(4);
        break;
    case 0x12:
        m_fUnk1FC = 2.5f;
        {
            TUnk7F0BE9A4 *pObj = Unk7F0C4848();
            TVector4 vDir = lbl_800D0040 * m_pUnk78->m_pUnk14->m_fUnk50;
            pObj->Launch(vDir, 0.0f, 0.0f, TTRUE);
        }
        break;
    default:
        AEnemy::Unk7F0D9F88(a_iUnk);
        break;
    }
}
