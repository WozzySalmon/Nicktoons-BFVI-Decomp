// The stack of the game's states.
#include <new>
#include "toshi/TEmptyName.h"
#include "game/AGameStateController.h"
#include "game/AApplication.h"
#include "game/AGameState.h"
#include "game/PoolBlocks.h"
#include "toshi/T2GUIRectangle.h"
#include "game/AGUIManager.h"
#include "game/ATerrainInterface.h"
#include "toshi/T2GUI.h"
#include "toshi/TMath.h"


typedef AGameStateController::States States;

AGameStateController *AGameStateController::ms_pSingleton = TNULL;

template <> AGameState *&States::Back();
template <> void States::PopBack();
template <> TBOOL States::IsEmpty() const;
template <> void States::PushBack(AGameState *const &a_rItem);
template <> TINT States::Size() const;

template <class T>
static inline TBOOL IsCreated(T *a_pSingleton)
{
    return a_pSingleton != TNULL;
}

AGameStateController::AGameStateController() : m_bPushing(TFALSE), m_fFadeTime(0.0f), m_fFadeDuration(0.0f), m_pFade(TNULL), m_fBarsDuration(0.0f)
{
}

AGameStateController::~AGameStateController()
{
}

void AGameStateController::Create()
{
    TFLOAT fWidth;
    TFLOAT fHeight;
    g_pGUI->GetRootElement()->GetDimensions(fWidth, fHeight);

    m_pFade = new (g_apPoolBlocks[0]) T2GUIRectangle();
    fWidth += 1.0f;
    fHeight += 1.0f;
    m_pFade->Create(fWidth, fHeight);
    m_pFade->SetAnchors(T2GUIATTACHMENT_MIDDLECENTER, T2GUIATTACHMENT_MIDDLECENTER);
    TFLOAT fAlpha = 0.0f;
    m_pFade->SetColour(0xFF);
    m_pFade->SetVisible(TFALSE);
    m_pFade->SetAlpha(fAlpha);
    m_pFade->SetGroups(0x1D);
    AGUIManager::ms_pSingleton->GetSafeArea()->AddChildTail(m_pFade);

    TFLOAT fOffset = (fHeight - AGUIManager::ms_pSingleton->GetSafeArea()->GetHeight()) * 0.5f;
    m_fTopBarHeight = fHeight * 0.12053572f;
    m_pTopBar = new (g_apPoolBlocks[0]) T2GUIRectangle();
    m_pTopBar->Create(fWidth, m_fTopBarHeight);
    m_pTopBar->SetAnchors(T2GUIATTACHMENT_TOPCENTER, T2GUIATTACHMENT_TOPCENTER);
    m_pTopBar->SetColour(0xFF);
    m_pTopBar->SetTransform(0.0f, -fOffset, 0.0f);
    m_pTopBar->SetVisible(TFALSE);
    m_pTopBar->SetGroups(0x1D);

    m_fBottomBarHeight = fHeight * 0.16517858f;
    m_pBottomBar = new (g_apPoolBlocks[0]) T2GUIRectangle();
    m_pBottomBar->Create(fWidth, m_fBottomBarHeight);
    m_pBottomBar->SetAnchors(T2GUIATTACHMENT_BOTTOMCENTER, T2GUIATTACHMENT_BOTTOMCENTER);
    m_pBottomBar->SetColour(0xFF);
    m_pBottomBar->SetTransform(0.0f, fOffset, 0.0f);
    m_pBottomBar->SetVisible(TFALSE);
    m_pBottomBar->SetGroups(0x1D);

    AGUIManager::ms_pSingleton->GetSafeArea()->AddChildTail(m_pTopBar);
    AGUIManager::ms_pSingleton->GetSafeArea()->AddChildTail(m_pBottomBar);
    PushState(new (g_apPoolBlocks[0]) AGameState());
}

void AGameStateController::Update(TFLOAT a_fDeltaTime)
{
    a_fDeltaTime = TMath::Min(a_fDeltaTime, 0.1f);
    if (GetCurrentState()->OnUpdate(a_fDeltaTime) == TTRUE) {
        if (!(IsCreated(ATerrainInterface::ms_pSingleton) && ATerrainInterface::ms_pSingleton->HasVIS() && (ATerrainInterface::ms_pSingleton->HasAnyLODsLoading() || ATerrainInterface::ms_pSingleton->HasAnyLODsQueued())))
            GetCurrentState()->RemoveSelf();
    }
    UpdateFade(a_fDeltaTime);
    UpdateWidescreen(a_fDeltaTime);
}

