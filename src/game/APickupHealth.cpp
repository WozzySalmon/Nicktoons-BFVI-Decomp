// Unit 0x7F13E260-0x7F13E924: APickupHealth, health.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "game/APickupSolid.h"
#include "game/AFXCompositionInstance.h"
#include "game/AEntityFlags.h"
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

class APickupHealth : public APickupSolid {
    TDECLARE_CLASS();

public:
    APickupHealth();
    virtual ~APickupHealth();

    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void OnLODChanging(TINT a_iUnk);
    virtual void SetVisible(TBOOL a_bValue);
    virtual void Hide();
    virtual TINT GetAmount() { return ((TPickupData *)GetTypeData())->m_iUnk08; }
    virtual const TCHAR *GetModelName() { return ((TPickupData *)GetTypeData())->m_szModel; }
    virtual TFLOAT GetDyingTime() { return ((TPickupData *)GetTypeData())->m_fUnk0C; }
    virtual TINT GetNumFlashes() { return ((TPickupData *)GetTypeData())->m_iUnk10; }

    AFXCompositionInstance m_oEffect; // 0x140
};

extern APickupData *lbl_801355B4 __asm__("lbl_801355B4");

TClass *APickupHealth::GetClass() const { return &ms_oClass; }
TObject *APickupHealth::CreateTObject() { return (TObject *)(ABaseEntity *)new APickupHealth(); }
TObject *APickupHealth::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)(ABaseEntity *)new (a_pPtr) APickupHealth(); }
void APickupHealth::InitialiseClass() {}
void APickupHealth::DeinitialiseClass() {}
TClass APickupHealth::ms_oClass("APickupHealth", &APickupSolid::ms_oClass, APickupHealth::CreateTObject, APickupHealth::CreateTObjectInPlace,
                       APickupHealth::InitialiseClass, APickupHealth::DeinitialiseClass, 0x10000,
                       sizeof(APickupHealth), 16);

APickupHealth::APickupHealth()
    : APickupSolid(14, 1, 0.0f)
{
    m_iSound = 10;
    m_uiPickupFlags |= 0x18;
    m_oEffect.Initialize("FXC_ModelPickUp_Health");
}

APickupHealth::~APickupHealth()
{
    if (!m_oEffect.IsFinished())
        m_oEffect.StopInstant();
}

// Keeps the effect at the pickup while it is on the screen.
void APickupHealth::Tick(TFLOAT a_fDeltaTime)
{
    APickupSolid::Tick(a_fDeltaTime);
    if ((((AEntityFlags *)m_pFlags)->m_uFlags & 0xE00) == 0x800 && IsFlagged(0x4)) {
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
void APickupHealth::Hide()
{
    APickup::Hide();
    if (m_uiFlashes == 0) {
        TParticleEffectManager *pManager = TParticleSystem::GetSingleton()->m_pEffectManager;
        TINT iIndex = lbl_801355B4->m_iParticleEffect;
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

void APickupHealth::SetVisible(TBOOL a_bValue)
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

void APickupHealth::OnLODChanging(TINT a_iUnk)
{
    if (a_iUnk != 0x800) {
        if (!m_oEffect.IsFinished())
            m_oEffect.StopInstant();
    }
    APickup::OnLODChanging(a_iUnk);
}
