// AModelLoader: the materials of the models.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TMemory.h"
#include "toshi/TModel.h"
#include "toshi/TStringManager.h"
#include "game/AMaterialManager.h"
#include "game/AModelLoader.h"
#include "game/ASkinShader.h"
#include "game/ATextureLibraryManager.h"
#include "game/AWorldMaterialHAL.h"
#include "game/AWorldShader.h"
#include "toshi/TTextureFactoryHAL.h"
#include "string.h"

extern TBOOL (*g_cbModelLoaderTMD)(void *a_pFile, TModel *a_pModel);

AModelFileMaterials AModelLoader::ms_oFileMaterials;

TClass *AModelLoader::GetClass() const { return &ms_oClass; }

// After GetClass: the first global names the static initialiser.
template <> AModelLoader *TSingleton<AModelLoader>::ms_pSingleton = TNULL;

TINT g_iUnusedModelLoader0 = 0;
TINT g_iUnusedModelLoader1 = 0;
TINT g_iUnusedModelLoader2 = 0;
TINT g_iUnusedModelLoader3 = 0;
TINT g_iUnusedModelLoader4 = 0;

static TMaterial *s_pDefaultMaterial0 = TNULL;
static TMaterial *s_pDefaultMaterial1 = TNULL;
static TMaterial *s_pDefaultMaterial2 = TNULL;

TObject *AModelLoader::CreateTObject() { return (TObject *)new AModelLoader(); }
TObject *AModelLoader::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AModelLoader(); }
void AModelLoader::InitialiseClass() {}
void AModelLoader::DeinitialiseClass() {}
TClass AModelLoader::ms_oClass("AModelLoader", &TObject::ms_oClass, AModelLoader::CreateTObject, AModelLoader::CreateTObjectInPlace,
                       AModelLoader::InitialiseClass, AModelLoader::DeinitialiseClass, 0x10000,
                       sizeof(AModelLoader), 4);

AModelFileMaterial s_aFileMaterials[150];
AModelLoader::MaterialNode s_aMaterialNodes[512];
T2DList<AModelLoader::MaterialNode> s_oFreeMaterials;
T2DList<AModelLoader::MaterialNode> s_oMaterials;

TBOOL AModelLoader::AModelLoaderLoadTMDCallback(void *a_pFile, TModel *a_pModel)
{
    return TFALSE;
}

TBOOL AModelLoader::AModelLoaderLoadTRBCallback(TTRB *a_pTRB, TModel *a_pModel)
{
    return ms_pSingleton->LoadTRB(a_pTRB, a_pModel);
}

AModelLoader::AModelLoader()
{
    g_cbModelLoaderTMD = AModelLoaderLoadTMDCallback;
    TModel::ms_cbModelLoaderTRB = AModelLoaderLoadTRBCallback;
    for (TINT i = 0; i < 512; i++)
        s_oFreeMaterials.PushBack(&s_aMaterialNodes[i]);
    AModelLoader::ms_oFileMaterials.m_iNumEntries = 0;
}

AModelLoader::~AModelLoader()
{
    s_oFreeMaterials.RemoveAll();
    TMaterial *pMaterial0 = s_pDefaultMaterial0;
    if (pMaterial0) {
        pMaterial0->OnDestroy();
        delete pMaterial0;
        s_pDefaultMaterial0 = TNULL;
    }
    TMaterial *pMaterial1 = s_pDefaultMaterial1;
    if (pMaterial1) {
        pMaterial1->OnDestroy();
        delete pMaterial1;
        s_pDefaultMaterial1 = TNULL;
    }
    TMaterial *pMaterial2 = s_pDefaultMaterial2;
    if (pMaterial2) {
        pMaterial2->OnDestroy();
        delete pMaterial2;
        s_pDefaultMaterial2 = TNULL;
    }
}

// Two leftovers that do nothing.
static void Unk7F023578(TMaterial *a_pMaterial, const TCHAR *a_szName);

static void Unk7F023558(TMaterial *a_pMaterial, const TCHAR *a_szName)
{
    Unk7F023578(a_pMaterial, a_szName);
}

static void Unk7F023578(TMaterial *a_pMaterial, const TCHAR *a_szName)
{
}

static TBOOL Unk7F02357C(const TCHAR *a_szName)
{
    return TFALSE;
}

static TMaterial *GetCreatedMaterial(const TString8 &a_rcName)
{
    TMaterial *pMaterial = TNULL;
    for (T2DList<AModelLoader::MaterialNode>::Iterator it = s_oMaterials.Begin(), itEnd = s_oMaterials.End(); it != itEnd; ++it) {
        if (a_rcName.Compare(it->m_szName) == 0) {
            pMaterial = it->m_pMaterial;
            it->m_iReferenceCount++;
            break;
        }
    }
    return pMaterial;
}