void AGameStateController::Destroy()
{
    AGameState *pState = m_vStates.Back();
    m_vStates.PopBack();
    pState->DoDeactivate();
    pState->DoRemoval();
    delete pState;
    UnloadGUI();
}

void AGameStateController::PushState(AGameState *a_pState)
{
    m_bPushing = TTRUE;
    if (!m_vStates.IsEmpty()) {
        if (!(m_vStates.Back()->m_uiStateFlags & AGameState::FLAG_Suspended)) {
            m_vStates.Back()->OnSuspend();
            m_vStates.Back()->m_uiStateFlags |= AGameState::FLAG_Suspended;
        }
        if (m_vStates.Back()->m_uiStateFlags & AGameState::FLAG_Active) {
            m_vStates.Back()->OnDeactivate();
            m_vStates.Back()->m_uiStateFlags &= ~AGameState::FLAG_Active;
        }
    }
    m_vStates.PushBack(a_pState);
    if (!(a_pState->m_uiStateFlags & AGameState::FLAG_Inserted)) {
        a_pState->OnInsertion();
        a_pState->m_uiStateFlags |= AGameState::FLAG_Inserted;
    }
    if ((a_pState->m_uiStateFlags & AGameState::FLAG_Active) == 0) {
        a_pState->OnActivate();
        a_pState->m_uiStateFlags |= AGameState::FLAG_Active;
    }
    m_bPushing = TFALSE;
}

void AGameStateController::PopCurrentState()
{
    AGameState *pState = GetCurrentState();
    if (m_vStates.Size() > 1)
        PopState(pState);
}

void AGameStateController::PopState(AGameState *a_pState)
{
    AGameState *pState = m_vStates.Back();
    m_vStates.PopBack();
    pState->DoDeactivate();
    pState->DoRemoval();

    if (m_vStates.Size() == 1) {
        g_oTheApp.TApplication::Destroy();
    } else {
        if (m_vStates.Back()->m_uiStateFlags & AGameState::FLAG_Suspended) {
            m_vStates.Back()->OnResume(pState);
            m_vStates.Back()->m_uiStateFlags &= ~AGameState::FLAG_Suspended;
        }
        if ((m_vStates.Back()->m_uiStateFlags & AGameState::FLAG_Active) == 0) {
            m_vStates.Back()->OnActivate();
            m_vStates.Back()->m_uiStateFlags |= AGameState::FLAG_Active;
        }
    }
    delete pState;
}

AGameState *AGameStateController::GetCurrentState()
{
    return m_vStates.Back();
}

void AGameStateController::ResetStack()
{
    TBOOL bFirst = TTRUE;
    while (m_vStates.Size() > 1) {
        AGameState *pState = m_vStates.Back();
        m_vStates.PopBack();
        if (bFirst) {
            bFirst = TFALSE;
            pState->DoDeactivate();
        }
        pState->DoRemoval();
        delete pState;
    }
}

void AGameStateController::EnableFade(TBOOL a_bVisible)
{
    m_pFade->SetVisible(a_bVisible);
    AGUIManager::ms_pSingleton->GetSafeArea()->AddChildTail(m_pFade);
}

void AGameStateController::SetFade(TFLOAT a_fAlpha)
{
    m_pFade->SetAlpha(a_fAlpha);
}

TFLOAT AGameStateController::GetFade()
{
    return (m_pFade->m_uiColour & 0xFF) * (1.0f / 255.0f);
}

void AGameStateController::FadeToBlack(TFLOAT a_fDuration)
{
    m_bFadeOut = TTRUE;
    m_fFadeDuration = a_fDuration;
    m_fFadeTime = 0.0f;
    SetFade(0.0f);
    EnableFade(TTRUE);
}

void AGameStateController::FadeFromBlack(TFLOAT a_fDuration)
{
    m_bFadeOut = TFALSE;
    m_fFadeDuration = a_fDuration;
    m_fFadeTime = 0.0f;
    SetFade(1.0f);
    EnableFade(TTRUE);
}

TBOOL AGameStateController::IsFading()
{
    return m_fFadeDuration > 0.0f && m_fFadeTime <= m_fFadeDuration;
}

