// The medals in the trophy viewer.
#include <new>
#include "toshi/T2Locale.h"
#include "toshi/TMath.h"
#include "toshi/TMemory.h"
#include "toshi/TRandom.h"
#include "game/AInputMap.h"
#include "game/ALocaleString.h"
#include "game/APickupData.h"
#include "game/APickupManager.h"
#include "game/GUICommon.h"
#include "game/SoundFunctions.h"
#include "toshi/T2GUITextureSectionManager.h"
#include "game/ATrophyMedals.h"
#include "game/GUIHelpers.h"
#include "game/AGameEventManager.h"
#include "game/AGUIManager.h"


TFLOAT sinf(TFLOAT a_fValue) __asm__("sinf"); // the sine

// The medals for pickups: the kind, the picture, and the texts: the name,
// what it is for once it is won, and what is left to do.
struct PickupMedal {
    TINT m_iPickup;
    const TCHAR *m_szPicture;
    TINT m_iName;
    TINT m_iWonText;
    TINT m_iText;
};

static const PickupMedal s_aPickupMedals[] = {
    { 4, "GrandGatherer", ALocaleString::MEDAL_GrandGatherer, ALocaleString::MEDALDESC_GrandGatherer, ALocaleString::MEDALDESCNONE_GrandGatherer },
    { 6, "Archeologist", ALocaleString::MEDAL_Archeologist, ALocaleString::MEDALDESC_Archeologist, ALocaleString::MEDALDESCNONE_Archeologist },
    { 2, "FeatherFinder", ALocaleString::MEDAL_FeatherFinder, ALocaleString::MEDALDESC_FeatherFinder, ALocaleString::MEDALDESCNONE_FeatherFinder },
    { 8, "CrystalCollector", ALocaleString::MEDAL_CrystalCollector, ALocaleString::MEDALDESC_CrystalCollector, ALocaleString::MEDALDESCNONE_CrystalCollector },
    { 0, "TuskTrapper", ALocaleString::MEDAL_TuskTrapper, ALocaleString::MEDALDESC_TuskTrapper, ALocaleString::MEDALDESCNONE_TuskTrapper },
    { 10, "GearGrabber", ALocaleString::MEDAL_GearGrabber, ALocaleString::MEDALDESC_GearGrabber, ALocaleString::MEDALDESCNONE_GearGrabber },
    { 12, "ShellSeeker", ALocaleString::MEDAL_ShellSeeker, ALocaleString::MEDALDESC_ShellSeeker, ALocaleString::MEDALDESCNONE_ShellSeeker },
};

// The medals for four items each; the last is for all of them.
struct ItemMedal {
    const TCHAR *m_szPicture;
    TINT m_iName;
    TINT m_iWonText;
    TINT m_iText;
    const TCHAR *m_aszItems[4];
};

