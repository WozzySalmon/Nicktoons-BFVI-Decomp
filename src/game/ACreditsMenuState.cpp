// ACreditsMenuState, the credits.
#include <new>
#include "toshi/TEmptyName.h"
#include "game/AInputMap.h"
#include "game/ALocaleString.h"
#include "game/AApplication.h"
#include "game/ACreditsMenuState.h"
#include "game/AEndOfGameState.h"
#include "game/PoolBlocks.h"
#include "game/AGameEventManager.h"
#include "game/ASaveFile.h"
#include "toshi/T2Locale.h"
#include "game/AInputManager2.h"
#include "game/AGUIManager.h"
#include "toshi/T2GUI.h"
#include "toshi/TString8.h"
#include "game/AFontManager.h"

extern TINT g_iMenuMusic; // the menus' music
extern const TINT g_iDefaultMenuMusic; // the usual one

void HideBackgroundPicture() __asm__("HideBackgroundPicture__Fv");
void PlayMenuMusic() __asm__("PlayMenuMusic__Fv");

TDEFINE_CLASS(ACreditsMenuState, ABaseMenuState, 0x10000, 4);

const TINT ACreditsMenuState::StyleIterator::ms_aiStyles[NUM_TEXTS] = {
    0, 1, 3, 1, 3, 1, 3, 1, 3, 1, 3, 1, 3, 2, 2, 2, 2, 2, 2, 2, 2, 1, 3, 2,
    1, 3, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 1, 3, 2, 2, 2, 2, 2, 2, 1, 3,
    2, 2, 2, 2, 1, 3, 1, 3, 1, 3, 2, 2, 1, 3, 2, 1, 3, 1, 3, 2, 2, 2, 1, 3,
    1, 4, 3, 1, 3, 2, 1, 3, 1, 3, 1, 3, 1, 3, 1, 3, 1, 3, 1, 3, 1, 3, 1, 3,
    6, 5, 6, 5, 6, 5, 6, 5, 6, 5, 6, 5, 6, 5, 6, 5, 6, 5, 6, 5, 6, 5, 6, 5,
    6, 5, 6, 5, 6, 5, 6, 5, 6, 1, 3, 1, 3, 1, 3, 1, 3, 0, 1, 3, 1, 3, 1, 3,
    1, 3, 1, 3, 2, 1, 3, 1, 3, 2, 1, 3, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 1, 3,
    2, 1, 3, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 1, 3, 2, 2, 1, 3, 2, 2, 2, 1, 3,
    1, 3, 1, 3, 1, 3, 2, 2, 2, 1, 3, 1, 3, 1, 3, 1, 3, 1, 3, 1, 3, 1, 3, 1,
    3, 1, 3, 1, 3, 1, 3, 1, 3, 1, 3, 1, 3, 1, 3, 0, 1, 4, 3, 1, 4, 3, 1, 4,
    3, 1, 4, 3, 1, 4, 3, 1, 4, 3, 1, 4, 3, 1, 4, 3, 1, 4, 3, 1, 4, 3, 1, 4,
    3, 1, 4, 3, 1, 4, 3, 1, 3, 2, 2, 2, 2, 2, 2, 2, 2, 1, 3, 2, 2, 1, 3, 2,
};

void ACreditsMenuState::StyleIterator::Reset()
{
    m_iIndex = 0;
}

const TINT *ACreditsMenuState::StyleIterator::GetNext()
{
    return &ms_aiStyles[m_iIndex++];
}

TBOOL ACreditsMenuState::StyleIterator::IsAtEnd()
{
    return m_iIndex == NUM_TEXTS;
}

ACreditsMenuState::ACreditsMenuState()
{
    m_iLine = 0;
    m_oStyles.Reset();
    const TFLOAT fNoGap = 0.0f;
    const TFLOAT fScale = 1.0f;
    m_iText = ALocaleString::FE_MENU_Credits_Start;
    m_bEndOfGame = TFALSE;
    m_aStyles[0].m_pFont = g_pCartoonFont;
    m_aStyles[0].m_fGap = fNoGap;
    m_aStyles[0].m_uiColour = 0xFF9644FF;
    m_aStyles[0].m_fScale = 1.2f;
    m_aStyles[1].m_pFont = g_pCartoonFont;
    m_aStyles[1].m_fGap = fNoGap;
    m_aStyles[1].m_uiColour = 0xFF9644FF;
    m_aStyles[1].m_fScale = fScale;
    m_aStyles[2].m_pFont = g_pRekordFont;
    m_aStyles[2].m_fGap = 15.0f;
    m_aStyles[2].m_uiColour = 0x818926FF;
    m_aStyles[2].m_fScale = fScale;
    m_aStyles[3].m_pFont = g_pRekordFont;
    m_aStyles[3].m_fGap = fNoGap;
    m_aStyles[3].m_uiColour = 0x818926FF;
    m_aStyles[3].m_fScale = fScale;
    m_aStyles[4].m_pFont = g_pCartoonFont;
    m_aStyles[4].m_fGap = 20.0f;
    m_aStyles[4].m_uiColour = 0xFF9644FF;
    m_aStyles[4].m_fScale = fScale;
    m_aStyles[5].m_pFont = g_pRekordFont;
    m_aStyles[5].m_fGap = fNoGap;
    m_aStyles[5].m_uiColour = 0x818926FF;
    m_aStyles[5].m_fScale = fScale;
    m_aStyles[6].m_pFont = g_pRekordFont;
    m_aStyles[6].m_fGap = 15.0f;
    m_aStyles[6].m_uiColour = 0xB6AA11FF;
    m_aStyles[6].m_fScale = fScale;
    AInputManager2::ms_pSingleton->SetContext(AInputMap::CONTEXT_Credits);
    m_oInput.AddMapping(AInputMap::ACTION_Back, 0, -1.0f);
    m_oInput.Update(0.0f);
}

