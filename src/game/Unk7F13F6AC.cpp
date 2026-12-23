// Unit 0x7F13F6AC-0x7F13FD6C: APickupSpeedBoost, which makes the player faster.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "game/APickupSolid.h"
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

extern APickupData *lbl_801355B4 __asm__("lbl_801355B4");

class APickupSpeedBoost : public APickupSolid {
    TDECLARE_CLASS();

public:
    APickupSpeedBoost();
    virtual ~APickupSpeedBoost();

    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void OnLODChanging(TINT a_iUnk);
    virtual void SetVisible(TBOOL a_bValue);
    virtual void Hide();
    virtual TINT GetAmount() { return ((TPickupData *)GetTypeData())->m_iUnk08; }
    virtual TINT Unk7F140384() { return ((TPickupData *)GetTypeData())->m_iUnk14; }
    virtual TFLOAT Unk7F140394() { return lbl_801355B4->m_pData->m_fUnk98; }
    virtual const TCHAR *GetModelName() { return ((TPickupData *)GetTypeData())->m_szModel; }
    virtual TFLOAT GetDyingTime() { return ((TPickupData *)GetTypeData())->m_fUnk0C; }
    virtual TINT GetNumFlashes() { return ((TPickupData *)GetTypeData())->m_iUnk10; }

    AFXCompositionInstance m_oEffect; // 0x140
};

TClass *APickupSpeedBoost::GetClass() const { return &ms_oClass; }

TObject *APickupSpeedBoost::CreateTObject() { return (TObject *)(ABaseEntity *)new APickupSpeedBoost(); }

TObject *APickupSpeedBoost::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)(ABaseEntity *)new (a_pPtr) APickupSpeedBoost(); }

void APickupSpeedBoost::InitialiseClass() {}

void APickupSpeedBoost::DeinitialiseClass() {}

TClass APickupSpeedBoost::ms_oClass("APickupSpeedBoost", &APickupSolid::ms_oClass, APickupSpeedBoost::CreateTObject, APickupSpeedBoost::CreateTObjectInPlace,
                       APickupSpeedBoost::InitialiseClass, APickupSpeedBoost::DeinitialiseClass, 0x10000,
                       sizeof(APickupSpeedBoost), 16);

APickupSpeedBoost::APickupSpeedBoost()
    : APickupSolid(16, 5, 0.0f)
{
    m_iSound = 8;
    m_uiPickupFlags |= 0x18;
    m_oEffect.Initialize("FXC_ModelPickUp_SpeedBoost");
}

APickupSpeedBoost::~APickupSpeedBoost()
{
    if (!m_oEffect.IsFinished())
        m_oEffect.StopInstant();
}

// Keeps the effect at the pickup while it is on the screen.
void APickupSpeedBoost::Tick(TFLOAT a_fDeltaTime)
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
void APickupSpeedBoost::Hide()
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

void APickupSpeedBoost::OnLODChanging(TINT a_iUnk)
{
    if (a_iUnk != 0x800) {
        if (!m_oEffect.IsFinished())
            m_oEffect.StopInstant();
    }
    APickup::OnLODChanging(a_iUnk);
}

void APickupSpeedBoost::SetVisible(TBOOL a_bValue)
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
