// Unit 0x7F13DBC0-0x7F13E260: APickupAmmo, ammunition.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "game/APickupSolid.h"
#include "game/AFXCompositionInstance.h"
#include "game/AEntityFlags.h"
#include "game/APickupData.h"
#include "toshi/TParticleEffect.h"
#include "toshi/TParticleSystem.h"
#include "game/APickupTypeData.h"
#include "game/APickupTypes.h"

class APickupAmmo : public APickupSolid {
    TDECLARE_CLASS();

public:
    APickupAmmo();
    virtual ~APickupAmmo();

    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void OnLODChanging(TINT a_iLOD);
    virtual void SetVisible(TBOOL a_bValue);
    virtual void Hide();
    virtual TINT GetAmount() { return ((APickupTypeData *)GetTypeData())->m_iAmount; }
    virtual const TCHAR *GetModelName() { return ((APickupTypeData *)GetTypeData())->m_szModel; }
    virtual TFLOAT GetDyingTime() { return ((APickupTypeData *)GetTypeData())->m_fDyingTime; }
    virtual TINT GetNumFlashes() { return ((APickupTypeData *)GetTypeData())->m_iNumFlashes; }

    AFXCompositionInstance m_oEffect; // 0x140
};


TClass *APickupAmmo::GetClass() const { return &ms_oClass; }
TObject *APickupAmmo::CreateTObject() { return (TObject *)(ABaseEntity *)new APickupAmmo(); }
TObject *APickupAmmo::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)(ABaseEntity *)new (a_pPtr) APickupAmmo(); }
void APickupAmmo::InitialiseClass() {}
void APickupAmmo::DeinitialiseClass() {}
TClass APickupAmmo::ms_oClass("APickupAmmo", &APickupSolid::ms_oClass, APickupAmmo::CreateTObject, APickupAmmo::CreateTObjectInPlace,
                       APickupAmmo::InitialiseClass, APickupAmmo::DeinitialiseClass, 0x10000,
                       sizeof(APickupAmmo), 16);

APickupAmmo::APickupAmmo()
    : APickupSolid(PICKUPTYPE_Ammo, 2, 0.0f)
{
    m_iSound = 9;
    m_uiPickupFlags |= 0x18;
    m_oEffect.Initialize("FXC_ModelPickUp_Power");
}

APickupAmmo::~APickupAmmo()
{
    if (!m_oEffect.IsFinished())
        m_oEffect.StopInstant();
}

// Keeps the effect at the pickup while it is on the screen.
void APickupAmmo::Tick(TFLOAT a_fDeltaTime)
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
void APickupAmmo::Hide()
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

void APickupAmmo::SetVisible(TBOOL a_bValue)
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

void APickupAmmo::OnLODChanging(TINT a_iLOD)
{
    if (a_iLOD != AEntityFlags::LOD_High) {
        if (!m_oEffect.IsFinished())
            m_oEffect.StopInstant();
    }
    APickup::OnLODChanging(a_iLOD);
}
