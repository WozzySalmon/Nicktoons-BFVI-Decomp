// The pause menu.
#include <new>
#include "toshi/T2Locale.h"
#include "toshi/TMath.h"
#include "toshi/TMemory.h"
#include "toshi/TObject.h"
#include "toshi/TString8.h"
#include "game/AAudioSettingsMenuState.h"
#include "game/AAutosaveManager.h"
#include "game/AControllerHelpMenuState.h"
#include "game/GUICommon.h"
#include "game/InGameMenuStates.h"
#include "game/PoolBlocks.h"
#include "game/T2GUITextureSectionManager.h"
#include "game/TUnk7F0637FC.h"
#include "game/TUnk7F0676F4.h"
#include "game/TUnk7F0683D0.h"
#include "game/TUnk7F086C1C.h"
#include "game/TUnk80135098.h"
#include "game/TUnk80135224.h"
#include "game/TUnk8013558C.h"

extern TUnk7F086C1C *lbl_801352C8 __asm__("lbl_801352C8");

TDEFINE_CLASS(AInGamePauseState, ABaseMenuState, 0x10000, 4);

AInGamePauseState::AInGamePauseState()
    : m_bQuit(TFALSE), m_bBaseCamp(TTRUE)
{
    Unk7F04F5D0();
    Unk7F04F624();
}

AInGamePauseState::~AInGamePauseState()
{
    ShowFinds(TFALSE);
}

void AInGamePauseState::OnInsertion()
{
    lbl_801352C8->m_iUnk494 = 1;
    const TWCHAR *wszTitle = T2Locale::ms_pSingleton->GetString(0x40);
    const TWCHAR *wszContinue = T2Locale::ms_pSingleton->GetString(0x29);
    const TWCHAR *wszBaseCamp = T2Locale::ms_pSingleton->GetString(0x28);
    const TWCHAR *wszAudio = T2Locale::ms_pSingleton->GetString(0x1F);
    const TWCHAR *wszControls = T2Locale::ms_pSingleton->GetString(0x21B);
    const TWCHAR *wszAutosave = T2Locale::ms_pSingleton->GetString(0x2A);
    const TWCHAR *wszQuit = T2Locale::ms_pSingleton->GetString(0x2D);
    const TWCHAR *wszLeave = T2Locale::ms_pSingleton->GetString(0x43);
    m_oUnk2C.AddText(wszTitle, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk34);
    m_oUnk2C.AddButton(wszContinue, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk10C);
    m_oUnk2C.AddButton(wszBaseCamp, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk10C)->SetEnabled(m_bBaseCamp);
    m_oUnk2C.AddButton(wszAudio, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk10C);
    m_oUnk2C.AddButton(wszControls, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk10C);
    if (!TSingleton<AAutosaveManager>::ms_pSingleton->m_bEnabled)
        m_oUnk2C.AddButton(wszAutosave, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk10C);
    if (m_bQuit == TTRUE)
        m_oUnk2C.AddButton(wszQuit, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk10C);
    else
        m_oUnk2C.AddButton(wszLeave, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk10C);
    m_oUnk2C.SetStyles(&TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk3EC, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk580);
    m_oUnk2C.Layout(0);
    m_oInput.Unk7F00976C(6, TFALSE, -1.0f);
    m_oInput.Unk7F008E50(0.0f);
    StartFades();

    // The pictures of what is found in the level, and a hint.
    {
        // What to do in each part of the game, and in the bonus levels.
        static const TINT s_aiHints[10] = { 0x15B, 0x15C, 0x15D, 0x15E, 0x15F, 0x160, 0x161, 0x162, 0x163, 0x164 };
        static const TINT s_aiBonusHints[9] = { 0x165, 0x166, 0x167, 0x168, 0x169, 0x16A, 0x16B, 0x16C };

        TUnk7F086C1C *pGame = lbl_801352C8;
        TUnk7F086C1C::Finds oFinds;
        pGame->GetFinds(TString8(pGame->GetCurrentLevelName()), oFinds);
        TINT iNumFinds = oFinds.Size();
        TUnk80135224Data *pData = TUnk80135224::ms_pSingleton->m_pUnk58;
        m_oLeft.SetAnchors(3, 3);
        m_oRight.SetAnchors(0, 2);
        TFLOAT fScreenWidth, fScreenHeight;
        TUnk80135224::ms_pSingleton->GetRootElement()->GetDimensions(fScreenWidth, fScreenHeight);
        m_oLeft.m_oTransform.SetTranslation(pData->m_fUnk86C, 0.0f);
        m_oRight.m_oTransform.SetTranslation(fScreenWidth - pData->m_fUnk86C * 2.0f, 0.0f);

        TString8 strNotFound;
        for (TINT i = 0; i < iNumFinds; i++) {
            const TCHAR *szPicture = GetFindPicture(oFinds.At(i));
            strNotFound = szPicture;
            strNotFound.Concat("1", -1);
            T2GUITextureSection *pFound = T2GUITextureSectionManager::GetTextureSection(szPicture);
            T2GUITextureSection *pNotFound = T2GUITextureSectionManager::GetTextureSection(strNotFound.GetBuffer());
            m_aFinds[i].SetAlpha(0.0f);
            if (!pGame->IsFound(oFinds.At(i))) {
                m_aFinds[i].Unk7F18DCA0(pNotFound, TTRUE);
                m_oFade.AddElement(&m_aFinds[i]);
            } else {
                m_aFinds[i].Unk7F18DCA0(pFound, TTRUE);
                m_oFade.AddElement(&m_aFinds[i]);
            }
        }

        m_oHint.SetAnchors(1, 7);
        m_oHint.m_oTransform.SetTranslation(0.0f, pData->m_fUnk870);
        m_oHint.SetStyle(&TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnkAC);
        m_oHint.SetAlpha(0.0f);
        m_oFade.AddElement(&m_oHint);
        if (pGame->IsInBaseCamp() == TTRUE) {
            TINT iLevel = pGame->GetLastDoneLevel() - 1;
            if (iLevel >= 0 && iLevel < 8)
                m_oHint.ShowText(T2Locale::ms_pSingleton->GetString(s_aiBonusHints[iLevel]), TTRUE);
        } else {
            TINT iLevel = pGame->m_iLevel;
            if (iLevel >= 0 && iLevel < 10)
                m_oHint.ShowText(T2Locale::ms_pSingleton->GetString(s_aiHints[iLevel]), TTRUE);
        }
        m_oUnk1BC4.SetPlaying(TTRUE);
        m_oFade.SetPlaying(TTRUE);
    }
    ABaseMenuState::OnInsertion();
}

