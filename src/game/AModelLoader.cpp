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
#include "game/TTextureFactoryHAL.h"
#include "string.h"

extern TBOOL (*lbl_8013570C)(void *a_pFile, TModel *a_pModel) __asm__("lbl_8013570C");
extern TTextureFactoryHAL *lbl_80135748 __asm__("lbl_80135748");

// The "Materials" symbol of the file being loaded.
extern AModelFileMaterials lbl_801153C0 __asm__("lbl_801153C0");

TClass *AModelLoader::GetClass() const { return &ms_oClass; }

// After GetClass: the first global names the static initialiser.
template <> AModelLoader *TSingleton<AModelLoader>::ms_pSingleton = TNULL;

TINT lbl_80135100 = 0;
TINT lbl_80135104 = 0;
TINT lbl_80135108 = 0;
TINT lbl_8013510C = 0;
TINT lbl_80135110 = 0;

static TMaterial *s_pDefaultMaterial0 __asm__("lbl_80135114") = TNULL;
static TMaterial *s_pDefaultMaterial1 __asm__("lbl_80135118") = TNULL;
static TMaterial *s_pDefaultMaterial2 __asm__("lbl_8013511C") = TNULL;

TObject *AModelLoader::CreateTObject() { return (TObject *)new AModelLoader(); }
TObject *AModelLoader::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AModelLoader(); }
void AModelLoader::InitialiseClass() {}
void AModelLoader::DeinitialiseClass() {}
TClass AModelLoader::ms_oClass("AModelLoader", &TObject::ms_oClass, AModelLoader::CreateTObject, AModelLoader::CreateTObjectInPlace,
                       AModelLoader::InitialiseClass, AModelLoader::DeinitialiseClass, 0x10000,
                       sizeof(AModelLoader), 4);

AModelFileMaterial s_aFileMaterials[150] __asm__("lbl_800ADBC0");
AModelLoader::MaterialNode s_aMaterialNodes[512] __asm__("lbl_800B8930");
T2DList<AModelLoader::MaterialNode> s_oFreeMaterials __asm__("lbl_801361AC");
T2DList<AModelLoader::MaterialNode> s_oMaterials __asm__("lbl_801361B4");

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
    lbl_8013570C = AModelLoaderLoadTMDCallback;
    TModel::ms_cbModelLoaderTRB = AModelLoaderLoadTRBCallback;
    for (TINT i = 0; i < 512; i++)
        s_oFreeMaterials.PushBack(&s_aMaterialNodes[i]);
    lbl_801153C0.m_iNumEntries = 0;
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
    return lbl_80135748->m_pChecker;
}

static AModelFileMaterial *FindFileMaterial(const TString8 &a_rcName)
{
    AModelFileMaterial *pFound = TNULL;
    for (TINT i = 0; i < lbl_801153C0.m_iNumEntries; i++) {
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
    case 7:
        a_pMaterial->SetBlendMode(1, a_iStage);
        break;
    case 1:
        a_pMaterial->SetBlendMode(2, a_iStage);
        break;
    case 2:
        a_pMaterial->SetBlendMode(3, a_iStage);
        break;
    case 3:
        a_pMaterial->SetBlendMode(5, a_iStage);
        break;
    case 4:
        a_pMaterial->SetBlendMode(6, a_iStage);
        break;
    case 5:
        a_pMaterial->SetBlendMode(8, a_iStage);
        break;
    case 6:
        a_pMaterial->SetBlendMode(9, a_iStage);
        break;
    default:
        a_pMaterial->SetBlendMode(0, a_iStage);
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

    TINT eBlendMode = 0;
    if ((!a_rpLibrary || (eBlendMode = a_rpLibrary->GetEntry(0).m_eBlendMode) == 0) && HasAlpha(pTexture))
        eBlendMode = 7;

    TUINT32 uiOrderFlags = 0;
    if (a_rpLibrary) {
        switch (a_rpLibrary->m_eOrderTable) {
        case 1:
            uiOrderFlags = 0x40;
            break;
        case 2:
            uiOrderFlags = 0x80;
            break;
        }
    }

    TUINT32 uiCullFlags = 0;
    if (a_rpLibrary) {
        switch (a_rpLibrary->m_eCullMode) {
        case 1:
            uiCullFlags = 2;
            break;
        case 2:
            uiCullFlags = 4;
            break;
        case 3:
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
        case 6:
        case 7:
            pSkinMaterial->Create(1);
            break;
        case 1:
            pSkinMaterial->Create(2);
            break;
        case 2:
            pSkinMaterial->Create(3);
            break;
        case 3:
            pSkinMaterial->Create(4);
            break;
        case 4:
            pSkinMaterial->Create(7);
            break;
        case 5:
        default:
            pSkinMaterial->Create(0);
            break;
        }
        pSkinMaterial->SetTexture(0, pTexture);
        if (a_rpLibrary && a_rpLibrary->m_iNumEntries > 1 && a_rpLibrary->GetEntry(1).m_eAnimation == 4) {
            szTexture2 = a_rpLibrary->GetEntry(1).m_szTexture;
            pSkinMaterial->SetTextureNum(2);
            pSkinMaterial->SetTexture(1, GetSecondTexture(a_rpLibrary));
            pSkinMaterial->EnableEnvMap(1, 1);
            pSkinMaterial->SetBlendMode(3, 1);
        } else {
            pSkinMaterial->SetTextureNum(1);
        }
        pMaterial = pSkinMaterial;
    } else if (a_pShader->IsA(&AWorldShader::ms_oClass)) {
        AWorldMaterial *pWorldMaterial = static_cast<AWorldShader *>(a_pShader)->CreateMaterial(TNULL);
        if (uiOrderFlags != 0)
            pWorldMaterial->SetFlags(uiOrderFlags, TTRUE);
        pWorldMaterial->Create(0);
        SetWorldBlendMode(eBlendMode, pWorldMaterial, 0);
        pWorldMaterial->SetTexture(0, pTexture);
        if (a_rpLibrary && a_rpLibrary->m_iNumEntries > 1) {
            pWorldMaterial->SetTextureNum(2);
            SetWorldBlendMode(a_rpLibrary->GetEntry(1).m_eBlendMode, pWorldMaterial, 1);
            pWorldMaterial->SetTexture(1, GetSecondTexture(a_rpLibrary));
            szTexture2 = a_rpLibrary->GetEntry(1).m_szTexture;
            static_cast<AWorldMaterialHAL *>(pWorldMaterial)->m_aiStageModes[0] = 5;
            static_cast<AWorldMaterialHAL *>(pWorldMaterial)->m_aiStageModes[1] = 5;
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
        ATextureLibraryManager::ms_pSingleton->Unk7F0317F8();
        pTexture = lbl_80135748->m_pChecker;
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
