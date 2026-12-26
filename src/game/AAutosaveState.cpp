// Unit 0x7F0ADCD0-0x7F0AE6A4: AAutosaveState and AAutosaveManager
// (include/game/AAutosaveManager.h; OpenToshi's AAutosaveManager.cpp).
#include <new>
#include "toshi/TRenderName.h"
#include "game/SaveLoad.h"
#include "game/ALocaleString.h"
#include "game/AAutosaveManager.h"
#include "game/AMoviePlayer.h"
#include "game/PoolBlocks.h"
#include "game/SaveGameMenuStates.h"
#include "game/SaveLoadSKU.h"
#include "toshi/T2GUIFont.h"
#include "game/AApplication.h"
#include "game/ASaveFile.h"
#include "game/AInputManager2.h"
#include "game/AGUIManager.h"
#include "toshi/T2Locale.h"
#include "toshi/TMemory.h"
#include "toshi/TUtil.h"
#include "game/AMessageBox.h"
#include "game/AFontManager.h"

// Its m_pUnk28, the save file.

// The state that saves in the background: AAutosaveManager runs it.
class AAutosaveState : public SaveLoadSKU {
    TDECLARE_CLASS();

public:
    AAutosaveState();
    virtual ~AAutosaveState() {};
};

TDEFINE_CLASS_NORUNTIME(AAutosaveState, SaveLoadSKU, 0x10000, 1);

AAutosaveState::AAutosaveState() : SaveLoadSKU(g_oTheApp.m_pSaveFile, TTRUE)
{
}

AAutosaveManager::AAutosaveManager()
    : m_eState(STATE_Idle), m_iIconState(ICONSTATE_Hidden), m_bEnabled(TTRUE), m_pAutosaveState(TNULL), m_iCardChanged(0)
{
    SetUpText();
}

AAutosaveManager::~AAutosaveManager()
{
    m_oText.RemoveSelf();
    delete m_pAutosaveState;
}

void AAutosaveManager::SetUpText()
{
    T2GUIFont *pFont = g_pRekordFont;
    const TWCHAR *wszText = T2Locale::ms_pSingleton->GetString(ALocaleString::SaveIcon);
    m_oText.SetFont(pFont, pFont->GetTextWidth(wszText, 1.0f));
    m_oText.ShowText(wszText, TTRUE);
    m_oText.SetAnchors(T2GUIATTACHMENT_BOTTOMRIGHT, T2GUIATTACHMENT_BOTTOMRIGHT);
}

void AAutosaveManager::OnSaveFinished(TINT a_iResult)
{
    m_eState = STATE_Idle;
    switch (a_iResult) {
    case SaveLoad::RESULT_Done:
        break;
    case SaveLoad::RESULT_CardChanged: {
        RestoreSlot();
        m_eState = STATE_Idle;
        GetSingleton()->m_iCardChanged = 1;
        AChangedMemCardConfirmSaveMenuState *pMenu = new (g_apPoolBlocks[0]) AChangedMemCardConfirmSaveMenuState();
        pMenu->Enter(MENU_ChangedMemCard);
        break;
    }
    default:
        RestoreSlot();
        break;
    }
}

void AAutosaveManager::RestoreSlot()
{
    TUtil::MemCopy(&g_oTheApp.m_pSaveFile->m_pData->GetSlot(g_oTheApp.m_iIndex), &m_oBackup, sizeof(m_oBackup));
}

void AAutosaveManager::CancelSave()
{
    m_pAutosaveState->CancelJob();
}

void AAutosaveManager::Update(TFLOAT a_fDeltaTime)
{
    switch (m_eState) {
    case STATE_Idle:
        break;
    case STATE_Start: {
        m_eState = STATE_Save;
        TINT iOldContext = AInputManager2::ms_pSingleton->m_iContext;
        m_pAutosaveState = new AAutosaveState();
        AInputManager2::ms_pSingleton->SetContext(iOldContext);
        break;
    }
    case STATE_Save:
        m_eState = STATE_Saving;
        m_pAutosaveState->StartAutosave();
        break;
    case STATE_Saving:
        if (m_pAutosaveState->OnUpdate(a_fDeltaTime) == TTRUE) {
            m_eState = STATE_Done;
            StartFade(ICONSTATE_FadeOut);
        }
        break;
    case STATE_Done: {
        TINT iResult = m_pAutosaveState->GetResult();
        delete m_pAutosaveState;
        m_pAutosaveState = TNULL;
        switch (iResult) {
        case SaveLoad::RESULT_Done:
            m_eState = STATE_Idle;
            break;
        case SaveLoad::RESULT_CardChanged: {
            RestoreSlot();
            m_eState = STATE_Idle;
            g_oTheApp.SetPaused(1);
            GetSingleton()->m_iCardChanged = 1;
            AChangedMemCardConfirmSaveMenuState *pMenu = new (g_apPoolBlocks[0]) AChangedMemCardConfirmSaveMenuState();
            pMenu->Enter(MENU_ChangedMemCard);
            break;
        }
        default: {
            m_eState = STATE_Failed;
            g_oTheApp.SetPaused(1);
            AFailedAutosaveMenuState *pMenu = new (g_apPoolBlocks[0]) AFailedAutosaveMenuState();
            pMenu->Enter(MENU_FailedAutosave);
            break;
        }
        }
        break;
    }
    }

    if (m_iIconState != ICONSTATE_Hidden) {
        UpdateFade(a_fDeltaTime);
        UpdateTextPosition();
    }
}

