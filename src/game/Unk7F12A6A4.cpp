#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TObject.h"
#include "toshi/TMatrix44.h"
#include "toshi/TVector4.h"

class TUnk7F069E78 {
public:
    TBOOL Unk7F0C8D90(TINT *a_pOut, const TCHAR *a_szName) __asm__("Unk7F0C8D90__12TUnk7F069E78PiPCc");
    TBOOL Unk7F0C8E44(TFLOAT *a_pOut, const TCHAR *a_szName) __asm__("Unk7F0C8E44__12TUnk7F069E78PfPCc");
    TBOOL Unk7F0C910C(const TCHAR **a_ppOut, const TCHAR *a_szName) __asm__("Unk7F0C910C__12TUnk7F069E78PPCcPCc");
};

class TAnimation {
public:
    TINT GetNode(const TCHAR *a_szName) __asm__("fn_7F0269B4");
};

class TModelInstance {
public:
    TUINT8 m_aUnk00[0xc];
    TAnimation *m_pAnimation;
};

class TUnk7F0CB7D4 {
public:
    void *m_pUnk0;
    virtual ~TUnk7F0CB7D4();
    virtual void Unk7F0C23A4(TUnk7F069E78 *a_pUnk) __asm__("fn_7F0CAA80");
    virtual void Unk7F0C27F4() __asm__("Unk7F0CAAF0__5AProp");
    virtual void Unk7F0CBAC4(void *a_pUnk) __asm__("fn_7F0CBAC4");
    virtual void Unk7F0CBC24() __asm__("fn_7F0CBC24");
    virtual TBOOL Unk7F0CBD18() __asm__("fn_7F0CBD18");
};

class AVisibleEntity : public TObject {
public:
    virtual ~AVisibleEntity();
    virtual void Unk7F0CC0A4(TFLOAT a_fUnk) __asm__("Unk7F0CB0C4__5APropf");
    virtual void Unk7F0CC204(TINT a_iUnk) __asm__("fn_7F0CC204");
    virtual void Unk7F0CBEE0() __asm__("Unk7F0CAA60__5AProp");
    virtual void Unk7F0C27F4() __asm__("Unk7F0CAAF0__5AProp");
    virtual void Unk7F0C2130() __asm__("Destroy__11ABaseEntity");
    virtual void Unk7F0C27F8() __asm__("OnDataLoad__11ABaseEntity");
    virtual void Unk7F0C23A4(TUnk7F069E78 *a_pUnk) __asm__("fn_7F0CAA80");
    virtual void Unk7F0C27FC() __asm__("fn_7F0C27FC");
    virtual void Unk7F0CC2B0(TBOOL a_bUnk) __asm__("fn_7F0CC2B0");
    virtual void Unk7F0C2838(const TVector4 &a_rcVec) __asm__("fn_7F0CAD70");
    virtual void Unk7F0C2870() __asm__("fn_7F0C2870");
    virtual void Unk7F0C289C(const TMatrix44 &a_rcMatrix) __asm__("fn_7F0CAF30");
    virtual TModelInstance *Unk7F0CC3F0() __asm__("fn_7F0CC3F0");
    virtual void Unk7F0CC3F8() __asm__("fn_7F0CC3F8");
    virtual void Unk7F0C2928() __asm__("Unk7F0C2928__11ABaseEntity");
    virtual void Unk7F0CC400() __asm__("fn_7F0CC400");
    virtual void Unk7F0C2938(void *a_pUnk, void *a_pUnk2) __asm__("HandleEntityIO__11ABaseEntityP11ABaseEntityRC15AEntityIOPacket");
    virtual void Unk7F0C293C() __asm__("fn_7F0C293C");
    virtual void Unk7F0C296C() __asm__("OnTouched__11ABaseEntityPvN21");
    virtual void Unk7F0CC1B8() __asm__("fn_7F0CC1B8");
    virtual void *Unk7F0C2974() __asm__("Unk7F0CB45C__5AProp");
    virtual void Unk7F0C297C() __asm__("fn_7F0C297C");
    virtual void Unk7F0C2988() __asm__("Unk7F0C2988__11ABaseEntity");
    virtual void Unk7F0C2284() __asm__("Unk7F0CACCC__5APropG8TVector4");
    virtual void Unk7F0C29C4() __asm__("fn_7F0CAEA8");
    virtual TBOOL Unk7F0C2990() __asm__("Unk7F0C2990__11ABaseEntity");
    virtual void Unk7F0C2998() __asm__("Unk7F0C2998__11ABaseEntity");
    virtual void Unk7F0C29A0() __asm__("fn_7F0C29A0");
    virtual void Unk7F0C29AC() __asm__("Unk7F0C29AC__11ABaseEntity");
    virtual TINT Unk7F0C29B4() __asm__("Unk7F0CB46C__5AProp");
    virtual TBOOL Unk7F0C22DC() __asm__("fn_7F0C22DC");
    virtual void Unk7F0C29BC() __asm__("OnLeaveState__11ABaseEntityi");
    virtual void Unk7F0C29C0() __asm__("OnEnterState__11ABaseEntityi");
    virtual void Unk7F0CC408() __asm__("fn_7F0CC408");
    virtual TINT Unk7F0C29C8() __asm__("Unk7F0CB464__5AProp");