static TBOOL HasAlpha(TTextureResourceHAL *a_pTexture)
{
    TBOOL bAlpha = TFALSE;
    if (a_pTexture->GetGXFormat() == 5 || a_pTexture->GetGXFormat() == 6 ||
        ((a_pTexture->GetGXFormat() == 8 || a_pTexture->GetGXFormat() == 9 || a_pTexture->GetGXFormat() == 10) &&
         (a_pTexture->GetGXTlutFormat() == 2 || a_pTexture->GetGXTlutFormat() == 0)))
        bAlpha = TTRUE;
    return bAlpha;
}

static TTextureResourceHAL *GetInvalidTexture()
{
    return g_pTextureFactory->m_pChecker;
}

static AModelFileMaterial *FindFileMaterial(const TString8 &a_rcName)
{
    AModelFileMaterial *pFound = TNULL;
    for (TINT i = 0; i < AModelLoader::ms_oFileMaterials.m_iNumEntries; i++) {
        AModelFileMaterial *pMaterial = &s_aFileMaterials[i];
        if (TStringManager::String8CompareNoCase(pMaterial->m_szName, a_rcName) == 0) {
            pFound = pMaterial;
            break;
        }
    }
    return pFound;
}

static TTextureResourceHAL *GetSecondTexture(TMaterialLibrary *a_pLibrary)
{
    TTextureResourceHAL *pTexture = TNULL;
    const TCHAR *szTexture = a_pLibrary->GetTextureName(1);
    AT2TextureNode *pNode = ATextureLibraryManager::ms_pSingleton->FindTexture(szTexture);
    if (pNode) {
        pTexture = pNode->m_pTexture;
    } else {
        TString8 strError;
        strError.Format("Got invalid second pass texture [%s] on material [%s]", szTexture, a_pLibrary->m_szName);
    }
    if (pTexture == TNULL)
        pTexture = GetInvalidTexture();
    return pTexture;
}

static void SetWorldBlendMode(TINT a_eBlendMode, AWorldMaterial *a_pMaterial, TINT a_iStage)
{
    switch (a_eBlendMode) {
    case TMaterialTableEntry::BlendMode_Translucent:
        a_pMaterial->SetBlendMode(AWorldMaterial::BLENDMODE_TRANSLUCENT, a_iStage);
        break;
    case TMaterialTableEntry::BlendMode_Modulate:
        a_pMaterial->SetBlendMode(AWorldMaterial::BLENDMODE_MODULATE, a_iStage);
        break;
    case TMaterialTableEntry::BlendMode_Additive:
        a_pMaterial->SetBlendMode(AWorldMaterial::BLENDMODE_ADDITIVE, a_iStage);
        break;
    case TMaterialTableEntry::BlendMode_Subtractive:
        a_pMaterial->SetBlendMode(AWorldMaterial::BLENDMODE_SUBTRACTIVE, a_iStage);
        break;
    case TMaterialTableEntry::BlendMode_ZPass:
        a_pMaterial->SetBlendMode(AWorldMaterial::BLENDMODE_ZPASS, a_iStage);
        break;
    case TMaterialTableEntry::BlendMode_NoZWrite:
        a_pMaterial->SetBlendMode(AWorldMaterial::BLENDMODE_NOZWRITE, a_iStage);
        break;
    case TMaterialTableEntry::BlendMode_NoZWriteAlpha:
        a_pMaterial->SetBlendMode(AWorldMaterial::BLENDMODE_NOZWRITEALPHA, a_iStage);
        break;
    default:
        a_pMaterial->SetBlendMode(AWorldMaterial::BLENDMODE_DEFAULT, a_iStage);
        break;
    }
}

TBOOL AModelLoader::HasTexture(const TCHAR *a_szName, TINT a_iTexture)
{
    AModelFileMaterial *pMaterial = FindFileMaterial(TString8(a_szName));
    if (pMaterial && pMaterial->m_aszTextures[a_iTexture] && strlen(pMaterial->m_aszTextures[a_iTexture]) != 0)
        return TTRUE;
    return TFALSE;
}

