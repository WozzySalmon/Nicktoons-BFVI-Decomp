// Unit 0x7F13F6AC-0x7F13FD6C: APickupSpeedBoost, which makes the player faster.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "game/APickupSpeedBoost.h"
#include "game/AFXCompositionInstance.h"
#include "game/AEntityFlags.h"
#include "game/APickupData.h"
#include "toshi/TParticleEffect.h"
#include "toshi/TParticleSystem.h"
#include "game/APickupTypeData.h"
#include "game/APickupTypes.h"


inline TINT APickupSpeedBoost::GetAmount() { return ((APickupTypeData *)GetTypeData())->m_iAmount; }
inline TINT APickupSpeedBoost::GetFadeTime() { return ((APickupTypeData *)GetTypeData())->m_iFadeTime; }
inline TFLOAT APickupSpeedBoost::GetFactor() { return APickupData::ms_pSingleton->m_pData->m_fSpeedFactor; }
inline const TCHAR *APickupSpeedBoost::GetModelName() { return ((APickupTypeData *)GetTypeData())->m_szModel; }
inline TFLOAT APickupSpeedBoost::GetDyingTime() { return ((APickupTypeData *)GetTypeData())->m_fDyingTime; }
inline TINT APickupSpeedBoost::GetNumFlashes() { return ((APickupTypeData *)GetTypeData())->m_iNumFlashes; }

TClass *APickupSpeedBoost::GetClass() const { return &ms_oClass; }

TObject *APickupSpeedBoost::CreateTObject() { return (TObject *)(ABaseEntity *)new APickupSpeedBoost(); }

TObject *APickupSpeedBoost::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)(ABaseEntity *)new (a_pPtr) APickupSpeedBoost(); }

void APickupSpeedBoost::InitialiseClass() {}

void APickupSpeedBoost::DeinitialiseClass() {}

TClass APickupSpeedBoost::ms_oClass("APickupSpeedBoost", &APickupSolid::ms_oClass, APickupSpeedBoost::CreateTObject, APickupSpeedBoost::CreateTObjectInPlace,
                       APickupSpeedBoost::InitialiseClass, APickupSpeedBoost::DeinitialiseClass, 0x10000,
                       sizeof(APickupSpeedBoost), 16);

APickupSpeedBoost::APickupSpeedBoost()
    : APickupSolid(PICKUPTYPE_SpeedBoost, 5, 0.0f)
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
    if ((((AEntityFlags *)m_pFlags)->m_uFlags & AEntityFlags::LOD_Mask) == AEntityFlags::LOD_High && IsFlagged(AEntityFlags::FLAG_Visible)) {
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
        TINT iIndex = APickupData::ms_pSingleton->m_iParticleEffect;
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

void APickupSpeedBoost::OnLODChanging(TINT a_iLOD)
{
    if (a_iLOD != AEntityFlags::LOD_High) {
        if (!m_oEffect.IsFinished())
            m_oEffect.StopInstant();
    }
    APickup::OnLODChanging(a_iLOD);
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
