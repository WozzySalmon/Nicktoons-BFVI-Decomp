#include <new>
#include "toshi/TObject.h"
#include "toshi/TMatrix44.h"
#include "toshi/TVector4.h"

struct TUnk158;
class TUnkObj;
class AModelInstance;

class AModelInstance {
public:
    TINT GetNode(const TCHAR *a_pName) __asm__("fn_7F0269B4");
    void GetBoneMatrix(TINT a_iNode, TMatrix44 *a_pMatrix) __asm__("fn_7F026A38");
    void SetMatrix(const TMatrix44 &a_rcMatrix) __asm__("fn_7F02685C");
};

class TModelInstance {
public:
    TUINT8 m_aUnk00[0xC];
    AModelInstance *m_pAnimation;
};

class TUnkObj {
public:
    void Unk7F0D2400(TINT a_iUnk1, TFLOAT a_fUnk2, TINT a_iUnk3) __asm__("fn_7F0D2400");
};

class TUnk7F0DB4E8 {
public:
    TUINT8 m_aUnk00[4];
    TINT m_iUnk04;
    TINT m_iUnk08;
    TVector4 *m_pVec0C;
    TFLOAT m_fUnk10;
    TFLOAT m_fUnk14;
    TFLOAT m_fUnk18;
    TFLOAT m_fUnk1C;
    TINT m_iUnk20;
    TUINT8 m_aUnk24[0x18];
    TFLOAT m_fUnk3C;
    TUINT8 m_aUnk40[8];
    TFLOAT m_fUnk48;
};

class TUnk7F0DAE78 {
public:
    TUINT8 m_aUnk00[0x14];
    TUnk7F0DB4E8 *m_pUnk14;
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
    virtual void Unk7F0CCBB0(TBOOL a_bUnk) __asm__("fn_7F0CCBB0");
    virtual void Unk7F0C4280(const TVector4 &a_rVec) __asm__("fn_7F0C4280");
    virtual void Unk7F0C2870() __asm__("fn_7F0C2870");
    virtual void Unk7F0C289C() __asm__("fn_7F0C289C");
    virtual TModelInstance *Unk7F0CC3F0() __asm__("fn_7F0CC3F0");
    virtual void *Unk7F0CC3F8() __asm__("fn_7F0CC3F8");
    virtual void Unk7F0C4A00() __asm__("Unk7F0C4A00__11ACharEntity");
    virtual void *Unk7F0CC400() __asm__("fn_7F0CC400");
    virtual void Unk7F0CDE50() __asm__("fn_7F0CDE50");
    virtual void Unk7F0C457C() __asm__("fn_7F0C457C");
    virtual void Unk7F0C296C() __asm__("OnTouched__11ABaseEntityPvN21");
    virtual void Unk7F0CC1B8() __asm__("fn_7F0CC1B8");
    virtual TUnk158 *Unk7F0C4A08() __asm__("Unk7F0C4A08__11ACharEntity");
    virtual void Unk7F0C4A10() __asm__("Unk7F0C4A10__11ACharEntity");
    virtual void Unk7F0CE2BC() __asm__("fn_7F0CE2BC");
    virtual void Unk7F0CED54(TVector4 a_v) __asm__("fn_7F0CED54");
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
    virtual TINT Unk7F0DB4E8() = 0;
    virtual TUnkObj *Unk7F0C49F0() __asm__("Unk7F0C49F0__11ACharEntity");
    virtual TUnkObj *Unk7F0C49F8() __asm__("Unk7F0C49F8__11ACharEntity");
    virtual void *Unk7F0C4848() __asm__("Unk7F0C4848__11ACharEntity");
    virtual TFLOAT Unk7F0E7F60() __asm__("Unk7F0C4A1C__11ACharEntity");
    virtual TFLOAT Unk7F0C4A28() __asm__("Unk7F0C4A28__11ACharEntity");
    virtual TFLOAT Unk7F0C4A34() __asm__("Unk7F0C4A34__11ACharEntity");
    virtual void Unk7F0CED24() __asm__("Unk7F0CED24__6AEnemy");
    virtual void Unk7F0D9E90(TINT a_iUnk) __asm__("fn_7F0CDC24");
    virtual void Unk7F0C4A4C() __asm__("Unk7F0C4A4C__11ACharEntity");
    virtual void Unk7F0C3DF0() __asm__("fn_7F0C3DF0");
    virtual void Unk7F0C3E38() __asm__("fn_7F0C3E38");
    virtual TINT Unk7F0DB4F8() = 0;
    virtual void Unk7F0C4A5C() __asm__("Unk7F0C4A5C__11ACharEntity");
    virtual void Unk7F0C431C() __asm__("fn_7F0C431C");
    virtual void Unk7F0CD290() __asm__("fn_7F0CD290");
    virtual void Unk7F0E7E48() __asm__("fn_7F0C2870");
    virtual void Unk7F0E7E90() __asm__("fn_7F0C2870");
    virtual void Unk7F0C2F78() __asm__("fn_7F0C2F78");
    virtual void Unk7F0C3440() __asm__("fn_7F0C3440");
    virtual void Unk7F0CE280() __asm__("fn_7F0CE280");
    virtual void Unk7F0C3174() __asm__("fn_7F0C3174");
    virtual void Unk7F0D9F10() __asm__("fn_7F0CDD24");
    virtual void Unk7F0CE6C0() __asm__("fn_7F0CE6C0");
    virtual void Unk7F0C3F20() __asm__("fn_7F0C3F20");
    virtual void Unk7F0C3F50() __asm__("fn_7F0C3F50");
    virtual void Unk7F0CD31C() __asm__("fn_7F0CD31C");
    virtual TFLOAT Unk7F0E7F90() __asm__("Unk7F0C4A88__11ACharEntity");
    virtual void Unk7F0C4A94() __asm__("Unk7F0C4A94__11ACharEntity");
    virtual void Unk7F0CE4F0() __asm__("fn_7F0CE4F0");
    virtual void Unk7F0CE514() __asm__("fn_7F0CE514");
    virtual void Unk7F0CE5BC() __asm__("fn_7F0CE5BC");
    virtual void Unk7F0CE5E0() __asm__("fn_7F0CE5E0");
    virtual void Unk7F0CE63C() __asm__("fn_7F0CE63C");
    virtual void Unk7F0CF0CC() __asm__("Unk7F0CF0CC__6AEnemy");
    virtual void Unk7F0C4ABC() __asm__("Unk7F0C4ABC__11ACharEntity");
    virtual TBOOL Unk7F0C4AC0() __asm__("Unk7F0C4AC0__11ACharEntity");