static const ItemMedal s_aItemMedals[] = {
    { "Architect1", ALocaleString::MEDAL_DecoratorBob, ALocaleString::MEDALDESC_DecoratorBob, ALocaleString::MEDALDESCNONE_DecoratorBob, { "ITEM-001", "ITEM-013", "ITEM-025", "ITEM-037" } },
    { "Architect2", ALocaleString::MEDAL_DecoratorTucker, ALocaleString::MEDALDESC_DecoratorTucker, ALocaleString::MEDALDESCNONE_DecoratorTucker, { "ITEM-002", "ITEM-014", "ITEM-026", "ITEM-038" } },
    { "Architect4", ALocaleString::MEDAL_DecoratorPatrick, ALocaleString::MEDALDESC_DecoratorPatrick, ALocaleString::MEDALDESCNONE_DecoratorPatrick, { "ITEM-004", "ITEM-028", "ITEM-040", "ITEM-016" } },
    { "Architect6", ALocaleString::MEDAL_DecoratorSquidward, ALocaleString::MEDALDESC_DecoratorSquidward, ALocaleString::MEDALDESCNONE_DecoratorSquidward, { "ITEM-018", "ITEM-030", "ITEM-042", "ITEM-006" } },
    { "Architect7", ALocaleString::MEDAL_DecoratorTimmy, ALocaleString::MEDALDESC_DecoratorTimmy, ALocaleString::MEDALDESCNONE_DecoratorTimmy, { "ITEM-031", "ITEM-043", "ITEM-007", "ITEM-019" } },
    { "Architect9", ALocaleString::MEDAL_DecoratorSandy, ALocaleString::MEDALDESC_DecoratorSandy, ALocaleString::MEDALDESCNONE_DecoratorSandy, { "ITEM-045", "ITEM-009", "ITEM-021", "ITEM-033" } },
    { "Architect11", ALocaleString::MEDAL_DecoratorDanny, ALocaleString::MEDALDESC_DecoratorDanny, ALocaleString::MEDALDESCNONE_DecoratorDanny, { "ITEM-011", "ITEM-023", "ITEM-035", "ITEM-047" } },
    { "Architect12", ALocaleString::MEDAL_DecoratorSam, ALocaleString::MEDALDESC_DecoratorSam, ALocaleString::MEDALDESCNONE_DecoratorSam, { "ITEM-012", "ITEM-024", "ITEM-036", "ITEM-048" } },
    { "SalvageHunter", ALocaleString::MEDAL_SalvageHunter, ALocaleString::MEDALDESC_SalvageHunter, ALocaleString::MEDALDESCNONE_SalvageHunter, { "", "", "", "" } },
};

// The medals for what is destroyed.
struct DemolitionMedal {
    const TCHAR *m_szPicture;
    TINT m_iName;
    TINT m_iWonText;
    TINT m_iText;
};

static const DemolitionMedal s_aDemolitionMedals[] = {
    { "DemolitionCrab", ALocaleString::MEDAL_ShellSmasher, ALocaleString::MEDALDESC_ShellSmasher, ALocaleString::MEDALDESCNONE_ShellSmasher },
    { "DemolitionTurf", ALocaleString::MEDAL_TurfTrouncer, ALocaleString::MEDALDESC_TurfTrouncer, ALocaleString::MEDALDESCNONE_TurfTrouncer },
    { "DemolitionSand", ALocaleString::MEDAL_SandSlugger, ALocaleString::MEDALDESC_SandSlugger, ALocaleString::MEDALDESCNONE_SandSlugger },
    { "DemolitionVolcanic", ALocaleString::MEDAL_OozeOverlord, ALocaleString::MEDALDESC_OozeOverlord, ALocaleString::MEDALDESCNONE_OozeOverlord },
};

ATrophyMedals::ATrophyMedals(TFLOAT a_fWidth, TFLOAT a_fHeight)
    : m_oTable(NUM_ROWS, NUM_COLUMNS, 10.0f, 15.0f), m_iColumn(0), m_iRow(0)
{
    T2GUIElement::SetDimensions(a_fWidth, a_fHeight);
    m_oTable.SetAnchors(T2GUIATTACHMENT_TOPCENTER, T2GUIATTACHMENT_TOPCENTER);
    TFLOAT fOffset = 0.0f;
    CreateMedals();
    AddChildTail(&m_oTable);
    UpdateLook();

    m_oText.ShowText(T2Locale::ms_pSingleton->GetString(ALocaleString::MEDAL_GrandGatherer), TTRUE);
    m_oText.SetScale(0.85f);
    m_oText.SetAnchors(T2GUIATTACHMENT_BOTTOMCENTER, T2GUIATTACHMENT_BOTTOMCENTER);
    m_oText.SetTransform(fOffset, -5.0f, 0.0f);
    AddChildTail(&m_oText);
    fOffset = m_oText.GetLineHeight() + 5.0f;
    m_oName.ShowText(T2Locale::ms_pSingleton->GetString(ALocaleString::MEDAL_GrandGatherer), TTRUE);
    m_oName.SetAnchors(T2GUIATTACHMENT_BOTTOMCENTER, T2GUIATTACHMENT_BOTTOMCENTER);
    m_oName.SetTransform(0.0f, -(fOffset + 5.0f), 0.0f);
    AddChildTail(&m_oName);
    UpdateText();

    m_oInput.AddMapping(AInputMap::ACTION_Up, TFALSE, -1.0f);
    m_oInput.AddMapping(AInputMap::ACTION_Down, TFALSE, -1.0f);
    m_oInput.AddMapping(AInputMap::ACTION_Right, TFALSE, -1.0f);
    m_oInput.AddMapping(AInputMap::ACTION_Left, TFALSE, -1.0f);
}

