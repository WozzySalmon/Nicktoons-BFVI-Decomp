// The textures of a ".ttl" file (Unite's game/Unk7F060D94.cpp).
#include <new>
#include "toshi/TEmptyName.h"
#include "toshi/TRenderGCInterface.h"
#include "toshi/TStringManager.h"
#include "game/TUnk7F086D6C.h"
#include "game/TUnk7F1869B0.h"

// A texture in the file (0x34 bytes).
struct TUnk7F08709CDescription {
    TUINT m_uiFormat;       // 0x0
    const TCHAR *m_szName;  // 0x4
    TUINT m_uiWidth;        // 0x8
    TUINT m_uiHeight;       // 0xC
    TINT m_iUnk10;
    void *m_pData;          // 0x14
    TINT m_iUnk18;
    void *m_pUnk1C;         // 0x1C
    void *m_pUnk20;         // 0x20
    TUINT8 m_aUnk24[8];
    TUINT m_uiUnk2C;        // 0x2C
    TINT m_iUnk30;
};

// The file's "TTL" symbol.
struct TUnk7F087444Textures {
    TINT m_iNum;                      // 0x0
    TUnk7F08709CDescription *m_pItems; // 0x4
};

TUnk7F087060::TUnk7F087060()
{
    m_iUnk00 = 0;
    m_pTexture = TNULL;
}

TUnk7F087060::~TUnk7F087060()
{
}

TBOOL TUnk7F087060::Unk7F08709C(void *a_pDescription)
{
    TUnk7F08709CDescription *pDesc = static_cast<TUnk7F08709CDescription *>(a_pDescription);

    Unk7F087230();

    TINT iFlags = 0;
    TUINT uiFormat = 6;
    TUINT uiType = 1;
    TUnk7F1869B0 *pFactory = static_cast<TRenderGCInterface *>(TRenderInterface::ms_pSingleton)->m_pUnk6A4;
    switch (pDesc->m_uiFormat) {
    case 0x301: uiFormat = 0; break;
    case 0x302: uiFormat = 2; break;
    case 0x303: uiFormat = 1; break;
    case 0x304: uiFormat = 3; break;
    case 0x305: uiFormat = 4; break;
    case 0x306: uiFormat = 5; break;
    case 0x307: break;
    case 0x308: uiFormat = 0xE; break;
    case 0x309: uiFormat = 0x11; break;
    case 0x30A: uiFormat = 0x13; break;
    case 0x30B: uiFormat = 0x16; break;
    case 0x30C: uiFormat = 8; break;
    case 0x30D: uiFormat = 8; uiType = 2; break;
    case 0x30E: uiFormat = 9; break;
    case 0x30F: uiFormat = 9; uiType = 2; break;
    case 0x310: iFlags = 0x10; uiFormat = 9; uiType = 0; break;
    }
    m_pTexture = pFactory->Unk7F186B18(uiFormat, uiType, pDesc->m_uiWidth, pDesc->m_uiHeight, iFlags | 4, pDesc->m_uiUnk2C, pDesc->m_pData, pDesc->m_pUnk1C, pDesc->m_pUnk20);
    return TTRUE;
}

void TUnk7F087060::Unk7F087230()
{
    if (m_pTexture != TNULL) {
        m_pTexture->Unk7F1857D8();
        m_pTexture = TNULL;
    }
}

TUnk7F087270::TUnk7F087270()
    : m_oStr08(), m_pBlock(TNULL)
{
}

TUnk7F087270::~TUnk7F087270()
{
}

void TUnk7F087270::Unk7F087320()
{
    for (TINT i = 0; i < m_oTextures.Size(); i++) {
        m_oTextures.m_pData[i].m_oUnk00.Unk7F087230();
        m_oTextures.m_pData[i].m_oName = "";
    }
    m_oTextures.m_pData = TNULL;
    m_oTextures.m_iCount = 0;
    delete[] m_pBlock;
}

TBOOL TUnk7F087270::Unk7F0873FC(TTRB *a_pTRB)
{
    Unk7F087444(a_pTRB->GetSymbolAddress("TTL"));
    return TTRUE;
}

TBOOL TUnk7F087270::Unk7F087444(void *a_pTextures)
{
    TUnk7F087444Textures *pTextures = static_cast<TUnk7F087444Textures *>(a_pTextures);
    TINT iCount = 0;
    Unk7F087320();
    TUnk7F087270Textures *pArray;
    if (TUnk7F086D6C::ms_iUnk801352BC == 1) {
        TINT i = 0;
        TUnk7F086D6C *pLoader = TUnk7F086D6C::ms_pSingleton;
        pArray = &m_oTextures;
        for (; i < pTextures->m_iNum; i++) {
            TUnk7F08709CDescription *pDesc = &pTextures->m_pItems[i];
            if (pLoader->FindTexture(pDesc->m_szName, TNULL, TNULL) == TNULL)
                iCount++;
        }
    } else {
        iCount = pTextures->m_iNum;
        pArray = &m_oTextures;
    }

    TUnk7F086EB4Texture *pBlock = new TUnk7F086EB4Texture[iCount];
    m_pBlock = pBlock;
    m_oTextures.m_pData = pBlock;
    pArray->m_iCount = iCount;

    TINT iTexture = -1;
    for (TINT j = 0; j < pTextures->m_iNum; j++) {
        TUnk7F08709CDescription *pDesc = &pTextures->m_pItems[j];
        if (TUnk7F086D6C::ms_iUnk801352BC == 0 || TUnk7F086D6C::ms_pSingleton->FindTexture(pDesc->m_szName, TNULL, TNULL) == TNULL) {
            TUnk7F086EB4Texture *pTexture = &m_oTextures.m_pData[++iTexture];
            pTexture->m_oName = pDesc->m_szName;
            pTexture->m_oUnk00.Unk7F08709C(pDesc);
        }
    }
    return TTRUE;
}

TUnk7F086EB4Texture *TUnk7F087270::GetTexture(TINT a_iIndex)
{
    return m_oTextures.m_pData + a_iIndex;
}

TINT TUnk7F087270::FindTexture(const TCHAR *a_szName)
{
    for (TINT i = 0; i < m_oTextures.Size(); i++) {
        if (TStringManager::String8CompareNoCase(m_oTextures.m_pData[i].m_oName, a_szName, -1) == 0)
            return i;
    }
    return -1;
}