    void SetState(TINT a_iState) __asm__("fn_7F0C2090");
    TBOOL Unk7F0C21CC() __asm__("fn_7F0C21CC");

    TUINT8 m_aUnk04[8];
    TINT16 m_iState;
    TUINT8 m_aUnk0E[2];
    TMatrix44 m_oMatrix;
    TUINT8 m_aUnk50[0x10];
    TUINT32 m_uiUnk60;
    TUINT8 m_aUnk64[0x0C];
    TUINT32 *m_pUnk70;
    TINT m_iUnk74;
    TUnk7F0DAE78 *m_pUnk78;
    TUINT8 m_aUnk7C[0x1F0 - 0x7C];
};

class ASandGrunt : public AEnemy {
public:
    static TClass ms_oClass;

    TFLOAT m_fUnk1F0;
    TINT m_iUnk1F4;
    TUINT8 m_aUnk1F8[0x200 - 0x1F8];
    TVector4 m_vUnk200;
    TINT m_iUnk210;
    TFLOAT m_fUnk214;
    TUINT8 m_aUnk218[0x220 - 0x218];
};

class ASandGruntMelee : public ASandGrunt {
    TDECLARE_CLASS();

public:
    ASandGruntMelee() __asm__("fn_7F0DAF14");

    virtual void Unk7F0E7D74();
    virtual void Unk7F0E7DCC();
    virtual TBOOL Unk7F0C4AC0();
    void Unk7F0DB2A8();
    virtual TINT Unk7F0DB4E8();
    virtual TINT Unk7F0DB4F8();
    virtual TFLOAT Unk7F0DB508();
    virtual TFLOAT Unk7F0DB518();
    virtual TFLOAT Unk7F0DB528();
    virtual TINT Unk7F0DB538();
    virtual TFLOAT Unk7F0DB548();
    virtual TFLOAT Unk7F0DB558();
    virtual TFLOAT Unk7F0DB568();
    virtual TINT Unk7F0DB614();

    TINT m_iUnk220;
    TINT m_iUnk224;
    AModelInstance *m_pUnk228;
    AModelInstance *m_pUnk22C;
};