void AGameStateController::UpdateFade(TFLOAT a_fDeltaTime)
{
    if (m_fFadeDuration > 0.0f) {
        m_fFadeTime += a_fDeltaTime;
        if (m_fFadeTime > m_fFadeDuration) {
            if (m_bFadeOut)
                SetFade(1.0f);
            else
                SetFade(0.0f);
        } else {
            TFLOAT fAlpha = m_fFadeTime / m_fFadeDuration;
            if (m_bFadeOut)
                SetFade(fAlpha);
            else
                SetFade(1.0f - fAlpha);
        }
    }
}

void AGameStateController::UnloadGUI()
{
    if (m_pFade != TNULL) {
        m_pFade->RemoveSelf();
        delete m_pFade;
        m_pFade = TNULL;
    }
    if (m_pBottomBar != TNULL) {
        m_pBottomBar->RemoveSelf();
        delete m_pBottomBar;
        m_pBottomBar = TNULL;
    }
    if (m_pTopBar != TNULL) {
        m_pTopBar->RemoveSelf();
        delete m_pTopBar;
        m_pTopBar = TNULL;
    }
}

void AGameStateController::SetWidescreen(TBOOL a_bShow, TFLOAT a_fDuration)
{
    if (a_fDuration == 0.0f) {
        if (a_bShow) {
            m_pTopBar->SetHeight(m_fTopBarHeight);
            m_pTopBar->SetVisible(TTRUE);
            m_pBottomBar->SetHeight(m_fBottomBarHeight);
            m_pBottomBar->SetVisible(TTRUE);
        } else {
            m_pTopBar->SetVisible(TFALSE);
            m_pBottomBar->SetVisible(TFALSE);
        }
    } else {
        if (a_bShow) {
            m_pTopBar->SetHeight(1.0f);
            m_pTopBar->SetVisible(TTRUE);
            m_pBottomBar->SetHeight(1.0f);
            m_pBottomBar->SetVisible(TTRUE);
        } else {
            m_pTopBar->SetHeight(m_fTopBarHeight - 1.0f);
            m_pTopBar->SetVisible(TTRUE);
            m_pBottomBar->SetHeight(m_fBottomBarHeight - 1.0f);
            m_pBottomBar->SetVisible(TTRUE);
        }
    }
    m_fBarsTime = 0.0f;
    m_fBarsDuration = a_fDuration;
    m_bShowBars = a_bShow;
}

void AGameStateController::UpdateWidescreen(TFLOAT a_fDeltaTime)
{
    if (m_fBarsTime == m_fBarsDuration) {
        m_fBarsTime = 0.0f;
        m_fBarsDuration = 0.0f;
    }
    if (m_fBarsDuration > 0.0f) {
        m_fBarsTime += a_fDeltaTime;
        if (!m_bShowBars) {
            if (m_fBarsTime >= m_fBarsDuration) {
                m_pTopBar->SetVisible(TFALSE);
                m_pBottomBar->SetVisible(TFALSE);
                m_fBarsTime = 0.0f;
                m_fBarsDuration = 0.0f;
                return;
            }
        } else if (m_fBarsTime > m_fBarsDuration) {
            m_fBarsTime = m_fBarsDuration;
        }

        TFLOAT fPart = m_fBarsTime / m_fBarsDuration;
        if (m_bShowBars) {
            m_pTopBar->SetHeight(m_fTopBarHeight * fPart);
            m_pBottomBar->SetHeight(m_fBottomBarHeight * fPart);
        } else {
            TFLOAT fLeft = 1.0f - fPart;
            m_pTopBar->SetHeight(m_fTopBarHeight * fLeft);
            m_pBottomBar->SetHeight(m_fBottomBarHeight * fLeft);
        }
    }
}

TFLOAT AGameStateController::UnkStripped() { return -1.0f; }

template <> AGameState *&States::Back()
{
    return m_aItems[m_iNumElements - 1];
}

template <> void States::PopBack()
{
    m_iNumElements--;
    m_aItems[m_iNumElements] = TNULL;
}

template <> TBOOL States::IsEmpty() const
{
    return m_iNumElements == 0;
}

template <> void States::PushBack(AGameState *const &a_rItem)
{
    m_aItems[m_iNumElements] = a_rItem;
    m_iNumElements++;
}

template <> TINT States::Size() const
{
    return m_iNumElements;
}
