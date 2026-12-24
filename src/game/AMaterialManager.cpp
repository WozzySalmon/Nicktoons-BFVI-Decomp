// The settings of the game's materials (OpenToshi's AMaterialManager).
#include <new>
#include "toshi/TTextureNames.h"
#include "game/AWorldShader.h"
#include "game/AMaterialManager.h"
#include "game/AUVAnimation.h"
#include "toshi/TMemory.h"
#include "toshi/TModel.h"
#include "toshi/TStringManager.h"

AMaterialManager *AMaterialManager::ms_pSingleton = TNULL;

AMaterialManager::AMaterialManager() : m_bPaused(TFALSE), m_fTime(0.0f)
{
    m_oTRB.Load("Data/materials.trb", 0);
    m_pRoot = (Root *)m_oTRB.GetSymbolAddress("Root");
    m_pAnimations = new AUVAnimation[m_pRoot->m_iCount];
    InitAnimations();
}

void AMaterialManager::InitAnimations()
{
    for (TINT i = 0; i < m_pRoot->m_iCount; i++) {
        TINT eType = m_pRoot->m_pMaterials[i].GetEntry(0).m_eAnimation;
        switch (eType) {
        case 1:
            m_pAnimations[i].SetupOffset();
            break;
        case 2:
        case 3:
            m_pAnimations[i].SetupSprite(eType == 3);
            break;
        default:
            m_pAnimations[i].SetupNone();
            break;
        }
    }
}

AMaterialManager::~AMaterialManager()
{
    delete[] m_pAnimations;
    m_pRoot = TNULL;
}

void AMaterialManager::Find(const TString8 &a_rcName, TMaterialLibrary *&a_rpMaterial, AUVAnimation *&a_rpAnimation)
{
    a_rpMaterial = TNULL;
    a_rpAnimation = TNULL;
    for (TINT i = 0; i < m_pRoot->m_iCount; i++) {
        TMaterialLibrary *pMaterial = &m_pRoot->m_pMaterials[i];
        if (TStringManager::String8CompareNoCase(pMaterial->m_szName, a_rcName.GetBuffer()) == 0) {
            a_rpMaterial = pMaterial;
            if (m_pAnimations[i].GetType() != AUVAnimation::TYPE_NONE)
                a_rpAnimation = &m_pAnimations[i];
            return;
        }
    }
}

void AMaterialManager::UpdateUVs(TModelInstance *a_pInstance)
{
    if (m_bPaused)
        return;

    TModelLOD &rLOD = a_pInstance->m_pModel->m_LODs[a_pInstance->m_iCurrentLOD];
    for (TINT i = 0; i < rLOD.iNumMeshes; i++) {
        AMesh *pMesh = (AMesh *)rLOD.ppMeshes[i];
        AUVAnimation *pAnimation = pMesh->m_pAnimation;
        if (pAnimation) {
            AWorldMaterial *pMaterial = (AWorldMaterial *)pMesh->m_pMaterial;
            TMaterialTableEntry &rEntry = pMesh->m_pLibrary->GetEntry(0);
            TFLOAT fU = 0.0f;
            TFLOAT fV = 0.0f;
            pAnimation->Update(rEntry, fU, fV, m_uiFrame, m_fTime);
            pMaterial->SetTextureOffset(0, fU, fV);
        }
    }
}

// The names of a material's settings. The linker dropped these; only the names
// are left.
const TCHAR *AMaterialManager::GetBlendModeName(TINT a_iMode)
{
    switch (a_iMode) {
    case 0:
        return "BlendMode_Opaque";
    case 1:
        return "BlendMode_Modulate";
    case 2:
        return "BlendMode_Additive";
    case 3:
        return "BlendMode_Subtractive";
    case 4:
        return "BlendMode_ZPass";
    case 5:
        return "BlendMode_NoZWrite";
    case 6:
        return "BlendMode_NoZWriteAlpha";
    case 7:
        return "BlendMode_Translucent";
    default:
        return "Unknown blend mode";
    }
}

const TCHAR *AMaterialManager::GetOrderTableName(TINT a_iTable)
{
    switch (a_iTable) {
    case 0:
        return "OrderTable_First";
    case 1:
        return "OrderTable_Second";
    case 2:
        return "OrderTable_Third";
    default:
        return "Unknown order table";
    }
}

const TCHAR *AMaterialManager::GetCullModeName(TINT a_iMode)
{
    switch (a_iMode) {
    case 0:
        return "CullMode_Default";
    case 1:
        return "CullMode_Back";
    case 2:
        return "CullMode_Front";
    case 3:
        return "CullMode_None";
    default:
        return "Unknown cull mode";
    }
}