void AInGamePauseState::OnRemoval()
{
    ShowFinds(TFALSE);
    switch (m_iUnk159C) {
    case ENTRY_BaseCamp: {
        AReturnToBaseCampState *pState = new (g_apPoolBlocks[0]) AReturnToBaseCampState();
        pState->Unk7F050CE4(14);
        break;
    }
    case ENTRY_Audio: {
        AAudioSettingsMenuState *pState = new (g_apPoolBlocks[0]) AAudioSettingsMenuState();
        pState->Unk7F050CE4(7);
        break;
    }
    case ENTRY_Controls: {
        AControllerHelpMenuState *pState = new (g_apPoolBlocks[0]) AControllerHelpMenuState();
        pState->Unk7F050CE4(8);
        break;
    }
    case ENTRY_Autosave:
        if (!TSingleton<AAutosaveManager>::ms_pSingleton->m_bEnabled) {
            ACheckAutosaveMenuState *pState = new (g_apPoolBlocks[0]) ACheckAutosaveMenuState();
            pState->Unk7F050CE4(11);
            break;
        }
    case ENTRY_Leave:
        if (m_bQuit == TTRUE) {
            AInGameQuitState *pState = new (g_apPoolBlocks[0]) AInGameQuitState();
            pState->Unk7F050CE4(12);
        } else {
            AInGameLeaveState *pState = new (g_apPoolBlocks[0]) AInGameLeaveState();
            pState->Unk7F050CE4(13);
        }
        break;
    default:
        TUnk80135098::ms_pSingleton->m_oUnk138 = TUnk80135098Controller();
        lbl_801352C8->m_iUnk494 = 0;
        break;
    }
    ABaseMenuState::OnRemoval();
}

void AInGamePauseState::OnActivate()
{
    ShowFinds(TTRUE);
    ABaseMenuState::OnActivate();
}

void AInGamePauseState::OnDeactivate()
{
    ShowFinds(TFALSE);
    ABaseMenuState::OnDeactivate();
}

