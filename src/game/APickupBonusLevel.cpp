// Unit 0x7F13E924-0x7F13EFB8: APickupBonusLevel, which ends a bonus level.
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

class APickupBonusLevel : public APickupSolid {
    TDECLARE_CLASS();

public:
    APickupBonusLevel();
    virtual ~APickupBonusLevel();

    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void OnLODChanging(TINT a_iLOD);
    virtual void SetVisible(TBOOL a_bValue);
    virtual void Hide();
    virtual const TCHAR *GetModelName() { return ((APickupTypeData *)GetTypeData())->m_szModel; }

    AFXCompositionInstance m_oEffect; // 0x140
};


TClass *APickupBonusLevel::GetClass() const { return &ms_oClass; }
TObject *APickupBonusLevel::CreateTObject() { return (TObject *)(ABaseEntity *)new APickupBonusLevel(); }
TObject *APickupBonusLevel::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)(ABaseEntity *)new (a_pPtr) APickupBonusLevel(); }
void APickupBonusLevel::InitialiseClass() {}
void APickupBonusLevel::DeinitialiseClass() {}
TClass APickupBonusLevel::ms_oClass("APickupBonusLevel", &APickupSolid::ms_oClass, APickupBonusLevel::CreateTObject, APickupBonusLevel::CreateTObjectInPlace,
                       APickupBonusLevel::InitialiseClass, APickupBonusLevel::DeinitialiseClass, 0x10000,
                       sizeof(APickupBonusLevel), 16);

APickupBonusLevel::APickupBonusLevel()
    : APickupSolid(PICKUPTYPE_BonusLevel, 0, 0.0f)
{
    m_iSound = 0;
    m_uiPickupFlags |= 0x10;
    m_oEffect.Initialize("FXC_ModelPickUp_Health");
}

APickupBonusLevel::~APickupBonusLevel()
{
    if (!m_oEffect.IsFinished())
        m_oEffect.StopInstant();
}

// Keeps the effect at the pickup while it is on the screen.
void APickupBonusLevel::Tick(TFLOAT a_fDeltaTime)
{
    APickupSolid::Tick(a_fDeltaTime);
    if ((((AEntityFlags *)m_pFlags)->m_uFlags & AEntityFlags::LOD_Mask) == AEntityFlags::LOD_High && IsFlagged(AEntityFlags::FLAG_Visible)) {
        TMatrix44 oMatrix = TMatrix44::IDENTITY;
        oMatrix.SetTranslation3(m_oMatrix.GetTranslation().AsVector3());
        if (m_oEffect.IsFinished())
            m_oEffect.TriggerEffect(oMatrix);
        else
            m_oEffect.SetTransform(oMatrix);
    } else {
        if (!m_oEffect.IsFinished())
            m_oEffect.StopInstant();
    }
    m_oEffect.Update(a_fDeltaTime);
}

// Picked up: gives off a particle and goes away.
void APickupBonusLevel::Hide()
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

void APickupBonusLevel::SetVisible(TBOOL a_bValue)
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

void APickupBonusLevel::OnLODChanging(TINT a_iLOD)
{
    if (a_iLOD != AEntityFlags::LOD_High) {
        if (!m_oEffect.IsFinished())
            m_oEffect.StopInstant();
    }
    APickup::OnLODChanging(a_iLOD);
}
