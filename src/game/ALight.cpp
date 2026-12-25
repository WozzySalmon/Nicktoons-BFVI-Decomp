// Unit 0x7F144914-0x7F144F04: ALight, the base of the lights.
#include <new>
#include "toshi/TColor.h"
#include "toshi/TObject.h"
#include "toshi/TVector4.h"
#include "game/ABaseEntity.h"
#include "game/ALight.h"
#include "game/AModelInstance.h"
#include "game/AEntityParams.h"
#include "game/AEntityFlags.h"
#include "game/AEntityHash.h"
#include "game/AEntityModelComponent.h"

TFLOAT powf(TFLOAT a_fX, TFLOAT a_fY) __asm__("__ieee754_powf");
void AEntityParams_GetVector(void *, TVector4 &, const char *) __asm__("GetVector__13AEntityParamsP8TVector4PCc");
void AEntityParams_GetBool(void *, TBOOL *, const char *) __asm__("GetBool__13AEntityParamsPiPCc");
void AEntityParams_GetFloat(void *, TFLOAT *, const char *) __asm__("GetFloat__13AEntityParamsPfPCc");

TDEFINE_CLASS_NORUNTIME(ALight, ABaseEntity, 0x0, 1);

ALight::ALight()
    : m_uiColour(0xff000000), m_uiFlags(1), m_fRadius(-1.0f)
{
}

ALight::~ALight()
{
    ALightManager *pManager = g_pLightManager;
    while (!m_oList.IsEmpty()) {
        ALightNode *pNode = m_oList.PopBack();
        pManager->FreeNode(pNode);
    }
}

void ALight::PostCreate()
{
    g_pLightManager->AddLight(this);
    TFLOAT fRadius = powf(m_fRadius * m_fRadius * (1.0f / 3.0f), 0.5f);
    TVector4 vec(fRadius, fRadius, fRadius, 1.0f);
    SetBBox(vec);
    Unk38();
}

void ALight::ProcessParams(AEntityParams *a_pBlock)
{
    ABaseEntity::ProcessParams(a_pBlock);
    TVector4 vec;
    AEntityParams_GetVector(a_pBlock, vec, "Colour");
    m_uiColour = ((TUINT32)(TUINT8)(vec.x * 255.0f) << 24) |
                 ((TUINT32)(TUINT8)(vec.y * 255.0f) << 16) |
                 ((TUINT32)(TUINT8)(vec.z * 255.0f) << 8);
    TBOOL bOn;
    AEntityParams_GetBool(a_pBlock, &bOn, "On");
    if (bOn) {
        m_uiFlags |= 1;
    } else {
        m_uiFlags &= ~1;
    }
    AEntityParams_GetFloat(a_pBlock, &m_fRadius, "Radius");
}

// Lights the entities around the light: gives back the old list, then
// searches again if the light is in a visible part of the level.
void ALight::FindEntities()
{
    ALightManager *pManager = g_pLightManager;
    ALightNode *pNode;
    while (!m_oList.IsEmpty()) {
        pNode = m_oList.PopBack();
        AModelInstance *pModel = pNode->m_pEntity->GetModelComponent()->m_pModelInstance;
        pModel->SetUseOwnLight(TFALSE);
        pModel->SetUseOwnAmbient(TFALSE);
        pManager->FreeNode(pNode);
    }
    TUINT32 uiArea = ((AEntityFlags *)m_pFlags)->m_uFlags & AEntityFlags::LOD_Mask;
    if (uiArea == 0x800 || uiArea == 0x400) {
        TUINT32 uiCount;
        AHasModelFilter oFilter;
        AEntityHashResult *pResults = AEntityHash::ms_pSingleton->Query(m_oMatrix.GetTranslation(), m_fEntityRadius, &uiCount, &oFilter, 1, 500, 0, 1);
        for (TUINT32 i = 0; i < uiCount; i++) {
            ABaseEntity *pEntity = pResults[i].m_pEntity;
            pNode = pManager->AllocNode();
            if (pNode == TNULL)
                break;
            pNode->m_pEntity = pEntity;
            m_oList.PushBack(pNode);
        }
    }
}

void ALight::PreRenderUpdate()
{
    T2DList<ALightNode>::Iterator it = m_oList.Begin();
    T2DList<ALightNode>::Iterator end = m_oList.End();
    while (it != end) {
        LightEntity(it->m_pEntity);
        ++it;
    }
}