ATrophyMedals::~ATrophyMedals()
{
    m_oText.RemoveSelf();
    m_oName.RemoveSelf();
    for (TINT i = 0; i < NUM_PICKUP_MEDALS; i++)
        m_oTable.RemoveElement(&m_aPickupMedals[i]);
    for (TINT i = 0; i < NUM_ITEM_MEDALS; i++)
        m_oTable.RemoveElement(&m_aItemMedals[i]);
    for (TINT i = 0; i < NUM_DEMOLITION_MEDALS; i++)
        m_oTable.RemoveElement(&m_aDemolitionMedals[i]);
}

void ATrophyMedals::Tick(TFLOAT a_fDeltaTime)
{
    if (IsVisible()) {
        m_oInput.Update(a_fDeltaTime);
        if (m_oInput.IsJustDown(3)) {
            m_iRow++;
            if (m_iRow > NUM_ROWS - 1)
                m_iRow = 0;
            UpdateLook();
            UpdateText();
            PlayMoveSound();
        } else if (m_oInput.IsJustDown(2)) {
            m_iRow--;
            if (m_iRow < 0)
                m_iRow = NUM_ROWS - 1;
            UpdateLook();
            UpdateText();
            PlayMoveSound();
        } else if (m_oInput.IsJustDown(4)) {
            m_iColumn--;
            if (m_iColumn < 0)
                m_iColumn = NUM_COLUMNS - 1;
            UpdateLook();
            UpdateText();
            PlayMoveSound();
        } else if (m_oInput.IsJustDown(5)) {
            m_iColumn++;
            if (m_iColumn > NUM_COLUMNS - 1)
                m_iColumn = 0;
            UpdateLook();
            UpdateText();
            PlayMoveSound();
        }

        m_fTime += a_fDeltaTime * 4.0f;
        TMath::NormaliseAngle(m_fTime);
        const TFLOAT fPulse = 0.05f;
        TFLOAT fScale = fPulse * (sinf(m_fTime) + 1.0f) + 1.0f;
        T2GUIElement *pMedal = m_oTable.GetElement(m_iRow, m_iColumn);
        TFLOAT fX, fY;
        pMedal->m_oTransform.GetTranslation(fX, fY);
        pMedal->m_oTransform.SetIdentity();
        pMedal->m_oTransform.SetTranslation(fX, fY);
        pMedal->m_oTransform.Rotate(m_afAngles[m_iRow * NUM_COLUMNS + m_iColumn]);
        pMedal->m_oTransform.Scale(fScale, fScale);
        T2GUIElement::Tick(a_fDeltaTime);
    }
}

