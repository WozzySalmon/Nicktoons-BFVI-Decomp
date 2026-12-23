// Unit 0x7F13EFB8-0x7F13F6AC: APickupBonusLevelTime, which changes the time left in a bonus level.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "game/APickupSolid.h"
#include "game/AEntityParams.h"
#include "game/AFXCompositionInstance.h"
#include "game/TUnk7F0CFlags.h"
#include "game/APickupData.h"
#include "toshi/TParticleEffect.h"
#include "toshi/TParticleSystem.h"

// The type's data (APickup::GetTypeData).
struct TPickupData {
    TINT m_iUnk00;
    const TCHAR *m_szModel;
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

    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void OnLODChanging(TINT a_iUnk);
    virtual void SetVisible(TBOOL a_bValue);
    virtual void Hide();
    virtual void ProcessParams(AEntityParams *a_pProperties);
    virtual void OnCollected();
    virtual const TCHAR *GetModelName() { return ((TPickupData *)GetTypeData())->m_szModel; }

    AFXCompositionInstance m_oEffect; // 0x140
    TFLOAT m_fTimeChange;   // 0x210
};

extern APickupData *lbl_801355B4 __asm__("lbl_801355B4");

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
    m_iSound = 0;
    m_uiPickupFlags |= 0x10;
    m_oEffect.Initialize("FXC_ModelPickUp_Time");
}

APickupBonusLevelTime::~APickupBonusLevelTime()
{
    if (!m_oEffect.IsFinished())
        m_oEffect.StopInstant();
}

void APickupBonusLevelTime::ProcessParams(AEntityParams *a_pProperties)
{
    APickup::ProcessParams(a_pProperties);
    a_pProperties->Unk7F0C8E44(&m_fTimeChange, "TimeChange");
}

// Keeps the effect at the pickup while it is on the screen.
void APickupBonusLevelTime::Tick(TFLOAT a_fDeltaTime)
{
    APickupSolid::Tick(a_fDeltaTime);
    if ((((TUnk7F0CFlags *)m_pFlags)->m_uFlags & 0xE00) == 0x800 && IsFlagged(0x4)) {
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
void APickupBonusLevelTime::Hide()
{
    APickup::Hide();
    if (m_uiFlashes == 0) {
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
    SetVisible(TFALSE);
}

void APickupBonusLevelTime::SetVisible(TBOOL a_bValue)
{
    APickup::SetVisible(a_bValue);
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

void APickupBonusLevelTime::OnCollected()
{
    APickupSolid::OnCollected();
    lbl_801354FC->Unk7F0AF8CC(m_fTimeChange);
}

void APickupBonusLevelTime::OnLODChanging(TINT a_iUnk)
{
    APickup::OnLODChanging(a_iUnk);
    if (a_iUnk == 0x200 || a_iUnk == 0x400) {
        if (!m_oEffect.IsFinished())
            m_oEffect.StopInstant();
    }
}
