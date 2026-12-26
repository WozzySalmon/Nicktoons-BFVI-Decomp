// The pictures of what is found in the levels.
#include <new>
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TMemory.h"
#include "toshi/TString8.h"
#include "game/GUICommon.h"
#include "game/PoolBlocks.h"
#include "game/T2GUITextureSectionManager.h"
#include "game/AFindPicture.h"
#include "game/AGUIText.h"
#include "game/AGameEventManager.h"


AFindPicture::AFindPicture(TINT a_iFind, TINT a_iAnchor)
{
    m_pPicture = new (g_apPoolBlocks[0]) AGUIPolygon();
    m_pPicture->CreateBuffers(4);
    m_pPicture->SetAnimFlag(AGUIText::ANIMFLAG_Fades, TTRUE);
    const TCHAR *szPicture;
    if (AGameEventManager::ms_pSingleton->IsFound(a_iFind))
        szPicture = GetFindPicture(a_iFind);
    else
        szPicture = GetFindPictureNotFound(a_iFind);
    T2GUITextureSection *pSection = T2GUITextureSectionManager::GetTextureSection(szPicture);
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
    if (a_iAnchor == T2GUIATTACHMENT_TOPCENTER)
        m_pPicture->SetAnchors(T2GUIATTACHMENT_TOPCENTER, T2GUIATTACHMENT_TOPCENTER);
    else
        m_pPicture->SetAnchors(T2GUIATTACHMENT_TOPLEFT, T2GUIATTACHMENT_TOPLEFT);
    TFLOAT afSize[2] = { 0.0f, 0.0f };
    m_pPicture->GetDimensions(afSize[0], afSize[1]);
    AddChildTail(m_pPicture);
    T2GUIElement::SetDimensions(afSize[0], afSize[1]);
    SetAnchors(T2GUIATTACHMENT_TOPLEFT, T2GUIATTACHMENT_TOPLEFT);
}

AFindPicture::~AFindPicture()
{
    m_pPicture->RemoveSelf();
    delete m_pPicture;
}

const TCHAR *GetFindPicture(TINT a_iFind)
{
    switch (a_iFind) {
    case 1:
        return "Pearl";
    case 13:
        return "Spatula";
    case 25:
        return "ShipsWheel";
    case 37:
        return "Ukelele";
    case 11:
        return "StatueTiki";
    case 23:
        return "StatueEaster";
    case 35:
        return "StatueAsia";
    case 47:
        return "StatueMenhir";
    case 31:
        return "9Ball";
    case 7:
        return "Trixie";
    case 19:
        return "DaRules";
    case 43:
        return "FishBowl";
    case 6:
        return "SignDanger";
    case 30:
        return "SignNoSponge";
    case 18:
        return "SignShhh";
    case 42:
        return "SignArtist";
    case 9:
        return "Surfboard";
    case 45:
        return "Rocketship";
    case 21:
        return "Karate";
    case 33:
        return "TexanFlag";
    case 12:
        return "Pumpkin";
    case 24:
        return "Cat";
    case 36:
        return "SamuraiBanner";
    case 48:
        return "RecycleBin";
    case 40:
        return "JimmyHead";
    case 28:
        return "TimmyHead";
    case 16:
        return "DannyHead";
    case 4:
        return "BobHead";
    case 14:
        return "Antenna";
    case 38:
        return "Satellite";
    case 26:
        return "SolarPanel";
    case 2:
        return "MeatCrate";
    }
    return "PlaceholderSalvageUnfound";
}

const TCHAR *GetFindPictureNotFound(TINT a_iFind)
{
    switch (a_iFind) {
    case 1:
        return "Pearl1";
    case 13:
        return "Spatula1";
    case 25:
        return "ShipsWheel1";
    case 37:
        return "Ukelele1";
    case 11:
        return "StatueTiki1";
    case 23:
        return "StatueEaster1";
    case 35:
        return "StatueAsia1";
    case 47:
        return "StatueMenhir1";
    case 31:
        return "9Ball1";
    case 7:
        return "Trixie1";
    case 19:
        return "DaRules1";
    case 43:
        return "FishBowl1";
    case 6:
        return "SignDanger1";
    case 30:
        return "SignNoSponge1";
    case 18:
        return "SignShhh1";
    case 42:
        return "SignArtist1";
    case 9:
        return "Surfboard1";
    case 45:
        return "Rocketship1";
    case 21:
        return "Karate1";
    case 33:
        return "TexanFlag1";
    case 12:
        return "Pumpkin1";
    case 24:
        return "Cat1";
    case 36:
        return "SamuraiBanner1";
    case 48:
        return "RecycleBin1";
    case 40:
        return "JimmyHead1";
    case 28:
        return "TimmyHead1";
    case 16:
        return "DannyHead1";
    case 4:
        return "BobHead1";
    case 14:
        return "Antenna1";
    case 38:
        return "Satellite1";
    case 26:
        return "SolarPanel1";
    case 2:
        return "MeatCrate1";
    }
    return "PlaceholderSalvageUnfound";
}

AFindTable::AFindTable(const TCHAR *a_szLevel, TINT a_iLayout, TINT a_iFirst, TINT a_iCount, TFLOAT a_fRowGap, TFLOAT a_fColumnGap)
    : AGUITable(a_iLayout == LAYOUT_Column ? a_iCount : 1, a_iLayout == LAYOUT_Row ? a_iCount : 2, a_fRowGap, a_fColumnGap),
      m_strLevel(a_szLevel), m_iLayout(a_iLayout), m_aFinds(&g_oGlobalAllocator, a_iCount, 1), m_iFirst(a_iFirst), m_iCount(a_iCount)
{
}

void AFindTable::Create()
{
    AGameEventManager::Finds oFinds;
    AGameEventManager::ms_pSingleton->GetFinds(m_strLevel, oFinds);
    for (TINT i = m_iFirst; i < oFinds.Size() && i < m_iFirst + m_iCount; i++)
        AddFind(oFinds.At(i));
}

AFindTable::~AFindTable()
{
    for (TINT i = 0; i < m_aFinds.Size(); i++) {
        RemoveElement(m_aFinds.At(i));
        delete m_aFinds.At(i);
    }
    m_aFinds.Clear();
}

void AFindTable::AddFind(TINT a_iFind)
{
    AFindPicture *pFind = new (g_apPoolBlocks[0]) AFindPicture(a_iFind, m_iLayout == LAYOUT_Column ? 0 : 1);
    pFind->SetAnchors(T2GUIATTACHMENT_TOPLEFT, T2GUIATTACHMENT_TOPLEFT);
    m_aFinds.PushBack(pFind);
    if (m_iLayout == LAYOUT_Row)
        AddElement(pFind, 0, m_aFinds.Size() - 1);
    else
        AddElement(pFind, (m_aFinds.Size() - 1) / 2, (m_aFinds.Size() - 1) % 2);
}