    TUINT8 m_aUnk04[0x3c];
    TVector4 m_oPos40;
    TUINT8 m_aUnk50[0x18];
    TFLOAT m_fUnk68;
    TUINT8 m_aUnk6C[4];
    TUnk7F0CB7D4 *m_pUnk70;
    TUINT8 m_aUnk74[0xac];
};

class TUnk7F13509CData {
public:
    TUINT8 m_aUnk[0x8c];
    TINT m_iUnk8C;
};

class AProp : public AVisibleEntity, public TUnk7F0CB7D4 {
public:
    static TClass ms_oClass;

    AProp() __asm__("__5AProp");
    virtual ~AProp();

    virtual void Unk7F0CC0A4(TFLOAT a_fUnk) __asm__("Unk7F0CB0C4__5APropf");
    virtual void Unk7F0CBEE0() __asm__("Unk7F0CAA60__5AProp");
    virtual void Unk7F0C27F4() __asm__("Unk7F0CAAF0__5AProp");
    virtual void Unk7F0C23A4(TUnk7F069E78 *a_pUnk) __asm__("fn_7F0CAA80");
    virtual void Unk7F0C2838(const TVector4 &a_rcVec) __asm__("fn_7F0CAD70");
    virtual void Unk7F0C289C(const TMatrix44 &a_rcMatrix) __asm__("fn_7F0CAF30");
    virtual TUnk7F13509CData *Unk7F0C2974() __asm__("Unk7F0CB45C__5AProp");
    virtual void Unk7F0C2284() __asm__("Unk7F0CACCC__5APropG8TVector4");
    virtual void Unk7F0C29C4() __asm__("fn_7F0CAEA8");
    virtual TINT Unk7F0C29B4() __asm__("Unk7F0CB46C__5AProp");
    virtual TINT Unk7F0C29C8() __asm__("Unk7F0CB464__5AProp");
    virtual void Unk7F0CAB14();

    TINT Unk7F0CB0E4(const TCHAR *a_szName) __asm__("fn_7F0CB0E4");
    void Unk7F0CB134(TINT a_iAnim, TFLOAT a_f1, TFLOAT a_f2, TFLOAT a_f3, TFLOAT a_f4) __asm__("fn_7F0CB134");
    void Unk7F0C2134(TINT a_iUnk) __asm__("fn_7F0C2134");

    TUINT8 m_aUnk128[0xc];
    TINT m_iUnk134;
    TUINT8 m_aUnk138[8];
};

class APropTurretBase : public AVisibleEntity {
public:
    APropTurretBase() {}
    APropTurretBase(const TCHAR *a_pName) __asm__("fn_7F12C444");
    virtual ~APropTurretBase() {}

    TVector4 &Unk7F12C4C4() __asm__("fn_7F12C4C4");

    void *m_pUnk120;
    TUINT8 m_aUnk124[0xc];
    TVector4 m_vUnk130;
};

struct TUnk7F12A6A4Target {
    TUINT8 m_aUnk00[0x54];
    TFLOAT m_fUnk54;
    TUINT8 m_aUnk58[0x10];
    TFLOAT m_fUnk68;
};

extern TVector4 lbl_800CFFF0 __asm__("_8TVector4.VEC_ZERO");
extern TFLOAT lbl_800686A4;
extern TFLOAT lbl_800686A8;
extern TFLOAT lbl_800686AC;
extern TFLOAT lbl_800686D4;
extern TFLOAT lbl_800686D8;
extern TFLOAT lbl_800686DC;
extern TFLOAT lbl_800686E0;
extern TFLOAT lbl_800686E8;
extern TFLOAT lbl_800686EC;
extern TFLOAT lbl_800686F0;
extern TFLOAT lbl_800686F4;
extern TFLOAT lbl_800686F8;
extern TFLOAT lbl_800686FC;
extern TFLOAT lbl_80136CAC;
extern TINT lbl_8007D604[];
extern TBOOL lbl_801362CC;

class APropTurret : public AProp {
    TDECLARE_CLASS();

public:
    APropTurret() __asm__("fn_7F12A714");
    virtual ~APropTurret();

    virtual void Unk7F12AC48(TFLOAT a_fDelta);
    virtual void Unk7F12A8CC(TUnk7F069E78 *a_pProperties);
    virtual void Unk7F12BF5C(TBOOL a_bVisible) __asm__("fn_7F12BF5C");
    virtual void Unk7F12B3F8(const TVector4 &a_rcVec) __asm__("fn_7F12B3F8");

    void Unk7F12AD44(TFLOAT a_fDelta);
    void Unk7F12B464(const TVector4 &a_rcVec);
    void Unk7F12BA5C(TFLOAT a_fDelta);

    TBOOL Unk7F12B050() __asm__("fn_7F12B050");
    void Unk7F12B270(TINT a_iState) __asm__("fn_7F12B270");
    TFLOAT Unk7F12BF00() __asm__("fn_7F12BF00");
    void Unk7F12BE48() __asm__("fn_7F12BE48");