void AModelLoader::GetMaterial(TShader *a_pShader, const TCHAR *a_szName, TMaterial *&a_rpMaterial,
                               TMaterialLibrary *&a_rpLibrary, AUVAnimation *&a_rpAnimation, TINT a_iTexture)
{
    a_rpMaterial = TNULL;
    AMaterialManager::ms_pSingleton->Find(TString8(a_szName), a_rpLibrary, a_rpAnimation);

    const TCHAR *szPrefix = a_pShader->GetShaderPrefix();
    if (TStringManager::String8Length(szPrefix) == 0)
        return;

    TString8 strName(szPrefix);
    if (a_iTexture != 1)
        strName.Concat("ALT");
    strName.Concat(a_szName);

    TMaterial *pMaterial = GetCreatedMaterial(strName);
    if (pMaterial) {
        a_rpMaterial = pMaterial;
        return;
    }

    TTextureResourceHAL *pTexture = TNULL;
    const TCHAR *szTexture = "";
    if (a_rpLibrary)
        szTexture = a_rpLibrary->GetTextureName(0);
    if (TStringManager::String8CompareNoCase("", szTexture) != 0) {
        AT2TextureNode *pNode = ATextureLibraryManager::ms_pSingleton->FindTexture(szTexture);
        if (pNode) {
            pTexture = pNode->m_pTexture;
        } else if (a_iTexture == 1) {
            TString8 strError;
            strError.Format("Got invalid texture from material editor [%s] on material [%s]\n", szTexture, a_szName);
        }
        if (pTexture == TNULL)
            pTexture = GetInvalidTexture();
    }

    if (pTexture == TNULL) {
        AModelFileMaterial *pFileMaterial = FindFileMaterial(TString8(a_szName));
        szTexture = "invalid";
        if (pFileMaterial) {
            szTexture = pFileMaterial->m_aszTextures[a_iTexture];
            AT2TextureNode *pNode = ATextureLibraryManager::ms_pSingleton->FindTexture(szTexture);
            if (pNode) {
                pTexture = pNode->m_pTexture;
            } else if (a_iTexture == 1) {
                const TCHAR *szFirst = pFileMaterial->m_aszTextures[1];
                if (szFirst) {
                    TString8 strError;
                    strError.Format("Got invalid texture [%s] on material [%s]\n", szFirst, a_szName);
                }
            }
        }
        if (pTexture == TNULL)
            pTexture = GetInvalidTexture();
    }

    TINT eBlendMode = TMaterialTableEntry::BlendMode_Opaque;
    if ((!a_rpLibrary || (eBlendMode = a_rpLibrary->GetEntry(0).m_eBlendMode) == 0) && HasAlpha(pTexture))
        eBlendMode = TMaterialTableEntry::BlendMode_Translucent;

    TUINT32 uiOrderFlags = 0;
    if (a_rpLibrary) {
        switch (a_rpLibrary->m_eOrderTable) {
        case TMaterialLibrary::OrderTable_Second:
            uiOrderFlags = 0x40;
            break;
        case TMaterialLibrary::OrderTable_Third:
            uiOrderFlags = 0x80;
            break;
        }
    }

    TUINT32 uiCullFlags = 0;
    if (a_rpLibrary) {
        switch (a_rpLibrary->m_eCullMode) {
        case TMaterialLibrary::CullMode_Back:
            uiCullFlags = 2;
            break;
        case TMaterialLibrary::CullMode_Front:
            uiCullFlags = 4;
            break;
        case TMaterialLibrary::CullMode_None:
            uiCullFlags = 1;
            break;
        }
    }

    const TCHAR *szTexture2 = TNULL;
    if (a_pShader->IsA(&ASkinShader::ms_oClass)) {
        ASkinMaterial *pSkinMaterial = static_cast<ASkinShader *>(a_pShader)->CreateMaterial(TNULL);
        if (uiOrderFlags != 0)
            pSkinMaterial->SetFlags(uiOrderFlags, TTRUE);
        switch (eBlendMode) {
        case TMaterialTableEntry::BlendMode_NoZWriteAlpha:
        case TMaterialTableEntry::BlendMode_Translucent:
            pSkinMaterial->Create(ASkinMaterial::BLENDMODE_TRANSLUCENT);
            break;
        case TMaterialTableEntry::BlendMode_Modulate:
            pSkinMaterial->Create(ASkinMaterial::BLENDMODE_MODULATE);
            break;
        case TMaterialTableEntry::BlendMode_Additive:
            pSkinMaterial->Create(ASkinMaterial::BLENDMODE_ADDITIVE);
            break;
        case TMaterialTableEntry::BlendMode_Subtractive:
            pSkinMaterial->Create(ASkinMaterial::BLENDMODE_SUBTRACTIVE);
            break;
        case TMaterialTableEntry::BlendMode_ZPass:
            pSkinMaterial->Create(ASkinMaterial::BLENDMODE_ZPASS);
            break;
        case TMaterialTableEntry::BlendMode_NoZWrite:
        default:
            pSkinMaterial->Create(ASkinMaterial::BLENDMODE_DEFAULT);
            break;
        }
        pSkinMaterial->SetTexture(0, pTexture);
        if (a_rpLibrary && a_rpLibrary->m_iNumEntries > 1 && a_rpLibrary->GetEntry(1).m_eAnimation == 4) {
            szTexture2 = a_rpLibrary->GetEntry(1).m_szTexture;
            pSkinMaterial->SetTextureNum(2);
            pSkinMaterial->SetTexture(1, GetSecondTexture(a_rpLibrary));
            pSkinMaterial->EnableEnvMap(1, 1);
            pSkinMaterial->SetBlendMode(ASkinMaterial::BLENDMODE_ADDITIVE, 1);
        } else {
            pSkinMaterial->SetTextureNum(1);
        }
        pMaterial = pSkinMaterial;
    } else if (a_pShader->IsA(&AWorldShader::ms_oClass)) {
        AWorldMaterial *pWorldMaterial = static_cast<AWorldShader *>(a_pShader)->CreateMaterial(TNULL);
        if (uiOrderFlags != 0)
            pWorldMaterial->SetFlags(uiOrderFlags, TTRUE);
        pWorldMaterial->Create(AWorldMaterial::BLENDMODE_DEFAULT);
        SetWorldBlendMode(eBlendMode, pWorldMaterial, 0);
        pWorldMaterial->SetTexture(0, pTexture);
        if (a_rpLibrary && a_rpLibrary->m_iNumEntries > 1) {
            pWorldMaterial->SetTextureNum(2);
            SetWorldBlendMode(a_rpLibrary->GetEntry(1).m_eBlendMode, pWorldMaterial, 1);
            pWorldMaterial->SetTexture(1, GetSecondTexture(a_rpLibrary));
            szTexture2 = a_rpLibrary->GetEntry(1).m_szTexture;
            static_cast<AWorldMaterialHAL *>(pWorldMaterial)->m_aiStageModes[0] = AWorldMaterialHAL::STAGE_TwoTextures;
            static_cast<AWorldMaterialHAL *>(pWorldMaterial)->m_aiStageModes[1] = AWorldMaterialHAL::STAGE_TwoTextures;
        } else {
            pWorldMaterial->SetTextureNum(1);
        }
        Unk7F023558(pWorldMaterial, a_szName);
        pMaterial = pWorldMaterial;
    }
    if (uiCullFlags != 0)
        pMaterial->SetFlags(uiCullFlags, TTRUE);
    if (Unk7F02357C(a_szName))
        pMaterial->SetFlags(0x20, TTRUE);

    MaterialNode *pNode = s_oFreeMaterials.PopFront();
    pNode->m_pMaterial = pMaterial;
    pNode->m_iReferenceCount = 1;
    TStringManager::String8Copy(pNode->m_szTexture, szTexture, sizeof(pNode->m_szTexture));
    TStringManager::String8Copy(pNode->m_szName, strName, sizeof(pNode->m_szName));
    if (strName.Length() <= 30) {
        pMaterial->SetName(strName.GetBuffer());
    } else {
        strName[31] = 0;
        pMaterial->SetName(strName.GetBuffer());
    }
    if (szTexture2)
        TStringManager::String8Copy(pNode->m_szTexture2, szTexture2, sizeof(pNode->m_szTexture2));
    else
        pNode->m_szTexture2[0] = 0;
    s_oMaterials.InsertAfter(pNode);
    a_rpMaterial = pMaterial;
}

