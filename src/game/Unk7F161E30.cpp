// Unit 0x7F161E30-0x7F162148: AEntityModelComponent, as in OpenToshi.
#include <new>
#include "game/AEntityModelComponent.h"
#include "game/AModelInstance.h"
#include "toshi/TMatrix44.h"
#include "toshi/TModelManager.h"

// The model of an AModelInstance, as far as this file uses it.
class TModelSub44 {
public:
    TBOOL IsLoaded() const { return (m_uiFlags >> 1) & 1; }

    TUINT8 m_aUnk00[0x34];
    TUINT8 m_uiFlags; // 0x34
};

extern TModelManager *lbl_80135124;

// The corrections of models. Only the second one is used: it turns the
// entity's matrix into the model's (x and z negated).
TMatrix44 lbl_800CFAB0(1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
TMatrix44 lbl_800CFAF0(-1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
TMatrix44 lbl_800CFB30(1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
TMatrix44 lbl_800CFB70(-1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);

AEntityModelComponent::AEntityModelComponent(ABaseEntity *a_pEntity, const TCHAR *a_szModelName)
    : AEntityComponent(a_pEntity)
{
    m_pModelInstance = lbl_80135124->CreateModelInstance(a_szModelName, 1);
    m_bModelLoaded = m_pModelInstance->m_pUnk44->IsLoaded();
}

AEntityModelComponent::~AEntityModelComponent()
{
    lbl_80135124->DestroyModelInstance(m_pModelInstance);
}

void AEntityModelComponent::Tick(TFLOAT a_fDeltaTime)
{
    m_pModelInstance->Update(a_fDeltaTime);
}

void AEntityModelComponent::SetTransform(const TMatrix44 &a_rcMatrix)
{
    AModelInstance *pInstance = m_pModelInstance;
    TMatrix44 mTransform = a_rcMatrix * lbl_800CFAF0;
    pInstance->SetMatrix(mTransform);
}