ACreditsMenuState::~ACreditsMenuState() {}

void ACreditsMenuState::OnActivate()
{
    ABaseMenuState::OnActivate();
    m_oPrompts.Dismiss();
    m_oMenu.RemoveSelf();
    AInputManager2::ms_pSingleton->SetContext(AInputMap::CONTEXT_Credits);
}

void ACreditsMenuState::OnInsertion()
{
    TFLOAT fScreenWidth, fScreenHeight;
    g_pGUI->GetRootElement()->GetDimensions(fScreenWidth, fScreenHeight);
    T2GUIElement *pRoot = AGUIManager::ms_pSingleton->GetSafeArea();
    TFLOAT fWidth, fHeight;
    pRoot->GetDimensions(fWidth, fHeight);
    for (TINT i = 0; i < NUM_LINES; i++) {
        m_aLines[i].Init(fWidth, fScreenHeight);
        pRoot->AddChildTail(&m_aLines[i]);
    }

    TINT iStyle = *m_oStyles.GetNext();
    m_aLines[m_iLine].Show(T2Locale::ms_pSingleton->GetString(m_iText), m_aStyles[iStyle].m_pFont, m_aStyles[iStyle].m_fGap);
    m_aLines[m_iLine].SetColour(m_aStyles[iStyle].m_uiColour);
    m_aLines[m_iLine].SetScale(m_aStyles[iStyle].m_fScale);
    m_aLines[m_iLine].GetDimensions(m_fWidth, m_fHeight);

    g_iMenuMusic = 25;
    PlayMenuMusic();
    ABaseMenuState::OnInsertion();
    AInputManager2::ms_pSingleton->SetContext(AInputMap::CONTEXT_Credits);
    m_oMenu.RemoveSelf();
}

void ACreditsMenuState::OnRemoval()
{
    g_iMenuMusic = g_iDefaultMenuMusic;
    HideBackgroundPicture();
    if (m_bEndOfGame == TTRUE) {
        AGameEventManager *pLevels = AGameEventManager::ms_pSingleton;
        pLevels->SetLevelDone(TString8("A3L3"));
        pLevels->SaveLevel(12, TNULL, 0, 1);
        pLevels->SaveLevel(12, g_oTheApp.m_pCurrentGame, 0, 1);
    }
    GoBack();
    ABaseMenuState::OnRemoval();
    if (m_bEndOfGame == TTRUE) {
        AEndOfGameState *pState = new (g_apPoolBlocks[0]) AEndOfGameState();
        pState->Enter(MENU_EndOfGame);
    }
}

TBOOL ACreditsMenuState::OnUpdate(TFLOAT a_fDeltaTime)
{
    TBOOL bDone = TFALSE;
    if (IsSkipped(a_fDeltaTime) == TTRUE) {
        bDone = TTRUE;
    } else if (m_oStyles.IsAtEnd()) {
        if (!m_aLines[m_iLine].IsVisible())
            bDone = TTRUE;
    } else if (m_aLines[m_iLine].IsOnScreen()) {
        m_iLine = (m_iLine + 1) % NUM_LINES;
        TINT iStyle = *m_oStyles.GetNext();
        m_aLines[m_iLine].Show(T2Locale::ms_pSingleton->GetString(++m_iText), m_aStyles[iStyle].m_pFont, m_fHeight - m_aStyles[iStyle].m_fGap);
        m_aLines[m_iLine].SetColour(m_aStyles[iStyle].m_uiColour);
        m_aLines[m_iLine].SetScale(m_aStyles[iStyle].m_fScale);
        m_aLines[m_iLine].GetDimensions(m_fWidth, m_fHeight);
    }
    return bDone;
}

TBOOL ACreditsMenuState::IsSkipped(TFLOAT a_fDeltaTime)
{
    m_oInput.Update(a_fDeltaTime);
    return m_oInput.IsJustDown(0) == 1;
}