void AModelLoader::DestroyMaterial(TMaterial *a_pMaterial)
{
    for (T2DList<MaterialNode>::Iterator it = s_oMaterials.Begin(), itEnd = s_oMaterials.End(); it != itEnd; ++it) {
        if (a_pMaterial == it->m_pMaterial) {
            it->m_iReferenceCount--;
            if (it->m_iReferenceCount <= 0) {
                it->Remove();
                TMaterial *pMaterial = it->m_pMaterial;
                pMaterial->OnDestroy();
                delete pMaterial;
                it->m_pMaterial = TNULL;
                s_oFreeMaterials.InsertAfter(it);
            }
            return;
        }
    }
}

static void SetMaterialTexture(TMaterial *a_pMaterial, const TCHAR *a_szTexture, TINT a_iTexture)
{
    TTextureResourceHAL *pTexture;
    AT2TextureNode *pNode = ATextureLibraryManager::ms_pSingleton->FindTexture(a_szTexture);
    if (pNode == TNULL || (pTexture = pNode->m_pTexture) == TNULL) {
        ATextureLibraryManager::ms_pSingleton->WalkTextures();
        pTexture = g_pTextureFactory->m_pChecker;
    }
    if (a_pMaterial->IsA(&ASkinMaterial::ms_oClass) || a_pMaterial->IsA(&AWorldMaterial::ms_oClass))
        a_pMaterial->SetTexture(a_iTexture, pTexture);
}

void AModelLoader::UpdateTextures()
{
    for (T2DList<MaterialNode>::Iterator it = s_oMaterials.Begin(), itEnd = s_oMaterials.End(); it != itEnd; ++it) {
        SetMaterialTexture(it->m_pMaterial, it->m_szTexture, 0);
        if (TStringManager::String8Length(it->m_szTexture2) != 0)
            SetMaterialTexture(it->m_pMaterial, it->m_szTexture2, 1);
    }
}