void ATrophyMedals::CreateMedals()
{
    TRandom oRandom;
    oRandom.SetSeed(0x6041980);
    TINT iMedal = 0;
    TINT iRow, iColumn;
    TFLOAT fMaxAngle = AGUIManager::ms_pSingleton->m_pData->m_fMedalAngle;
    for (TINT i = 0; i < NUM_MEDALS; i++)
        m_afAngles[i] = oRandom.GetFloatMinMax(-fMaxAngle, fMaxAngle);

    for (TINT i = 0; i < NUM_PICKUP_MEDALS; i++, iMedal++) {
        AGUIPicture &rMedal = m_aPickupMedals[i];
        T2GUITextureSection *pSection;
        if (APickupManager::ms_pSingleton->GetCount(s_aPickupMedals[i].m_iPickup) >= APickupData::ms_pSingleton->GetPrice(s_aPickupMedals[i].m_iPickup, 3)) {
            pSection = T2GUITextureSectionManager::GetTextureSection(s_aPickupMedals[i].m_szPicture);
            m_abPickupMedals[i] = TTRUE;
        } else {
            pSection = T2GUITextureSectionManager::GetTextureSection("MedalNone");
            m_abPickupMedals[i] = TFALSE;
        }
        rMedal.Create(pSection->GetWidth(), pSection->GetHeight());
        rMedal.SetMaterial(pSection, TFALSE);
        rMedal.SetAnchors(T2GUIATTACHMENT_TOPLEFT, T2GUIATTACHMENT_TOPLEFT);
        rMedal.m_oTransform.Rotate(m_afAngles[iMedal]);
        iColumn = iMedal / NUM_ROWS;
        iRow = iMedal % NUM_ROWS;
        m_oTable.AddElement(&rMedal, iRow, iColumn);
    }

    TBOOL bAll = TTRUE;
    for (TINT i = 0; i < NUM_ITEM_MEDALS; i++, iMedal++) {
        AGUIPicture &rMedal = m_aItemMedals[i];
        TBOOL bWon;
        if (i == NUM_ITEM_MEDALS - 1) {
            bWon = bAll;
        } else {
            TBOOL bHasAll = TTRUE;
            bHasAll = bHasAll && AGameEventManager::ms_pSingleton->IsSubQuestDone(s_aItemMedals[i].m_aszItems[0]);
            bHasAll = bHasAll && AGameEventManager::ms_pSingleton->IsSubQuestDone(s_aItemMedals[i].m_aszItems[1]);
            bHasAll = bHasAll && AGameEventManager::ms_pSingleton->IsSubQuestDone(s_aItemMedals[i].m_aszItems[2]);
            bHasAll = bHasAll && AGameEventManager::ms_pSingleton->IsSubQuestDone(s_aItemMedals[i].m_aszItems[3]);
            bWon = bHasAll;
            bAll = bAll && bWon;
        }
        m_abItemMedals[i] = bWon;
        T2GUITextureSection *pSection;
        if (bWon)
            pSection = T2GUITextureSectionManager::GetTextureSection(s_aItemMedals[i].m_szPicture);
        else
            pSection = T2GUITextureSectionManager::GetTextureSection("MedalNone");
        rMedal.Create(pSection->GetWidth(), pSection->GetHeight());
        rMedal.SetMaterial(pSection, TFALSE);
        rMedal.SetAnchors(T2GUIATTACHMENT_TOPLEFT, T2GUIATTACHMENT_TOPLEFT);
        rMedal.m_oTransform.Rotate(m_afAngles[iMedal]);
        iColumn = iMedal / NUM_ROWS;
        iRow = iMedal % NUM_ROWS;
        m_oTable.AddElement(&rMedal, iRow, iColumn);
    }

    for (TINT i = 0; i < NUM_DEMOLITION_MEDALS; i++, iMedal++) {
        AGUIPicture &rMedal = m_aDemolitionMedals[i];
        T2GUITextureSection *pSection;
        if (APickupManager::ms_pSingleton->GetDemolitionCount(i) >= 6) {
            pSection = T2GUITextureSectionManager::GetTextureSection(s_aDemolitionMedals[i].m_szPicture);
            m_abDemolitionMedals[i] = TTRUE;
        } else {
            pSection = T2GUITextureSectionManager::GetTextureSection("MedalNone");
            m_abDemolitionMedals[i] = TFALSE;
        }
        rMedal.Create(pSection->GetWidth(), pSection->GetHeight());
        rMedal.SetMaterial(pSection, TFALSE);
        rMedal.SetAnchors(T2GUIATTACHMENT_TOPLEFT, T2GUIATTACHMENT_TOPLEFT);
        rMedal.m_oTransform.Rotate(m_afAngles[iMedal]);
        iColumn = iMedal / NUM_ROWS;
        iRow = iMedal % NUM_ROWS;
        m_oTable.AddElement(&rMedal, iRow, iColumn);
    }
    m_oTable.Tick(0.0f);
}

