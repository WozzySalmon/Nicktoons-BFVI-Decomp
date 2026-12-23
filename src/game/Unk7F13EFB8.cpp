// Unit 0x7F13EFB8-0x7F13F6AC: APickupBonusLevelTime, which changes the time left in a bonus level.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "game/APickupSolid.h"
#include "game/TUnk7F069E78.h"
#include "game/AFXCompositionInstance.h"
#include "game/TUnk7F0CFlags.h"
#include "game/TUnk801355B4.h"
#include "toshi/TParticleEffect.h"
#include "toshi/TParticleSystem.h"

// The type's data (APickup::GetTypeData).
struct TPickupData {
    TINT m_iUnk00;
    TINT m_iUnk04;
    TINT m_iUnk08;
    TFLOAT m_fUnk0C;
    TINT m_iUnk10;
    TINT m_iUnk14;
};

class APickupBonusLevelTime : public APickupSolid {
    TDECLARE_CLASS();

public:
    APickupBonusLevelTime();
    virtual ~APickupBonusLevelTime();

    virtual void Unk7F0C210C(TFLOAT a_fDeltaTime);
    virtual void Unk7F0C27F0(TINT a_iUnk);
    virtual void Unk7F0C2808(TBOOL a_bValue);
    virtual void Unk7F139FBC();
    virtual void Unk7F0C23A4(TUnk7F069E78 *a_pProperties);
    virtual void Unk7F13C81C();
    virtual TINT Unk7F13B5C4() { return ((TPickupData *)GetTypeData())->m_iUnk04; }

    AFXCompositionInstance m_oEffect; // 0x140
    TFLOAT m_fTimeChange;   // 0x210
    TUINT8 m_aUnk214[0xC];
};

extern TUnk801355B4 *lbl_801355B4 __asm__("lbl_801355B4");

class TUnk801354FC {
public:
    void Unk7F0AF8CC(TFLOAT a_fTime) __asm__("fn_7F0AF8CC");
};

extern TUnk801354FC *lbl_801354FC __asm__("lbl_801354FC");

TClass *APickupBonusLevelTime::GetClass() const { return &ms_oClass; }

TObject *APickupBonusLevelTime::CreateTObject() { return (TObject *)(ABaseEntity *)new APickupBonusLevelTime(); }

TObject *APickupBonusLevelTime::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)(ABaseEntity *)new (a_pPtr) APickupBonusLevelTime(); }

void APickupBonusLevelTime::InitialiseClass() {}

void APickupBonusLevelTime::DeinitialiseClass() {}

TClass APickupBonusLevelTime::ms_oClass("APickupBonusLevelTime", &APickupSolid::ms_oClass, APickupBonusLevelTime::CreateTObject, APickupBonusLevelTime::CreateTObjectInPlace,
                       APickupBonusLevelTime::InitialiseClass, APickupBonusLevelTime::DeinitialiseClass, 0x10000,
                       sizeof(APickupBonusLevelTime), 16);

APickupBonusLevelTime::APickupBonusLevelTime()
    : APickupSolid(21, 0, 0.0f), m_fTimeChange(0.0f)
{
    m_iUnkCC = 0;
    m_uiUnkF0 |= 0x10;
    m_oEffect.Initialize("FXC_ModelPickUp_Time");
}

APickupBonusLevelTime::~APickupBonusLevelTime()
{
    if (!m_oEffect.IsFinished())
        m_oEffect.StopInstant();
}

void APickupBonusLevelTime::Unk7F0C23A4(TUnk7F069E78 *a_pProperties)
{
    APickup::Unk7F0C23A4(a_pProperties);
    a_pProperties->Unk7F0C8E44(&m_fTimeChange, "TimeChange");
}

// Keeps the effect at the pickup while it is on the screen.
void APickupBonusLevelTime::Unk7F0C210C(TFLOAT a_fDeltaTime)
{
    APickupSolid::Unk7F0C210C(a_fDeltaTime);
    if ((((TUnk7F0CFlags *)m_pFlags)->m_uFlags & 0xE00) == 0x800 && IsFlag4()) {
        TMatrix44 oMatrix = TMatrix44::IDENTITY;
        oMatrix.SetTranslation3(m_oMatrix.GetTranslation().AsVector3());
        if (m_oEffect.IsFinished())
            m_oEffect.TriggerEffect(oMatrix);
        else
            m_oEffect.SetTransform(oMatrix);
    }
    m_oEffect.Update(a_fDeltaTime);
}

// Picked up: gives off a particle and goes away.
void APickupBonusLevelTime::Unk7F139FBC()
{
    APickup::Unk7F139FBC();
    if (m_uiUnk13C == 0) {
        TParticleEffectManager *pManager = TParticleSystem::GetSingleton()->m_pEffectManager;
        TINT iIndex = lbl_801355B4->m_iUnk14;
        if (iIndex >= 0) {
            TParticleEffectInstance *pInstance = pManager->StartEffect(pManager->GetEffect(iIndex));
            if (pInstance != TNULL) {
                TMatrix44 oMatrix = TMatrix44::IDENTITY;
                oMatrix.SetTranslation3(m_oMatrix.GetTranslation().AsVector3());
                pInstance->m_oTransform = oMatrix;
            }
        }
    }
    Unk7F0C2808(TFALSE);
}

void APickupBonusLevelTime::Unk7F0C2808(TBOOL a_bValue)
{
    APickup::Unk7F0C2808(a_bValue);
    if (a_bValue == TTRUE) {
        if (m_oEffect.IsFinished()) {
            TMatrix44 oMatrix = TMatrix44::IDENTITY;
            oMatrix.SetTranslation3(m_oMatrix.GetTranslation().AsVector3());
            m_oEffect.TriggerEffect(oMatrix);
        }
    } else {
        if (!m_oEffect.IsFinished())
            m_oEffect.StopInstant();
    }
}

void APickupBonusLevelTime::Unk7F13C81C()
{
    APickupSolid::Unk7F13C81C();
    lbl_801354FC->Unk7F0AF8CC(m_fTimeChange);
}

void APickupBonusLevelTime::Unk7F0C27F0(TINT a_iUnk)
{
    APickup::Unk7F0C27F0(a_iUnk);
    if (a_iUnk == 0x200 || a_iUnk == 0x400) {
        if (!m_oEffect.IsFinished())
            m_oEffect.StopInstant();
    }
}