void AInGamePauseState::ShowFinds(TBOOL a_bShow)
{
    if (!a_bShow) {
        for (TINT i = 0; i < MAX_FINDS; i++)
            m_aFinds[i].RemoveSelf();
        m_oRight.RemoveSelf();
        m_oLeft.RemoveSelf();
        m_oHint.RemoveSelf();
    } else {
        m_oLeft.TUnk7F18BD34::SetDimensions(0.0f, 0.0f);
        m_oRight.TUnk7F18BD34::SetDimensions(0.0f, 0.0f);
        TUnk7F086C1C *pGame = lbl_801352C8;
        TUnk7F086C1C::Finds oFinds;
        pGame->GetFinds(TString8(pGame->GetCurrentLevelName()), oFinds);
        TINT iNumFinds = oFinds.Size();
        for (TINT i = 0; i < iNumFinds; i++) {
            if ((i & 1) == 0)
                AddBelow(&m_aFinds[i], &m_oLeft);
            else
                AddBelow(&m_aFinds[i], &m_oRight);
        }
        TUnk7F18BD34 *pRoot = TUnk80135224::ms_pSingleton->GetRootElement();
        pRoot->AddChildTail(&m_oHint);
        pRoot->AddChildTail(&m_oLeft);
        m_oLeft.AddChildTail(&m_oRight);
    }
}

TBOOL AInGamePauseState::OnUpdate(TFLOAT a_fDeltaTime)
{
    if (m_oUnk2C.m_iState == TUnk7F06B4D4::STATE_Open) {
        m_oUnk1BC4.Update(a_fDeltaTime);
        m_oFade.Update(a_fDeltaTime);
    }
    m_oInput.Unk7F008E50(a_fDeltaTime);
    if (m_oInput.Unk7F0097D0(6) == 1) {
        lbl_801352C8->m_iUnk494 = 0;
        return TTRUE;
    }
    return ABaseMenuState::OnUpdate(a_fDeltaTime);
}

void AInGamePauseState::Unk7F04F5D0()
{
    if (TUnk8013558C::ms_pSingleton->m_oUnk04.Size() == TTRUE || lbl_801352C8->IsInBonusLevel() == TTRUE)
        m_bQuit = TTRUE;
}

void AInGamePauseState::Unk7F04F624()
{
    TUnk7F086C1C *pUnk = lbl_801352C8;
    m_bBaseCamp = (!pUnk->IsInBaseCamp() && pUnk->IsLevelOpen(TString8(pUnk->GetLevelFile(10)))) || pUnk->IsInBonusLevel();
}

void AInGamePauseState::AddBelow(TUnk7F18BD34 *a_pElement, TUnk7F18BD34 *a_pParent)
{
    TUnk80135224Data *pData = TUnk80135224::ms_pSingleton->m_pUnk58;
    TFLOAT fWidth;
    TFLOAT fHeight;
    a_pElement->GetDimensions(fWidth, fHeight);
    TFLOAT fParentWidth;
    TFLOAT fParentHeight;
    a_pParent->GetDimensions(fParentWidth, fParentHeight);
    // The height the parent has so far is where the new element goes.
    TFLOAT fTop = fParentHeight;
    a_pElement->SetAnchors(1, 1);
    a_pElement->GetTransform().SetTranslation(0.0f, fTop + pData->m_fUnk874);
    a_pParent->SetDimensions(TMath::Max(fWidth, fParentWidth), fTop + fHeight + pData->m_fUnk874);
    a_pParent->AddChildTail(a_pElement);
}

void AInGamePauseState::StartFades()
{
    TUnk80135224Data *pData = TUnk80135224::ms_pSingleton->m_pUnk58;
    TUnk7F0676F4 oParams;
    oParams.m_iUnk0C = 1;
    oParams.m_fUnk00 = 1.0f;
    oParams.m_iUnk18 = 0;
    oParams.m_fUnk14 = pData->m_fUnk87C;
    oParams.m_fUnk04 = 0.0f;
    oParams.m_fUnk10 = 0.0f;
    oParams.m_fUnk08 = 1.0f;
    m_oFade.Start(oParams, TNULL);
    oParams.m_fUnk08 = pData->m_fUnk878;
    m_oUnk1BC4.Start(oParams, TNULL);
}