void ATrophyMedals::UpdateText()
{
    TINT iMedal = m_iRow + m_iColumn * NUM_ROWS;
    if (iMedal < NUM_PICKUP_MEDALS) {
        TINT iCount = APickupManager::ms_pSingleton->GetCount(s_aPickupMedals[iMedal].m_iPickup);
        if (!m_abPickupMedals[iMedal]) {
            m_oName.ShowText(T2Locale::ms_pSingleton->GetString(ALocaleString::MEDAL_Unknown), TTRUE);
            const TWCHAR *wszText = T2Locale::ms_pSingleton->GetString(s_aPickupMedals[iMedal].m_iText);
            m_strText.Format(wszText, APickupData::ms_pSingleton->GetPrice(s_aPickupMedals[iMedal].m_iPickup, 3) - iCount);
        } else {
            m_oName.ShowText(T2Locale::ms_pSingleton->GetString(s_aPickupMedals[iMedal].m_iName), TTRUE);
            m_strText.Format(T2Locale::ms_pSingleton->GetString(s_aPickupMedals[iMedal].m_iWonText), iCount);
        }
    } else if (iMedal < NUM_PICKUP_MEDALS + NUM_ITEM_MEDALS) {
        iMedal -= NUM_PICKUP_MEDALS;
        if (m_abItemMedals.m_aItems[iMedal] == TTRUE) {
            m_oName.ShowText(T2Locale::ms_pSingleton->GetString(s_aItemMedals[iMedal].m_iName), TTRUE);
            m_strText.Copy(T2Locale::ms_pSingleton->GetString(s_aItemMedals[iMedal].m_iWonText));
        } else {
            m_oName.ShowText(T2Locale::ms_pSingleton->GetString(ALocaleString::MEDAL_Unknown), TTRUE);
            m_strText.Copy(T2Locale::ms_pSingleton->GetString(s_aItemMedals[iMedal].m_iText));
        }
    } else if (iMedal < NUM_MEDALS) {
        iMedal -= NUM_PICKUP_MEDALS + NUM_ITEM_MEDALS;
        TINT iCount = APickupManager::ms_pSingleton->GetDemolitionCount(iMedal);
        if (!m_abDemolitionMedals[iMedal]) {
            m_oName.ShowText(T2Locale::ms_pSingleton->GetString(ALocaleString::MEDAL_Unknown), TTRUE);
            m_strText.Format(T2Locale::ms_pSingleton->GetString(s_aDemolitionMedals[iMedal].m_iText), 6 - iCount);
        } else {
            m_oName.ShowText(T2Locale::ms_pSingleton->GetString(s_aDemolitionMedals[iMedal].m_iName), TTRUE);
            m_strText.Format(T2Locale::ms_pSingleton->GetString(s_aDemolitionMedals[iMedal].m_iWonText), iCount);
        }
    }
    m_oText.ShowText(m_strText.GetBuffer(), TTRUE);
    m_oText.SetScale(0.85f);
}

void ATrophyMedals::UpdateLook()
{
    TFLOAT fAlpha = AGUIManager::ms_pSingleton->m_pData->m_fTrophyAlpha;
    for (TINT iRow = 0; iRow < NUM_ROWS; iRow++) {
        for (TINT iColumn = 0; iColumn < NUM_COLUMNS; iColumn++) {
            T2GUIElement *pMedal = m_oTable.GetElement(iRow, iColumn);
            pMedal->SetAlpha(fAlpha);
            TFLOAT fX, fY;
            pMedal->m_oTransform.GetTranslation(fX, fY);
            pMedal->m_oTransform.SetIdentity();
            pMedal->m_oTransform.SetTranslation(fX, fY);
            pMedal->m_oTransform.Rotate(m_afAngles[iRow * NUM_COLUMNS + iColumn]);
        }
    }
    m_oTable.GetElement(m_iRow, m_iColumn)->SetAlpha(1.0f);
}

void ATrophyMedals::PlayMoveSound()
{
    PlaySound(2, -1);
}
