// The textures of a ".ttl" file (Unite's game/AMaterialLibrary.cpp).
#include "dolphin/gxenum.h"
#include <new>
#include "toshi/TEmptyName.h"
#include "toshi/TRenderGCInterface.h"
#include "toshi/TStringManager.h"
#include "game/AMaterialLibraryManagerList.h"
#include "toshi/TTextureFactoryHAL.h"

// The file's "TTL" symbol.
struct TTL {
    TINT m_iNum;                      // 0x0
    TTextureDescription *m_pItems; // 0x4
};

ATextureData::ATextureData()
{
    m_iUnused00 = 0;
    m_pTexture = TNULL;
}

ATextureData::~ATextureData()
{
}

TBOOL ATextureData::Create(void *a_pDescription)
{
    TTextureDescription *pDesc = static_cast<TTextureDescription *>(a_pDescription);

    Destroy();

    TINT iFlags = 0;
    TUINT uiFormat = GX_TF_RGBA8;
    TUINT uiType = GX_TL_RGB565;
    TTextureFactoryHAL *pFactory = static_cast<TRenderGCInterface *>(TRenderInterface::ms_pSingleton)->m_pTextureFactory;
    switch (pDesc->m_uiFormat) {
    case TTextureDescription::FORMAT_INTENSITY4: uiFormat = GX_TF_I4; break;
    case TTextureDescription::FORMAT_INTENSITY4A: uiFormat = GX_TF_IA4; break;
    case TTextureDescription::FORMAT_INTENSITY8: uiFormat = GX_TF_I8; break;
    case TTextureDescription::FORMAT_INTENSITY8A: uiFormat = GX_TF_IA8; break;
    case TTextureDescription::FORMAT_RGB565: uiFormat = GX_TF_RGB565; break;
    case TTextureDescription::FORMAT_RGB5A3: uiFormat = GX_TF_RGB5A3; break;
    case TTextureDescription::FORMAT_RGBA8: break;
    case TTextureDescription::FORMAT_CMPR: uiFormat = GX_TF_CMPR; break;
    case TTextureDescription::FORMAT_Z8: uiFormat = GX_TF_Z8; break;
    case TTextureDescription::FORMAT_Z16: uiFormat = GX_TF_Z16; break;
    case TTextureDescription::FORMAT_Z24X8: uiFormat = GX_TF_Z24X8; break;
    case TTextureDescription::FORMAT_INDEX4: uiFormat = GX_TF_C4; break;
    case TTextureDescription::FORMAT_INDEX4A: uiFormat = GX_TF_C4; uiType = GX_TL_RGB5A3; break;
    case TTextureDescription::FORMAT_INDEX8: uiFormat = GX_TF_C8; break;
    case TTextureDescription::FORMAT_INDEX8A: uiFormat = GX_TF_C8; uiType = GX_TL_RGB5A3; break;
    case TTextureDescription::FORMAT_INDEX8DUAL: iFlags = TTextureResourceHAL::FLAG_TwoMaps; uiFormat = GX_TF_C8; uiType = GX_TL_IA8; break;
    }
    m_pTexture = pFactory->CreateTexture(uiFormat, uiType, pDesc->m_uiWidth, pDesc->m_uiHeight, iFlags | TTextureResourceHAL::FLAG_MakeMipmaps, pDesc->m_uiNumMipLevels, pDesc->m_pData, pDesc->m_pPalette1, pDesc->m_pPalette2);
    return TTRUE;
}

void ATextureData::Destroy()
{
    if (m_pTexture != TNULL) {
        m_pTexture->Delete();
        m_pTexture = TNULL;
    }
}

AMaterialLibrary::AMaterialLibrary()
    : m_oStr08(), m_pBlock(TNULL)
{
}

AMaterialLibrary::~AMaterialLibrary()
{
}

void AMaterialLibrary::DestroyTextures()
{
    for (TINT i = 0; i < m_oTextures.Size(); i++) {
        m_oTextures.m_pData[i].m_oData.Destroy();
        m_oTextures.m_pData[i].m_oName = "";
    }
    m_oTextures.m_pData = TNULL;
    m_oTextures.m_iCount = 0;
    delete[] m_pBlock;
}

TBOOL AMaterialLibrary::LoadTRBFile(TTRB *a_pTRB)
{
    LoadTTLData(a_pTRB->GetSymbolAddress("TTL"));
    return TTRUE;
}

TBOOL AMaterialLibrary::LoadTTLData(void *a_pTextures)
{
    TTL *pTextures = static_cast<TTL *>(a_pTextures);
    TINT iCount = 0;
    DestroyTextures();
    ATextureArray *pArray;
    if (AMaterialLibraryManagerList::ms_iSkipLoadedTextures == 1) {
        TINT i = 0;
        AMaterialLibraryManagerList *pLoader = AMaterialLibraryManagerList::ms_pSingleton;
        pArray = &m_oTextures;
        for (; i < pTextures->m_iNum; i++) {
            TTextureDescription *pDesc = &pTextures->m_pItems[i];
            if (pLoader->FindTexture(pDesc->m_szName, TNULL, TNULL) == TNULL)
                iCount++;
        }
    } else {
        iCount = pTextures->m_iNum;
        pArray = &m_oTextures;
    }

    ATexture *pBlock = new ATexture[iCount];
    m_pBlock = pBlock;
    m_oTextures.m_pData = pBlock;
    pArray->m_iCount = iCount;

    TINT iTexture = -1;
    for (TINT j = 0; j < pTextures->m_iNum; j++) {
        TTextureDescription *pDesc = &pTextures->m_pItems[j];
        if (AMaterialLibraryManagerList::ms_iSkipLoadedTextures == 0 || AMaterialLibraryManagerList::ms_pSingleton->FindTexture(pDesc->m_szName, TNULL, TNULL) == TNULL) {
            ATexture *pTexture = &m_oTextures.m_pData[++iTexture];
            pTexture->m_oName = pDesc->m_szName;
            pTexture->m_oData.Create(pDesc);
        }
    }
    return TTRUE;
}

ATexture *AMaterialLibrary::GetTexture(TINT a_iIndex)
{
    return m_oTextures.m_pData + a_iIndex;
}

TINT AMaterialLibrary::FindTextureIndex(const TCHAR *a_szName)
{
    for (TINT i = 0; i < m_oTextures.Size(); i++) {
        if (TStringManager::String8CompareNoCase(m_oTextures.m_pData[i].m_oName, a_szName, -1) == 0)
            return i;
    }
    return -1;
}