    TINT m_iState;                  // 0x140
    TINT m_aiAnim[8];               // 0x144..0x160
    TINT m_iTurnLAnim;              // 0x164
    TINT m_iTurnRAnim;              // 0x168
    TFLOAT m_fVisualRange;          // 0x16c
    APropTurretBase *m_pTurretBase; // 0x170
    TINT m_iMissileType;            // 0x174
    TINT m_iBone;                   // 0x178
    TFLOAT m_fMissileVelocity;      // 0x17c
    TFLOAT m_fMissileMass;          // 0x180
    TUINT8 m_aUnk184[8];            // 0x184..0x18b
    TFLOAT m_fMissileLag;           // 0x18c
    TVector4 m_vUnk190;             // 0x190
    TFLOAT m_fUnk1A0;               // 0x1a0
    TUnk7F12A6A4Target *m_pUnk1A4;  // 0x1a4
    TUINT8 m_aUnk1A8[8];            // 0x1a8..0x1af
    TVector4 m_vUnk1B0;             // 0x1b0
    TFLOAT m_fUnk1C0;               // 0x1c0
    TFLOAT m_fUnk1C4;               // 0x1c4
    TINT m_iDamage;                 // 0x1c8
    TINT m_iRecoil;                 // 0x1cc
    TINT m_iBurstShots;             // 0x1d0
    TINT m_iBurstCount;             // 0x1d4
    TFLOAT m_fBurstTiming;          // 0x1d8
    TFLOAT m_fUnk1DC;               // 0x1dc
    TFLOAT m_fUnk1E0;               // 0x1e0
    TINT m_iUnk1E4;                 // 0x1e4
    TINT m_iUnk1E8;                 // 0x1e8
    TFLOAT m_fDeathFlyDelay;        // 0x1ec
    TFLOAT m_fDeathYVelocity;       // 0x1f0
    TUINT8 m_aUnk1F4[0xc];          // 0x1f4..0x1ff
    TUINT8 m_aUnk200[0x30];         // 0x200..0x22f
};

TClass *APropTurret::GetClass() const { return &ms_oClass; }
TObject *APropTurret::CreateTObject() { return (TObject *)new APropTurret(); }
TObject *APropTurret::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropTurret(); }
void APropTurret::InitialiseClass() {}
void APropTurret::DeinitialiseClass() {}
TClass APropTurret::ms_oClass("APropTurret", &AProp::ms_oClass, APropTurret::CreateTObject, APropTurret::CreateTObjectInPlace,
                       APropTurret::InitialiseClass, APropTurret::DeinitialiseClass, 0x10000,
                       sizeof(APropTurret), 16);

void APropTurret::Unk7F12A8CC(TUnk7F069E78 *a_pProperties)
{
    AProp::Unk7F0C23A4(a_pProperties);
    m_aiAnim[0] = Unk7F0CB0E4("idle");
    m_aiAnim[1] = Unk7F0CB0E4("Fidget");
    m_aiAnim[2] = Unk7F0CB0E4("Attack_St");
    m_aiAnim[3] = Unk7F0CB0E4("Attack_Ed");
    m_aiAnim[6] = Unk7F0CB0E4("K-Down_St");
    m_iTurnLAnim = Unk7F0CB0E4("Turn_L");
    m_iTurnRAnim = Unk7F0CB0E4("Turn_R");
    a_pProperties->Unk7F0C8E44(&m_fVisualRange, "VisualRange");
    m_iBone = Unk7F0CC3F0()->m_pAnimation->GetNode("CH_Fish_Locator");
    a_pProperties->Unk7F0C8E44(&m_fMissileVelocity, "MissileVelocity");
    a_pProperties->Unk7F0C8E44(&m_fMissileMass, "MissileMass");
    a_pProperties->Unk7F0C8E44(&m_fMissileLag, "MissileLag");
    TINT iMissileType;
    a_pProperties->Unk7F0C8D90(&iMissileType, "MissileType");
    m_iMissileType = iMissileType;
    lbl_8007D604[m_iMissileType]++;
    a_pProperties->Unk7F0C8D90(&m_iDamage, "Damage");
    a_pProperties->Unk7F0C8D90(&m_iRecoil, "Recoil");
    a_pProperties->Unk7F0C8D90(&m_iBurstShots, "BurstShots");
    a_pProperties->Unk7F0C8E44(&m_fBurstTiming, "BurstTiming");
    if (m_iBurstShots > 1) {
        m_aiAnim[4] = Unk7F0CB0E4("Attack2_St");
        m_aiAnim[5] = Unk7F0CB0E4("Attack2_Ed");
    }
    a_pProperties->Unk7F0C8E44(&m_fDeathFlyDelay, "DeathFlyDelay");
    a_pProperties->Unk7F0C8E44(&m_fDeathYVelocity, "DeathYVelocity");
    const TCHAR *szTurretBaseMesh;
    a_pProperties->Unk7F0C910C(&szTurretBaseMesh, "TurretBaseMesh");
    if (szTurretBaseMesh[0] != '\0') {
        m_pTurretBase = new APropTurretBase(szTurretBaseMesh);
    }
}
