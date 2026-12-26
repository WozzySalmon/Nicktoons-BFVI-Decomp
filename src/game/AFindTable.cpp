// The pictures of what is found in the levels.
#include <new>
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TMemory.h"
#include "toshi/TString8.h"
#include "game/GUICommon.h"
#include "game/PoolBlocks.h"
#include "toshi/T2GUITextureSectionManager.h"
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
    case FIND_Pearl:
        return "Pearl";
    case FIND_Spatula:
        return "Spatula";
    case FIND_ShipsWheel:
        return "ShipsWheel";
    case FIND_Ukelele:
        return "Ukelele";
    case FIND_StatueTiki:
        return "StatueTiki";
    case FIND_StatueEaster:
        return "StatueEaster";
    case FIND_StatueAsia:
        return "StatueAsia";
    case FIND_StatueMenhir:
        return "StatueMenhir";
    case FIND_9Ball:
        return "9Ball";
    case FIND_Trixie:
        return "Trixie";
    case FIND_DaRules:
        return "DaRules";
    case FIND_FishBowl:
        return "FishBowl";
    case FIND_SignDanger:
        return "SignDanger";
    case FIND_SignNoSponge:
        return "SignNoSponge";
    case FIND_SignShhh:
        return "SignShhh";
    case FIND_SignArtist:
        return "SignArtist";
    case FIND_Surfboard:
        return "Surfboard";
    case FIND_Rocketship:
        return "Rocketship";
    case FIND_Karate:
        return "Karate";
    case FIND_TexanFlag:
        return "TexanFlag";
    case FIND_Pumpkin:
        return "Pumpkin";
    case FIND_Cat:
        return "Cat";
    case FIND_SamuraiBanner:
        return "SamuraiBanner";
    case FIND_RecycleBin:
        return "RecycleBin";
    case FIND_JimmyHead:
        return "JimmyHead";
    case FIND_TimmyHead:
        return "TimmyHead";
    case FIND_DannyHead:
        return "DannyHead";
    case FIND_BobHead:
        return "BobHead";
    case FIND_Antenna:
        return "Antenna";
    case FIND_Satellite:
        return "Satellite";
    case FIND_SolarPanel:
        return "SolarPanel";
    case FIND_MeatCrate:
        return "MeatCrate";
    }
    return "PlaceholderSalvageUnfound";
}

const TCHAR *GetFindPictureNotFound(TINT a_iFind)
{
    switch (a_iFind) {
    case FIND_Pearl:
        return "Pearl1";
    case FIND_Spatula:
        return "Spatula1";
    case FIND_ShipsWheel:
        return "ShipsWheel1";
    case FIND_Ukelele:
        return "Ukelele1";
    case FIND_StatueTiki:
        return "StatueTiki1";
    case FIND_StatueEaster:
        return "StatueEaster1";
    case FIND_StatueAsia:
        return "StatueAsia1";
    case FIND_StatueMenhir:
        return "StatueMenhir1";
    case FIND_9Ball:
        return "9Ball1";
    case FIND_Trixie:
        return "Trixie1";
    case FIND_DaRules:
        return "DaRules1";
    case FIND_FishBowl:
        return "FishBowl1";
    case FIND_SignDanger:
        return "SignDanger1";
    case FIND_SignNoSponge:
        return "SignNoSponge1";
    case FIND_SignShhh:
        return "SignShhh1";
    case FIND_SignArtist:
        return "SignArtist1";
    case FIND_Surfboard:
        return "Surfboard1";
    case FIND_Rocketship:
        return "Rocketship1";
    case FIND_Karate:
        return "Karate1";
    case FIND_TexanFlag:
        return "TexanFlag1";
    case FIND_Pumpkin:
        return "Pumpkin1";
    case FIND_Cat:
        return "Cat1";
    case FIND_SamuraiBanner:
        return "SamuraiBanner1";
    case FIND_RecycleBin:
        return "RecycleBin1";
    case FIND_JimmyHead:
        return "JimmyHead1";
    case FIND_TimmyHead:
        return "TimmyHead1";
    case FIND_DannyHead:
        return "DannyHead1";
    case FIND_BobHead:
        return "BobHead1";
    case FIND_Antenna:
        return "Antenna1";
    case FIND_Satellite:
        return "Satellite1";
    case FIND_SolarPanel:
        return "SolarPanel1";
    case FIND_MeatCrate:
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
