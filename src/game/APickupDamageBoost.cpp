// Unit 0x7F13FD6C-0x7F14042C: APickupDamageBoost, which makes the player hit harder.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "game/APickupDamageBoost.h"
#include "game/AFXCompositionInstance.h"
#include "game/AEntityFlags.h"
#include "game/APickupData.h"
#include "toshi/TParticleEffect.h"
#include "toshi/TParticleSystem.h"
#include "game/APickupTypeData.h"
#include "game/APickupTypes.h"


inline TINT APickupDamageBoost::GetAmount() { return ((APickupTypeData *)GetTypeData())->m_iAmount; }
inline TINT APickupDamageBoost::GetFadeTime() { return ((APickupTypeData *)GetTypeData())->m_iFadeTime; }
inline TFLOAT APickupDamageBoost::GetFactor() { return APickupData::ms_pSingleton->m_pData->m_fDamageFactor; }
inline const TCHAR *APickupDamageBoost::GetModelName() { return ((APickupTypeData *)GetTypeData())->m_szModel; }
inline TFLOAT APickupDamageBoost::GetDyingTime() { return ((APickupTypeData *)GetTypeData())->m_fDyingTime; }
inline TINT APickupDamageBoost::GetNumFlashes() { return ((APickupTypeData *)GetTypeData())->m_iNumFlashes; }

TClass *APickupDamageBoost::GetClass() const { return &ms_oClass; }
TObject *APickupDamageBoost::CreateTObject() { return (TObject *)(ABaseEntity *)new APickupDamageBoost(); }
TObject *APickupDamageBoost::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)(ABaseEntity *)new (a_pPtr) APickupDamageBoost(); }
void APickupDamageBoost::InitialiseClass() {}
void APickupDamageBoost::DeinitialiseClass() {}
TClass APickupDamageBoost::ms_oClass("APickupDamageBoost", &APickupSolid::ms_oClass, APickupDamageBoost::CreateTObject, APickupDamageBoost::CreateTObjectInPlace,
                       APickupDamageBoost::InitialiseClass, APickupDamageBoost::DeinitialiseClass, 0x10000,
                       sizeof(APickupDamageBoost), 16);

APickupDamageBoost::APickupDamageBoost()
    : APickupSolid(PICKUPTYPE_DamageBoost, 4, 0.0f)
{
    m_iSound = 8;
    m_uiPickupFlags |= 0x18;
    m_oEffect.Initialize("FXC_ModelPickUp_DamageBoost");
}

APickupDamageBoost::~APickupDamageBoost()
{
    if (!m_oEffect.IsFinished())
        m_oEffect.StopInstant();
}

// Keeps the effect at the pickup while it is on the screen.
void APickupDamageBoost::Tick(TFLOAT a_fDeltaTime)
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
void APickupDamageBoost::Hide()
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

void APickupDamageBoost::SetVisible(TBOOL a_bValue)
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

void APickupDamageBoost::OnLODChanging(TINT a_iLOD)
{
    if (a_iLOD != AEntityFlags::LOD_High) {
        if (!m_oEffect.IsFinished())
            m_oEffect.StopInstant();
    }
    APickup::OnLODChanging(a_iLOD);
}