extern const TCHAR lbl_80059D0C[] __asm__("lbl_80059D0C");
extern const TCHAR lbl_80059D1C[] __asm__("lbl_80059D1C");
extern const TCHAR lbl_80059D2C[] __asm__("lbl_80059D2C");
extern const TCHAR lbl_80059D44[] __asm__("lbl_80059D44");

class TModelManager {
public:
    AModelInstance *CreateModelInstance(const TCHAR *a_szName, TINT a_iFlags) __asm__("fn_7F025B30");
};

extern TModelManager *lbl_80135124;

TClass *ASandGruntMelee::GetClass() const { return &ms_oClass; }
TObject *ASandGruntMelee::CreateTObject() { return (TObject *)new ASandGruntMelee(); }
TObject *ASandGruntMelee::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ASandGruntMelee(); }
void ASandGruntMelee::InitialiseClass() {}
void ASandGruntMelee::DeinitialiseClass() {}
TClass ASandGruntMelee::ms_oClass("ASandGruntMelee", &ASandGrunt::ms_oClass, ASandGruntMelee::CreateTObject, ASandGruntMelee::CreateTObjectInPlace,
                       ASandGruntMelee::InitialiseClass, ASandGruntMelee::DeinitialiseClass, 0x10000,
                       sizeof(ASandGruntMelee), 16);

void ASandGruntMelee::Unk7F0E7D74()
{
    AEnemy::Unk7F0E7D74();
    m_iUnk220 = Unk7F0CC3F0()->m_pAnimation->GetNode(lbl_80059D0C);
    m_iUnk224 = Unk7F0CC3F0()->m_pAnimation->GetNode(lbl_80059D1C);
    m_pUnk228 = lbl_80135124->CreateModelInstance(lbl_80059D2C, 1);
    m_pUnk22C = lbl_80135124->CreateModelInstance(lbl_80059D44, 1);
}

void ASandGruntMelee::Unk7F0E7DCC()
{
    Unk7F0CED54(*m_pUnk78->m_pUnk14->m_pVec0C);
    AEnemy::Unk7F0E7DCC();
}

void ASandGruntMelee::Unk7F0DB2A8()
{
    if ((*m_pUnk70 & 0xE00) == 0x800) {
        TMatrix44 oMatrix;
        Unk7F0CC3F0()->m_pAnimation->GetBoneMatrix(m_iUnk220, &oMatrix);
        m_pUnk228->SetMatrix(oMatrix);
        Unk7F0CC3F0()->m_pAnimation->GetBoneMatrix(m_iUnk224, &oMatrix);
        m_pUnk22C->SetMatrix(oMatrix);
    } else {
        m_pUnk228->SetMatrix(m_oMatrix);
        m_pUnk22C->SetMatrix(m_oMatrix);
    }
}

TBOOL ASandGruntMelee::Unk7F0C4AC0()
{
    switch (m_iState) {
    case 0x17:
        Unk7F0C49F8()->Unk7F0D2400(0, 0.5f, 0);
        // fall through
    case 0x18:
        if (Unk7F0C21CC() != 0)
            SetState(m_iState + 1);
        return TFALSE;
    default:
        return Unk7F0C21CC();
    }
}

TINT ASandGruntMelee::Unk7F0DB4E8() { return m_pUnk78->m_pUnk14->m_iUnk04; }
TINT ASandGruntMelee::Unk7F0DB4F8() { return m_pUnk78->m_pUnk14->m_iUnk08; }
TFLOAT ASandGruntMelee::Unk7F0DB508() { return m_pUnk78->m_pUnk14->m_fUnk14; }
TFLOAT ASandGruntMelee::Unk7F0DB518() { return m_pUnk78->m_pUnk14->m_fUnk18; }
TFLOAT ASandGruntMelee::Unk7F0DB528() { return m_pUnk78->m_pUnk14->m_fUnk10; }
TINT ASandGruntMelee::Unk7F0DB538() { return m_pUnk78->m_pUnk14->m_iUnk20; }
TFLOAT ASandGruntMelee::Unk7F0DB548() { return m_pUnk78->m_pUnk14->m_fUnk48; }
TFLOAT ASandGruntMelee::Unk7F0DB558() { return m_pUnk78->m_pUnk14->m_fUnk1C; }
TFLOAT ASandGruntMelee::Unk7F0DB568()
{
    return m_pUnk78->m_pUnk14->m_fUnk3C * m_pUnk78->m_pUnk14->m_fUnk3C;
}
inline TINT ASandGruntMelee::Unk7F0DB614() { return 0; }
