// What is on the cheat screen.
#include <new>
#include "toshi/T2Locale.h"
#include "toshi/TMemory.h"
#include "game/AInputMap.h"
#include "game/ALocaleString.h"
#include "game/AApplication.h"
#include "game/GUICommon.h"
#include "game/ACheatManager.h"
#include "game/ACheatPanel.h"
#include "game/GUIHelpers.h"
#include "game/ASaveFile.h"
#include "game/AInputManager2.h"
#include "game/AGUIManager.h"

ACheatPanel::ACheatPanel()
    : m_oBox(TFALSE, TFALSE, &AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame), m_bAccepted(TFALSE)
{
    Init();
    SetGroups(4);
}

ACheatPanel::~ACheatPanel()
{
    m_oTitle.RemoveSelf();
    m_oKeys.RemoveSelf();
}

void ACheatPanel::Init()
{
    AGUIManagerData *pData = AGUIManager::ms_pSingleton->m_pData;
    m_oTitle.ShowText(T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_CHEATS_ENTRY_SCREEN_HEADING), TTRUE);
    m_oTitle.SetStyle(&AGUIManager::ms_pSingleton->m_pData->m_oTitleText);
    m_oBox.SetDimensions(pData->m_vCheatBoxSize.x, pData->m_vCheatBoxSize.y);
    m_oTitle.SetAnchors(T2GUIATTACHMENT_TOPLEFT, T2GUIATTACHMENT_TOPLEFT);
    m_oKeys.SetAnchors(T2GUIATTACHMENT_TOPLEFT, T2GUIATTACHMENT_TOPLEFT);
    m_oBox.SetAnchors(T2GUIATTACHMENT_TOPLEFT, T2GUIATTACHMENT_TOPLEFT);
    m_oCode.SetAnchors(T2GUIATTACHMENT_TOPLEFT, T2GUIATTACHMENT_TOPLEFT);
    m_oTitle.m_oTransform.SetTranslation(pData->m_vCheatTitle.x, pData->m_vCheatTitle.y);
    m_oKeys.m_oTransform.SetTranslation(pData->m_vCheatKeys.x, pData->m_vCheatKeys.y);
    m_oBox.m_oTransform.SetTranslation(pData->m_vCheatBox.x, pData->m_vCheatBox.y);
    m_oCode.m_oTransform.SetTranslation(pData->m_vCheatCode.x, pData->m_vCheatCode.y);
    TFLOAT fWidth, fHeight;
    AGUIManager::ms_pSingleton->GetSafeArea()->GetDimensions(fWidth, fHeight);
    SetDimensions(fWidth, fHeight);
    AddChildTail(&m_oTitle);
    AddChildTail(&m_oBox);
    AddChildTail(&m_oKeys);
    AddChildTail(&m_oCode);
    AInputManager2::ms_pSingleton->SetContext(AInputMap::CONTEXT_CheatEntry);
    m_oInput.AddMapping(AInputMap::ACTION_EraseNumber, TFALSE, -1.0f);
    m_oInput.AddMapping(AInputMap::ACTION_AcceptCode, TFALSE, -1.0f);
    const TVector2 *pPositions = pData->m_avCheatPrompts;
    for (TINT i = 0; i < NUM_PROMPTS; i++) {
        m_aPrompts[i].m_oTransform.SetTranslation(pPositions[i].x, pPositions[i].y);
        m_aPrompts[i].SetAnchors(T2GUIATTACHMENT_TOPLEFT, T2GUIATTACHMENT_TOPLEFT);
        TFLOAT fPromptWidth, fPromptHeight;
        m_aPrompts[i].GetDimensions(fPromptWidth, fPromptHeight);
        SetElementScale(&m_aPrompts[i], pData->m_fCheatPromptScale);
        m_aPrompts[i].SetDimensions(fPromptWidth * pData->m_fCheatPromptScale, fPromptHeight * pData->m_fCheatPromptScale);
        AddChildTail(&m_aPrompts[i]);
    }
    m_aPrompts[0].ShowPrompts(5);
    m_aPrompts[1].ShowPrompts(6);
    m_aPrompts[2].ShowPrompts(7);
    m_aPrompts[PROMPT_Accept].ShowPrompts(8);
    m_aPrompts[4].ShowPrompts(9);
}

void ACheatPanel::Tick(TFLOAT a_fDeltaTime)
{
    m_oInput.Update(a_fDeltaTime);
    if (m_oKeys.m_iPressed != -1)
        m_oCode.AddDigit(m_oKeys.m_iPressed);
    ACheatCode &rCode = m_oCode;
    if (m_oInput.IsJustDown(0x2D) == TTRUE)
        rCode.RemoveDigit();
    if (rCode.m_bFound == TTRUE) {
        m_aPrompts[PROMPT_Accept].SetVisible(TTRUE);
        if (m_oInput.IsJustDown(0x2E) == TTRUE) {
            m_bAccepted = TTRUE;
            TINT iCheat = rCode.m_iCheat;
            ACheatManager::ms_pSingleton->SetFound(iCheat, TTRUE);
            AGameSettings &rSettings = g_oTheApp.m_pSaveFile->m_pData->m_oSettings;
            rSettings.SetFoundCheats(rSettings.m_uiFoundCheats | (1 << iCheat));
        }
    } else {
        m_aPrompts[PROMPT_Accept].SetVisible(TFALSE);
    }
    T2GUIElement::Tick(a_fDeltaTime);
}