void AAutosaveManager::UpdateTextPosition()
{
    AGUIManagerData *pStyle = AGUIManager::ms_pSingleton->m_pData;
    T2GUITransform &rTransform = m_oText.GetTransform();
    if (AMessageBox::ms_pSingleton->IsShown())
        rTransform.SetTranslation(-pStyle->m_fAutosaveRight, -pStyle->m_fAutosaveHudBottom - AMessageBox::ms_pSingleton->GetTop());
    else
        rTransform.SetTranslation(-pStyle->m_fAutosaveRight, -pStyle->m_fAutosaveBottom);
}

void AAutosaveManager::Save()
{
    if (m_bEnabled && !AMoviePlayer::GetSingleton()->IsMoviePlaying() && m_eState == STATE_Idle) {
        m_eState = STATE_Start;
        StartFade(ICONSTATE_FadeIn);
        ASaveSlot &rSlot = g_oTheApp.m_pSaveFile->m_pData->GetSlot(g_oTheApp.m_iIndex);
        TUtil::MemCopy(&m_oBackup, &rSlot, sizeof(m_oBackup));
        rSlot.m_iUsed = 1;
        TUtil::MemCopy(&rSlot.m_oGame, g_oTheApp.m_pCurrentGame, sizeof(rSlot.m_oGame));
    }
}

// The colour's last byte, from 0 to 1. Not a member: its constant would then
// be written in the file with the element's vtable too.
static inline TFLOAT GetAlpha(const T2GUIElement &a_rcElement)
{
    return (a_rcElement.m_uiColour & 0xFF) * (1.0f / 255.0f);
}

// The fade starts from the text's alpha if the other fade is running.
void AAutosaveManager::GetFade(TINT a_iIconState, AAnimatedValueSettings &a_rParams)
{
    switch (a_iIconState) {
    case ICONSTATE_FadeIn:
        a_rParams.m_iHasStopValue = 1;
        a_rParams.m_iMode = 0;
        a_rParams.m_fMax = 1.0f;
        a_rParams.m_fPeriod = 0.2f;
        a_rParams.m_fMin = 0.0f;
        if (m_iIconState == ICONSTATE_FadeOut)
            a_rParams.m_fStartValue = GetAlpha(m_oText);
        else
            a_rParams.m_fStartValue = 0.0f;
        a_rParams.m_fStopValue = 1.0f;
        break;
    case ICONSTATE_FadeOut:
        a_rParams.m_iHasStopValue = 1;
        a_rParams.m_iMode = 1;
        a_rParams.m_fMax = 1.0f;
        a_rParams.m_fPeriod = 0.5f;
        a_rParams.m_fMin = 0.0f;
        if (m_iIconState == ICONSTATE_FadeIn)
            a_rParams.m_fStartValue = GetAlpha(m_oText);
        else
            a_rParams.m_fStartValue = 1.0f;
        a_rParams.m_fStopValue = 0.0f;
        break;
    }
}

void AAutosaveManager::StartFade(TINT a_iIconState)
{
    if (a_iIconState == ICONSTATE_FadeIn)
        AGUIManager::ms_pSingleton->GetSafeArea()->AddChildTail(&m_oText);
    AAnimatedValueSettings oParams;
    GetFade(a_iIconState, oParams);
    m_oFade.RemoveElement(&m_oText);
    m_oFade.Start(oParams, &m_oText);
    m_oFade.Reset();
    m_oFade.SetPlaying(TTRUE);
    m_iIconState = a_iIconState;
}

void AAutosaveManager::UpdateFade(TFLOAT a_fDeltaTime)
{
    m_oFade.Update(a_fDeltaTime);
    switch (m_iIconState) {
    case ICONSTATE_FadeIn:
        if (!m_oFade.IsPlaying())
            m_iIconState = ICONSTATE_Shown;
        break;
    case ICONSTATE_FadeOut:
        if (!m_oFade.IsPlaying()) {
            m_oText.RemoveSelf();
            m_oFade.SetPlaying(TFALSE);
            m_iIconState = ICONSTATE_Hidden;
        }
        break;
    case ICONSTATE_Shown:
        break;
    }
}
