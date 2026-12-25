// Unit 0x7F161E30-0x7F162148: AEntityModelComponent, as in OpenToshi.
#include <new>
#include "game/AEntityModelComponent.h"
#include "game/AModelInstance.h"
#include "toshi/TMatrix44.h"
#include "game/AModelFactory.h"


// The corrections of models. Only the second one is used: it turns the
// entity's matrix into the model's (x and z negated).
TMatrix44 g_mEntityModelTurnX(1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
TMatrix44 g_mEntityModelTurnY(-1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
TMatrix44 g_mEntityModelTurnXBack(1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
TMatrix44 g_mEntityModelTurnXY(-1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);

AEntityModelComponent::AEntityModelComponent(ABaseEntity *a_pEntity, const TCHAR *a_szModelName)
    : AEntityComponent(a_pEntity)
{
    m_pModelInstance = AModelFactory::ms_pSingleton->CreateInstance(a_szModelName, 1);
    m_bModelLoaded = m_pModelInstance->m_pModel->IsLoaded();
}

AEntityModelComponent::~AEntityModelComponent()
{
    AModelFactory::ms_pSingleton->DestroyInstance(m_pModelInstance);
}

void AEntityModelComponent::Tick(TFLOAT a_fDeltaTime)
{
    m_pModelInstance->Update(a_fDeltaTime);
}

void AEntityModelComponent::SetTransform(const TMatrix44 &a_rcMatrix)
{
    AModelInstance *pInstance = m_pModelInstance;
    TMatrix44 mTransform = a_rcMatrix * g_mEntityModelTurnY;
    pInstance->SetMatrix(mTransform);
}
