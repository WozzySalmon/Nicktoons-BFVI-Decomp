// Unit 0x7F13E924-0x7F13EFB8: APickupBonusLevel, which ends a bonus level.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "game/APickupSolid.h"
#include "game/TUnk7F0933C8.h"
#include "game/TUnk7F0CFlags.h"
#include "game/TUnk801355B4.h"

// The type's data (APickup::GetTypeData).
struct TPickupData {
    TINT m_iUnk00;
    TINT m_iUnk04;
    TINT m_iUnk08;
    TFLOAT m_fUnk0C;
    TINT m_iUnk10;
    TINT m_iUnk14;
};

class APickupBonusLevel : public APickupSolid {
    TDECLARE_CLASS();

public:
    APickupBonusLevel();
    virtual ~APickupBonusLevel();

    virtual void Unk7F0C210C(TFLOAT a_fDeltaTime);
    virtual void Unk7F0C27F0(TINT a_iUnk);
    virtual void Unk7F0C2808(TBOOL a_bValue);
    virtual void Unk7F139FBC();
    virtual TINT Unk7F13B5C4() { return ((TPickupData *)GetTypeData())->m_iUnk04; }

    TUnk7F0933C8 m_oEffect; // 0x140
};

class TUnk7F0A012CPool {
public:
    void *Unk7F0A06AC(TINT a_iIndex) __asm__("Unk7F0A06AC__16TUnk7F0A012CPooli");
    TMatrix44 *Unk7F0A04AC(void *a_pUnk) __asm__("fn_7F0A04AC");
};

struct TUnk8013547C {
    TUINT8 m_aUnk00[8];
    TUnk7F0A012CPool *m_pUnk08;
};

extern TUnk8013547C *lbl_8013547C __asm__("lbl_8013547C");
extern TUnk801355B4 *lbl_801355B4 __asm__("lbl_801355B4");

TClass *APickupBonusLevel::GetClass() const { return &ms_oClass; }
TObject *APickupBonusLevel::CreateTObject() { return (TObject *)(ABaseEntity *)new APickupBonusLevel(); }
TObject *APickupBonusLevel::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)(ABaseEntity *)new (a_pPtr) APickupBonusLevel(); }
void APickupBonusLevel::InitialiseClass() {}
void APickupBonusLevel::DeinitialiseClass() {}
TClass APickupBonusLevel::ms_oClass("APickupBonusLevel", &APickupSolid::ms_oClass, APickupBonusLevel::CreateTObject, APickupBonusLevel::CreateTObjectInPlace,
                       APickupBonusLevel::InitialiseClass, APickupBonusLevel::DeinitialiseClass, 0x10000,
                       sizeof(APickupBonusLevel), 16);

APickupBonusLevel::APickupBonusLevel()
    : APickupSolid(20, 0, 0.0f)
{
    m_iUnkCC = 0;
    m_uiUnkF0 |= 0x10;
    m_oEffect.Unk7F09350C("FXC_ModelPickUp_Health");
}

APickupBonusLevel::~APickupBonusLevel()
{
    if (!m_oEffect.IsActive())
        m_oEffect.Unk7F093A6C();
}

// Keeps the effect at the pickup while it is on the screen.
void APickupBonusLevel::Unk7F0C210C(TFLOAT a_fDeltaTime)
{
    APickupSolid::Unk7F0C210C(a_fDeltaTime);
    if ((((TUnk7F0CFlags *)m_pFlags)->m_uFlags & 0xE00) == 0x800 && IsFlag4()) {
        TMatrix44 oMatrix = TMatrix44::IDENTITY;
        oMatrix.SetTranslation3(m_oMatrix.GetTranslation().AsVector3());
        if (m_oEffect.IsActive())
            m_oEffect.Unk7F093670(oMatrix);
        else
            m_oEffect.Unk7F0938E0(oMatrix);
    } else {
        if (!m_oEffect.IsActive())
            m_oEffect.Unk7F093A6C();
    }
    m_oEffect.Unk7F093CCC(a_fDeltaTime);
}

// Picked up: gives off a particle and goes away.
void APickupBonusLevel::Unk7F139FBC()
{
    APickup::Unk7F139FBC();
    if (m_uiUnk13C == 0) {
        TUnk7F0A012CPool *pPool = lbl_8013547C->m_pUnk08;
        TINT iIndex = lbl_801355B4->m_iUnk14;
        if (iIndex >= 0) {
            TMatrix44 *pMatrix = pPool->Unk7F0A04AC(pPool->Unk7F0A06AC(iIndex));
            if (pMatrix != TNULL) {
                TMatrix44 oMatrix = TMatrix44::IDENTITY;
                oMatrix.SetTranslation3(m_oMatrix.GetTranslation().AsVector3());
                *pMatrix = oMatrix;
            }
        }
    }
    Unk7F0C2808(TFALSE);
}

void APickupBonusLevel::Unk7F0C2808(TBOOL a_bValue)
{
    APickup::Unk7F0C2808(a_bValue);
    if (a_bValue == TTRUE) {
        if (m_oEffect.IsActive()) {
            TMatrix44 oMatrix = TMatrix44::IDENTITY;
            oMatrix.SetTranslation3(m_oMatrix.GetTranslation().AsVector3());
            m_oEffect.Unk7F093670(oMatrix);
        }
    } else {
        if (!m_oEffect.IsActive())
            m_oEffect.Unk7F093A6C();
    }
}

void APickupBonusLevel::Unk7F0C27F0(TINT a_iUnk)
{
    if (a_iUnk != 0x800) {
        if (!m_oEffect.IsActive())
            m_oEffect.Unk7F093A6C();
    }
    APickup::Unk7F0C27F0(a_iUnk);
}
