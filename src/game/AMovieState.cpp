// Plays movies.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TMemory.h"
#include "toshi/TObject.h"
#include "toshi/TString8.h"
#include "game/AInputMap.h"
#include "game/AApplication.h"
#include "game/AAssetStreaming.h"
#include "game/ACreditsMenuState.h"
#include "game/AInGameState.h"
#include "game/ALocaleManager.h"
#include "game/AMoviePlayer.h"
#include "game/AMovieState.h"
#include "game/ARenderer.h"
#include "game/PoolBlocks.h"
#include "game/SoundFunctions.h"
#include "game/AMenuBackground.h"
#include "game/AGameEventManager.h"
#include "game/ASubtitleManager.h"
#include "game/AInputManager2.h"
#include "game/AMusicManager.h"
#include "game/AGUIManager.h"
#include "game/ATerrainInterface.h"
#include "toshi/T2GUI.h"
#include "game/AGameStateController.h"


void SetRenderMask(TINT a_iValue) __asm__("SetRenderMask__Fi");
TINT MakeMask(TINT a_iIndex1, TINT a_iIndex2);

static inline TBOOL IsCreated(void *a_pObject) { return a_pObject != TNULL; }

TDEFINE_CLASS_NORUNTIME(AMovieState, AGameState, 0x10000, 1);

AMovieState::AMovieState(const TCHAR *a_szName, TBOOL a_bSound, TBOOL a_bOfLanguage, AGameState *a_pNext)
    : m_aMovies(&g_oGlobalAllocator, 1, 0), m_bSound(a_bSound), m_bOfLanguage(a_bOfLanguage), m_iMovie(0), m_pNext(a_pNext), m_iState(STATE_Loading),
      m_pSubtitles(TNULL), m_iOldMode(AInputManager2::ms_pSingleton->m_iContext), m_bAnyButton(TFALSE), m_bShowBackground(TTRUE), m_bAutosaves(TFALSE),
      m_bCredits(TFALSE), m_fTime(0.0f)
{
    m_aMovies.PushBack(a_szName);
    PlaceText();
}

AMovieState::AMovieState(const TCHAR **a_pszNames, TINT a_iNumMovies, TBOOL a_bSound, TBOOL a_bOfLanguage, AGameState *a_pNext)
    : m_aMovies(&g_oGlobalAllocator, a_iNumMovies, 0), m_bSound(a_bSound), m_bOfLanguage(a_bOfLanguage), m_iMovie(0), m_pNext(a_pNext),
      m_iState(STATE_Loading), m_pSubtitles(TNULL), m_iOldMode(AInputManager2::ms_pSingleton->m_iContext), m_bAnyButton(TFALSE),
      m_bShowBackground(TTRUE), m_bAutosaves(TFALSE), m_bCredits(TFALSE), m_fTime(0.0f)
{
    for (TINT i = 0; i < a_iNumMovies; i++)
        m_aMovies.PushBack(a_pszNames[i]);
    PlaceText();
}

AMovieState::~AMovieState()
{
    m_aMovies.Clear();
}

void AMovieState::OnInsertion() {}

void AMovieState::OnActivate()
{
    AInputManager2 *pInput = AInputManager2::ms_pSingleton;
    m_iOldMode = pInput->m_iContext;
    m_iOldGroups = g_iRenderMask;
    SetRenderMask(16);
    TFLOAT fWidth, fHeight;
    g_pGUI->GetRootElement()->GetDimensions(fWidth, fHeight);
    fWidth += 1.0f;
    fHeight += 1.0f;
    AInputManager2::ms_pSingleton->SetContext(AInputMap::CONTEXT_Movie);
    m_oInput.AddMapping(AInputMap::ACTION_SkipMovie, TFALSE, -1.0f);
    m_oInput.Update(0.0f);
    if (TSingleton<AMoviePlayer>::ms_pSingleton->IsMoviePaused() == TTRUE) {
        TSingleton<AMoviePlayer>::ms_pSingleton->PauseMovie(TFALSE);
        ASubtitleManager::ms_pSingleton->m_bPaused = 1;
    }
}

TBOOL AMovieState::OnUpdate(TFLOAT a_fDeltaTime)
{
    m_oInput.Update(a_fDeltaTime);
    m_fTime += a_fDeltaTime;
    switch (m_iState) {
    case STATE_Loading:
        if (!AAssetStreaming::ms_pSingleton->HasActiveJobs()
            && (!IsCreated(ATerrainInterface::ms_pSingleton) || !ATerrainInterface::ms_pSingleton->HasVIS() || (!ATerrainInterface::ms_pSingleton->HasAnyLODsLoading() && !ATerrainInterface::ms_pSingleton->HasAnyLODsQueued()))) {
            m_oText.RemoveSelf();
            g_oTheApp.SetRenderWorld(TFALSE);
            AMusicManager::ms_pSingleton->PauseNow();
            PlayMovie(0);
        } else {
            if (m_bShowBackground == TTRUE) {
                AMenuBackground *pBackground = TSingleton<AMenuBackground>::ms_pSingleton;
                pBackground->SetType(1);
                pBackground->Show();
                m_bShowBackground = TFALSE;
            }
            AGUIManager::ms_pSingleton->GetSafeArea()->AddChildTail(&m_oText);
        }
        break;
    case STATE_Playing:
        if (m_pSubtitles)
            m_pSubtitles->Update(a_fDeltaTime);
        if ((m_oInput.IsJustDown(32) == TTRUE && m_fTime > 1.0f) || IsMovieDone() == TTRUE
            || (m_bAnyButton == TTRUE && AInputManager2::ms_pSingleton->IsAnyButtonPressed() == TTRUE)) {
            StopMovie();
            NextMovie();
        }
        break;
    case STATE_Done:
        return TTRUE;
    }
    return AGameState::OnUpdate(a_fDeltaTime);
}

