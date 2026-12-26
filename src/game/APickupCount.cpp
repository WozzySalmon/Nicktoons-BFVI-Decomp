// The numbers of pickups that somebody has.
#include <new>
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TMemory.h"
#include "toshi/TStringManager.h"
#include "game/APickupManager.h"
#include "game/GUICommon.h"
#include "game/PoolBlocks.h"
#include "toshi/T2GUITextureSectionManager.h"
#include "game/APickupCount.h"
#include "game/AFontManager.h"


// The pictures of the kinds of pickups, small and large. Two kinds, worth 1
// and 5, have the same.
static const TCHAR *s_aaszPickupPictures[7][2] = {
    { "BoarTusks", "BoarTusksBig" },
    { "ParrotFeather", "ParrotFeatherBig" },
    { "AlienFruit", "AlienFruitBig" },
    { "Statuettes", "StatuettesBig" },
    { "Crystal", "CrystalBig" },
    { "Cogs", "CogsBig" },
    { "Shells", "ShellsBig" },
};

APickupCount::APickupCount(TINT a_iType, TINT a_iCount, TINT a_iLarge)
{
    m_pPicture = new (g_apPoolBlocks[0]) AGUIPolygon();
    m_pPicture->CreateBuffers(4);
    m_pPicture->SetAnimFlag(AGUIText::ANIMFLAG_Fades, TTRUE);
    T2GUITextureSection *pSection = T2GUITextureSectionManager::GetTextureSection(GetPickupPicture(a_iType, a_iLarge));
    m_pPicture->SetMaterial(pSection->m_pMaterial);
    TFLOAT afHalf[2] = { pSection->GetWidth() * 0.5f, pSection->GetHeight() * 0.5f };
    TVector2 *pPoints = m_pPicture->GetPoints();
    pPoints[0].Set(-afHalf[0], -afHalf[1]);
    pPoints[1].Set(afHalf[0], -afHalf[1]);
    pPoints[2].Set(-afHalf[0], afHalf[1]);
    pPoints[3].Set(afHalf[0], afHalf[1]);
    TVector2 *pUVs = m_pPicture->m_pUVs;
    pUVs[0].Set(pSection->m_afUV[0], pSection->m_afUV[1]);
    pUVs[1].Set(pSection->m_afUV[2], pSection->m_afUV[3]);
    pUVs[2].Set(pSection->m_afUV[6], pSection->m_afUV[7]);
    pUVs[3].Set(pSection->m_afUV[4], pSection->m_afUV[5]);
    m_pPicture->SetAnchors(T2GUIATTACHMENT_TOPLEFT, T2GUIATTACHMENT_TOPLEFT);
    TFLOAT afPicture[2] = { 0.0f, 0.0f };
    m_pPicture->GetDimensions(afPicture[0], afPicture[1]);
    AddChildTail(m_pPicture);

    TFLOAT afText[2] = { 0.0f, 0.0f };
    m_pText = new (g_apPoolBlocks[0]) AGUIText();
    switch (a_iCount) {
    case COUNT_Total:
        m_strCount.Format(TS16_LITERAL("\000%\000d\000"), APickupManager::ms_pSingleton->GetCount(a_iType));
        break;
    case COUNT_Player1:
        m_strCount.Format(TS16_LITERAL("\000%\000d\000"), APickupManager::ms_pSingleton->GetLevelCount(a_iType, 0));
        break;
    case COUNT_Player2:
        m_strCount.Format(TS16_LITERAL("\000%\000d\000"), APickupManager::ms_pSingleton->GetLevelCount(a_iType, 1));
        break;
    }
    m_pText->ShowText(m_strCount.GetBuffer(), TTRUE);
    m_pText->SetWidth(g_pRekordFont->GetTextWidth(TS16_LITERAL("\0009\0009\0009\000"), 1.0f));
    m_pText->SetAnimFlag(AGUIText::ANIMFLAG_Fades, TTRUE);
    m_pText->SetAnchors(T2GUIATTACHMENT_MIDDLERIGHT, T2GUIATTACHMENT_MIDDLERIGHT);
    m_pText->SetAlign(T2GUIFont::ALIGN_Left);
    m_pText->GetDimensions(afText[0], afText[1]);
    AddChildTail(m_pText);
    const TFLOAT fGap = -5.0f;
    T2GUIElement::SetDimensions(afText[0] + afPicture[0] + fGap, afPicture[1]);
    SetAnchors(T2GUIATTACHMENT_TOPCENTER, T2GUIATTACHMENT_TOPCENTER);
}

APickupCount::~APickupCount()
{
    m_pPicture->RemoveSelf();
    delete m_pPicture;
    m_pText->RemoveSelf();
    delete m_pText;
}

const TCHAR *GetPickupPicture(TINT a_iType, TINT a_iLarge)
{
    return s_aaszPickupPictures[a_iType / 2][a_iLarge];
}

// The removed constructor; only its strings and numbers are left.
static TSTRIPPED void APickupCountOfTotal_Stripped(TFLOAT *a_pfOut, TINT a_iWidth)
{
    T2GUITextureSectionManager::GetTextureSection("GenericSalvageBig");
    TString16().Format(TS16_LITERAL("\000%\000d\000/\000%\000d\000"));
    a_pfOut[0] = a_iWidth;
    a_pfOut[1] = 0.5f;
    a_pfOut[2] = -5.0f;
}

APickupCountOfTotal::~APickupCountOfTotal()
{
    m_pPicture->RemoveSelf();
    delete m_pPicture;
    if (m_pText) {
        m_pText->RemoveSelf();
        delete m_pText;
    }
}

APickupCountTable::APickupCountTable(TINT a_iNumRows, TINT a_iNumColumns, TINT a_iLarge, TFLOAT a_fRowGap, TFLOAT a_fColumnGap)
    : AGUITable(a_iNumRows, a_iNumColumns, a_fRowGap, a_fColumnGap), m_aCounts(&g_oGlobalAllocator, a_iNumRows * a_iNumColumns, 1),
      m_iLarge(a_iLarge)
{
}

APickupCountTable::~APickupCountTable()
{
    for (TINT i = 0; i < m_aCounts.Size(); i++) {
        RemoveElement(m_aCounts.At(i));
        delete m_aCounts.At(i);
    }
    m_aCounts.Clear();
}

void APickupCountTable::AddCount(TINT a_iType, TINT a_iCount)
{
    APickupCount *pCount = new (g_apPoolBlocks[0]) APickupCount(a_iType, a_iCount, m_iLarge);
    m_aCounts.PushBack(pCount);
    TINT iRow = (m_aCounts.Size() - 1) / m_iNumColumns;
    TINT iNumCounts = m_aCounts.Size();
    TINT iFirst = iRow * m_iNumColumns + 1;
    TINT iColumn = iNumCounts - iFirst;
    AddElement(pCount, iRow, iColumn);
}
