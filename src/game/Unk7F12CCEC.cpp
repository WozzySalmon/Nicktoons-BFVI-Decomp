// Unit 0x7F12CCEC-0x7F12D094: APropWater, water that harms what touches it.
#include <new>
#include "toshi/TClass.h"
#include "toshi/TObject.h"
#include "toshi/TVector4.h"
#include "game/AEntityIOPacket.h"
#include "game/AInvisibleEntity.h"
#include "game/TUnk7F069E78.h"
#include "game/TUnk7F0CFlags.h"

class ABob {
public:
    static TClass ms_oClass;
};

class TUnk7F0C54F4 {
public:
    void *Unk7F0C521C(const TCHAR *a_szName) __asm__("fn_7F0C521C");
};

// What packet 28 carries.
struct TUnk7F12CE9CData {
    TUnk7F12CE9CData() : m_iUnk08(0), m_iUnk0C(0) {}

    void *m_pUnk00;
    TFLOAT m_fUnk04;
    TINT m_iUnk08;
    TINT m_iUnk0C;
};

class APropWater : public AInvisibleEntity {
    TDECLARE_CLASS();

public:
    APropWater();
    virtual ~APropWater();
    virtual void Unk7F0C210C(TFLOAT a_fDeltaTime);
    virtual void Unk7F0C27F4();
    virtual void Unk7F0C23A4(TUnk7F069E78 *a_pProps);
    virtual void HandleEntityIO(ABaseEntity *a_pEntity, const AEntityIOPacket &a_rPacket);
    virtual TBOOL Unk7F0C2990() { return TTRUE; }
    virtual TFLOAT Unk7F0C29A0();
    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left

    TBOOL m_bOn;         // 0xA0
    TFLOAT m_fElevation; // 0xA4
    TUINT8 m_aUnkA8[8];
};

extern void *lbl_801355A0 __asm__("lbl_801355A0");
extern TUnk7F0C54F4 *lbl_8013552C __asm__("lbl_8013552C");

TClass *APropWater::GetClass() const { return &ms_oClass; }
TObject *APropWater::CreateTObject() { return (TObject *)new APropWater(); }
TObject *APropWater::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropWater(); }
void APropWater::InitialiseClass() {}
void APropWater::DeinitialiseClass() {}
TClass APropWater::ms_oClass("APropWater", &AInvisibleEntity::ms_oClass, APropWater::CreateTObject, APropWater::CreateTObjectInPlace,
                       APropWater::InitialiseClass, APropWater::DeinitialiseClass, 0x10000,
                       sizeof(APropWater), 16);

APropWater::APropWater()
    : m_bOn(TTRUE), m_fElevation(0.0f)
{
}

APropWater::~APropWater()
{
    lbl_801355A0 = TNULL;
}

void APropWater::Unk7F0C23A4(TUnk7F069E78 *a_pProps)
{
    TFLOAT fElevation;
    a_pProps->Unk7F0C90AC(&fElevation, "Elevation");
    m_fElevation = fElevation * 0.017453294f;
    m_pUnk70->m_uFlags |= 0x200000;
}

void APropWater::Unk7F0C27F4()
{
    if (lbl_801355A0 == TNULL)
        lbl_801355A0 = lbl_8013552C->Unk7F0C521C("ATurretBob");
}

void APropWater::Unk7F0C210C(TFLOAT a_fDeltaTime)
{
    AInvisibleEntity::Unk7F0C210C(a_fDeltaTime);
}

void APropWater::HandleEntityIO(ABaseEntity *a_pEntity, const AEntityIOPacket &a_rPacket)
{
    AInvisibleEntity *pEntity = (AInvisibleEntity *)a_pEntity;
    if (a_rPacket.m_iUnk0 == 2) {
        if (pEntity->IsA(&ABob::ms_oClass) && m_bOn == TTRUE) {
            TUnk7F12CE9CData oData;
            oData.m_fUnk04 = m_fElevation;
            oData.m_pUnk00 = lbl_801355A0;
            pEntity->HandleEntityIO((ABaseEntity *)(TObject *)this, AEntityIOPacket(28, &oData));
        }
    } else if (a_rPacket.m_iUnk0 == 1) {
        m_bOn ^= 1;
    }
}

TFLOAT APropWater::Unk7F0C29A0()
{
    return m_vUnk50.MagnitudeXZ();
}

TFLOAT APropWater::UnkStripped() { return -1.0f; }
