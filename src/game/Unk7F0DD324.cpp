// game/Unk7F0DD324
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TObject.h"
#include "toshi/TRandom.h"
#include "toshi/TSingleton.h"
#include "toshi/TVector4.h"
#include "game/AEnemyStandIn.h"
#include "game/ARandom.h"
#include "game/ATurfGrunt.h"

class TClass;

class TObject;

class ATurfGruntMelee;

class TUnk7F0DD324Data {
public:
    TUINT8 m_aUnk00[0x4];
    TUINT32 m_uiUnk04;
    TUINT32 m_uiUnk08;
    TVector4 *m_pVec0C;
    TFLOAT m_fUnk10;
    TFLOAT m_fUnk14;
    TFLOAT m_fUnk18;
    TFLOAT m_fUnk1C;
    TUINT32 m_uiUnk20;
    TUINT8 m_aUnk24[0x18];
    TFLOAT m_fUnk3C;
    TUINT8 m_aUnk40[0x8];
    TFLOAT m_fUnk48;
    TUINT8 m_aUnk4C[0x78 - 0x4c];
    TINT m_iUnk78;
    TINT m_iUnk7C;
    TUINT8 m_aUnk80[0xa0 - 0x80];
    TFLOAT m_fUnkA0;
    TUINT8 m_aUnkA4[0x4];
    TFLOAT m_fUnkA8;
    TFLOAT m_fUnkAC;
};

inline TUnk7F0DD324Data *MeleeData(const AEnemy *a_pGrunt) { return (TUnk7F0DD324Data *)a_pGrunt->m_pUnk78->m_pUnk14; }


class TAnim {
public:
    TINT GetNode(const TCHAR *a_szName) __asm__("fn_7F0269B4");
};

class TModelInstance {
public:
    TUINT8 m_aUnk0[0xc];
    TAnim *m_pUnk0C;
};

class TUnk7F0DD94C : public TUnkRootData {
public:
    TUnk7F0DD94C(ATurfGruntMelee *a_pOwner) __asm__("__24ATurfGruntMeleeBehaviourP11ABaseEntity");
    TUINT8 m_aUnk08[0xf0 - 0x8];
};

class TUnk7F0DDC88 : public TUnkRootData {
public:
    TUnk7F0DDC88(ATurfGruntMelee *a_pOwner) __asm__("__23ATurfGruntMeleeScheduleP11ABaseEntity");
    TUINT8 m_aUnk08[0x4c - 0x8];
};

class ATurfGruntMelee : public ATurfGrunt {
    TDECLARE_CLASS();

public:
    ATurfGruntMelee();
    virtual ~ATurfGruntMelee();

    virtual void Unk7F0DD414();
    virtual void Unk7F0CC7D0();
    virtual void Unk7F0DD4E8();
    virtual void Unk7F0DD530();
    virtual void Unk7F0DD0F4(TINT a_iUnk);
    virtual void Unk7F0DD654();
    virtual TBOOL UnkSlot68(TFLOAT a_fUnk);
    virtual void Unk7F0DD74C();
    virtual TBOOL Unk7F0DD770();
    virtual TFLOAT Unk7F0DD840();
    virtual void Unk7F0DD7D8();

    virtual TUINT32 Unk7F0DD578();
    virtual TUINT32 Unk7F0DD588();
    virtual TFLOAT Unk7F0DD598();
    virtual TFLOAT Unk7F0DD5A8();
    virtual TFLOAT Unk7F0DD5B8();
    virtual TUINT32 Unk7F0DD5C8();
    virtual TFLOAT Unk7F0DD5D8();
    virtual TFLOAT Unk7F0DD5E8();
    virtual TINT Unk7F0DD8EC() { return 3; }
    TFLOAT Unk7F0DD5F8();
    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left

    TINT m_iUnk200;
    TFLOAT m_fUnk204;
    TUINT8 m_aUnk208[0x8];
};

TClass ATurfGruntMelee::ms_oClass("ATurfGruntMelee", &AEnemy::ms_oClass, ATurfGruntMelee::CreateTObject, ATurfGruntMelee::CreateTObjectInPlace,
                       ATurfGruntMelee::InitialiseClass, ATurfGruntMelee::DeinitialiseClass, 0x10000,
                       sizeof(ATurfGruntMelee), 16);

TClass *ATurfGruntMelee::GetClass() const { return &ms_oClass; }

TObject *ATurfGruntMelee::CreateTObject() { return (TObject *)new ATurfGruntMelee(); }