void AMovieState::NextMovie()
{
    m_iMovie++;
    if (m_iMovie < m_aMovies.Size())
        PlayMovie(0);
    else
        m_iState = STATE_Done;
}

void AMovieState::PlayMovie(TINT a_iFlags)
{
    ((ALocaleManager *)T2Locale::ms_pSingleton)->GetMovieLanguage();
    TString8 strName(m_aMovies.At(m_iMovie));
    m_pSubtitles = ASubtitleManager::ms_pSingleton->Start(strName, MakeMask(0, 1), -1.0f, 0);
    if (m_bOfLanguage == TTRUE) {
        strName.Concat("_", -1);
        strName.Concat(((ALocaleManager *)T2Locale::ms_pSingleton)->GetLanguageName(), -1);
    }
    TINT iTrack = 0;
    if (m_bSound == TTRUE)
        iTrack = ((ALocaleManager *)T2Locale::ms_pSingleton)->GetMovieLanguage();
    TBOOL bPlaying = TSingleton<AMoviePlayer>::ms_pSingleton->PlayMovie(strName.GetBuffer(), iTrack, GetSoundCategoryVolume(4), a_iFlags);
    m_iState = !bPlaying ? STATE_Done : STATE_Playing;
    m_fTime = 0.0f;
}

void AMovieState::StopMovie()
{
    ARenderer::ms_pSingleton->m_bSkipFrame = TTRUE;
    TSingleton<AMoviePlayer>::ms_pSingleton->StopMovie();
    if (m_pSubtitles) {
        ASubtitleManager::ms_pSingleton->Stop(m_pSubtitles);
        m_pSubtitles = TNULL;
    }
}

TBOOL AMovieState::IsMovieDone()
{
    return TSingleton<AMoviePlayer>::ms_pSingleton->IsMoviePlaying() ^ TTRUE;
}

void AMovieState::OnDeactivate()
{
    if (TSingleton<AMoviePlayer>::ms_pSingleton->IsMoviePlaying() == TTRUE) {
        TSingleton<AMoviePlayer>::ms_pSingleton->PauseMovie(TTRUE);
        ASubtitleManager::ms_pSingleton->m_bPaused = 1;
    }
    AInputManager2::ms_pSingleton->SetContext(m_iOldMode);
    SetRenderMask(m_iOldGroups);
    g_oTheApp.SetRenderWorld(TTRUE);
    TSingleton<AMenuBackground>::ms_pSingleton->Hide();
    m_oText.RemoveSelf();
}

void AMovieState::OnRemoval()
{
    AMusicManager::ms_pSingleton->QueuePause(TFALSE, 1.0f, 0);
    AGameEventManager *pGame = AGameEventManager::ms_pSingleton;
    TString8 strName(m_aMovies[0]);
    if (strName.Find("Hub", 0) != -1 && AGameStateController::ms_pSingleton->GetCurrentState()->IsA(&AInGameState::ms_oClass))
        pGame->ShowLoading(1);
    if (m_pNext)
        AGameStateController::ms_pSingleton->PushState(m_pNext);
    else if (AGameEventManager::ms_pSingleton->IsLastEvent())
        pGame->DoNextEvent();
    if (m_bCredits == TTRUE) {
        ACreditsMenuState *pState = new (g_apPoolBlocks[0]) ACreditsMenuState();
        pState->m_bEndOfGame = TTRUE;
        pState->Enter(MENU_Credits);
    } else if (m_bAutosaves == TTRUE) {
        pGame->ShowEndLevelSave();
        g_oTheApp.SetPaused(TFALSE);
    }
}

TINT AMovieState::CheckForControllerRemoval()
{
    return !AInputManager2::ms_pSingleton->m_oInGameControllers.IsEmpty();
}

void AMovieState::PlaceText()
{
    TFLOAT fWidth, fHeight;
    m_oText.GetDimensions(fWidth, fHeight);
    m_oText.SetAnchors(T2GUIATTACHMENT_MIDDLECENTER, T2GUIATTACHMENT_BOTTOMLEFT);
    m_oText.SetTransform(-fWidth * 0.5f, 0.0f, 0.0f);
}

// A removed function; only its number is left.
static TSTRIPPED TFLOAT AMovieState_Stripped() { return -1.0f; }