TObject *ATurfGruntMelee::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ATurfGruntMelee(); }

void ATurfGruntMelee::InitialiseClass() {}

void ATurfGruntMelee::DeinitialiseClass() {}

ATurfGruntMelee::ATurfGruntMelee()
{
    m_iUnk200 = -1;
    m_fUnk204 = 0.0f;
}

ATurfGruntMelee::~ATurfGruntMelee() {}

void ATurfGruntMelee::Unk7F0DD414()
{
    AEnemy::Unk7F0DD414();
    m_iUnk200 = Unk7F0CC3F0()->m_pUnk0C->GetNode("CB_HandR");
}

void ATurfGruntMelee::Unk7F0CC7D0()
{
    UnkSlot27(*MeleeData(this)->m_pVec0C);
    AEnemy::Unk7F0CC7D0();
}

void ATurfGruntMelee::Unk7F0DD4E8()
{
    m_pUnk15C = new TUnk7F0DD94C(this);
}

void ATurfGruntMelee::Unk7F0DD530()
{
    m_pUnk160 = new TUnk7F0DDC88(this);
}

TUINT32 ATurfGruntMelee::Unk7F0DD578() { return MeleeData(this)->m_uiUnk04; }

TUINT32 ATurfGruntMelee::Unk7F0DD588() { return MeleeData(this)->m_uiUnk08; }

TFLOAT ATurfGruntMelee::Unk7F0DD598() { return MeleeData(this)->m_fUnk14; }

TFLOAT ATurfGruntMelee::Unk7F0DD5A8() { return MeleeData(this)->m_fUnk18; }

TFLOAT ATurfGruntMelee::Unk7F0DD5B8() { return MeleeData(this)->m_fUnk10; }

TUINT32 ATurfGruntMelee::Unk7F0DD5C8() { return MeleeData(this)->m_uiUnk20; }

TFLOAT ATurfGruntMelee::Unk7F0DD5D8() { return MeleeData(this)->m_fUnk48; }

TFLOAT ATurfGruntMelee::Unk7F0DD5E8() { return MeleeData(this)->m_fUnk1C; }

TFLOAT ATurfGruntMelee::Unk7F0DD5F8() { return MeleeData(this)->m_fUnkA0; }

void ATurfGruntMelee::Unk7F0DD0F4(TINT a_iUnk)
{
    if (a_iUnk == 0x16)
        Unk7F0DD7D8();
    else
        ATurfGrunt::Unk7F0DD0F4(a_iUnk);
}

void ATurfGruntMelee::Unk7F0DD654()
{
    if (m_iUnk0C < 0 || (m_iUnk0C > 1 && m_iUnk0C != 0x18)) {
        m_fUnk174 = 1.0f;
        AEnemy::Unk7F0DD654();
    }
}

TBOOL ATurfGruntMelee::UnkSlot68(TFLOAT a_fUnk)
{
    if (m_iUnk0C == 0) {
        m_fUnk174 -= a_fUnk;
        if (m_fUnk174 <= 0.0f) {
            TINT iState;
            if (ARandom::GetSingleton()->m_oRandom.GetInt(2) == 0)
                iState = 1;
            else
                iState = 0x18;
            Unk7F0C2090(iState);
        }
    } else if (Unk7F0C21CC()) {
        m_fUnk174 = 1.0f;
        Unk7F0C2090(0);
    }
    return TFALSE;
}

void ATurfGruntMelee::Unk7F0DD74C()
{
    Unk7F0C2090(0x15);
}

TBOOL ATurfGruntMelee::Unk7F0DD770()
{
    switch (m_iUnk0C) {
    case 21:
    case 22:
        if (Unk7F0C21CC())
            Unk7F0C2090(m_iUnk0C + 1);
        return TFALSE;
    default:
        return Unk7F0C21CC();
    }
}

void ATurfGruntMelee::Unk7F0DD7D8()
{
    UnkSlot57(6, 0x1a, 0.0f, MeleeData(this)->m_fUnkAC, MeleeData(this)->m_fUnkA8,
              MeleeData(this)->m_iUnk78, MeleeData(this)->m_iUnk7C,
              m_fUnk54 * 2.0f, 0.0f);
}

TFLOAT ATurfGruntMelee::UnkStripped() { return -1.0f; }

TFLOAT ATurfGruntMelee::Unk7F0DD840()
{
    return MeleeData(this)->m_fUnk3C * MeleeData(this)->m_fUnk3C;
}
