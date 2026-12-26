// Unit 0x7F050228-0x7F051150: AMenuBackground, the front end's data and what is
// behind the menus, and the table of menu states.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TString8.h"
#include "game/AArtMenuState.h"
#include "game/AAudioSettingsMenuState.h"
#include "game/ACheatsEntryMenuState.h"
#include "game/ACheatsMenuState.h"
#include "game/AControllerHelpMenuState.h"
#include "game/ACreditsMenuState.h"
#include "game/AInGameDisableAutosaveState.h"
#include "game/AMoviePlayer.h"
#include "game/ANoUsedSlotsMenuState.h"
#include "game/AVideoMenuState.h"
#include "game/InGameMenuStates.h"
#include "game/MainMenuStates.h"
#include "game/PoolBlocks.h"
#include "game/SaveGameMenuStates.h"
#include "game/ADebugMenuState.h"
#include "game/AMenuBackground.h"
#include "toshi/T2GUI.h"
#include "game/AGameStateController.h"
#include "game/AAct1MenuState.h"
#include "game/AAct2MenuState.h"
#include "game/AAct3MenuState.h"
#include "game/AArtistMenuState.h"
#include "game/ABonus1MenuState.h"
#include "game/ABonus2MenuState.h"
#include "game/ABonusLevelObjectiveMenuState.h"
#include "game/AChoosePlayersState.h"
#include "game/ATestLevelSelectState.h"

AMenuBackground *TSingleton<AMenuBackground>::ms_pSingleton = TNULL;

extern AMoviePlayer *g_pMoviePlayer __asm__("_t10TSingleton1Z12AMoviePlayer.ms_pSingleton");

inline TSingleton<AMenuBackground>::TSingleton() { ms_pSingleton = static_cast<AMenuBackground *>(this); }
inline TSingleton<AMenuBackground>::~TSingleton() { ms_pSingleton = TNULL; }

AEndLevelRequest::AEndLevelRequest()
{
    m_iShow = 0;
    m_iNext = 2;
}

AMenuBackground::AMenuBackground()
    : m_pTRB(TNULL), m_pData(TNULL)
{
    m_iType = Type_None;
    m_bShown = TFALSE;
    m_pVortex = TNULL;
    m_iShowsVortex1 = 0;
    LoadData();
}

AMenuBackground::~AMenuBackground()
{
    FreeData();
}

void AMenuBackground::Destroy()
{
    m_pVortex->Unload();
    delete m_pVortex;
}

void AMenuBackground::LoadData()
{
    TString8 strFile("data/gui/frontendmenudata.trb");
    m_pTRB = new TTRB();
    if (m_pTRB->Load(strFile.GetBuffer(), 0) != TTRB::ERROR_OK)
        return;
    m_pData = (AFrontEndMenuData *)m_pTRB->GetSymbolAddress("Main");
}

void AMenuBackground::FreeData()
{
    delete m_pTRB;
    m_pTRB = TNULL;
    m_pData = TNULL;
}

void EnterMenuState(TINT a_iId) ;
void EnterParentMenuState(TINT a_iId) ;

// Enters the state with the number a_iId.
void EnterMenuState(TINT a_iId)
{
    ABaseMenuState *pState = TNULL;
    switch (a_iId) {
    case MENU_Main:
        pState = new (g_apPoolBlocks[0]) AMainMenuState();
        break;
    case MENU_Options:
        pState = new (g_apPoolBlocks[0]) AOptionsMenuState();
        break;
    case MENU_Extras:
        pState = new (g_apPoolBlocks[0]) AExtrasMenuState();
        break;
    case MENU_Credits:
        pState = new (g_apPoolBlocks[0]) ACreditsMenuState();
        break;
    case MENU_Pause:
        pState = new (g_apPoolBlocks[0]) AInGamePauseState();
        break;
    case MENU_LoadGame:
    case MENU_PauseLoadGame:
        pState = new (g_apPoolBlocks[0]) ALoadGameMenuState();
        break;
    case MENU_EnableAutosave:
        pState = new (g_apPoolBlocks[0]) AInGameEnableAutosaveState();
        break;
    case MENU_DisableAutosave:
        pState = new (g_apPoolBlocks[0]) AInGameDisableAutosaveState();
        break;
    case MENU_CheckAutosave:
        pState = new (g_apPoolBlocks[0]) ACheckAutosaveMenuState();
        break;
    case MENU_Quit:
        pState = new (g_apPoolBlocks[0]) AInGameQuitState();
        break;
    case MENU_Leave:
        pState = new (g_apPoolBlocks[0]) AInGameLeaveState();
        break;
    case MENU_ReturnToBaseCamp:
        pState = new (g_apPoolBlocks[0]) AReturnToBaseCampState();
        break;
    case MENU_PauseAudio:
    case MENU_AudioSettings:
        pState = new (g_apPoolBlocks[0]) AAudioSettingsMenuState();
        break;
    case MENU_ControllerHelp:
        pState = new (g_apPoolBlocks[0]) AControllerHelpMenuState();
        break;
    case MENU_Art:
        pState = new (g_apPoolBlocks[0]) AArtMenuState();
        break;
    case MENU_Video:
        pState = new (g_apPoolBlocks[0]) AVideoMenuState();
        break;
    case MENU_CheatsEntry:
        pState = new (g_apPoolBlocks[0]) ACheatsEntryMenuState();
        break;
    case MENU_Cheats:
    case MENU_PauseCheats:
        pState = new (g_apPoolBlocks[0]) ACheatsMenuState();
        break;
    case MENU_Artist:
        pState = new (g_apPoolBlocks[0]) AArtistMenuState();
        break;
    case MENU_TestLevelSelect:
        pState = new (g_apPoolBlocks[0]) ATestLevelSelectState();
        break;
    case MENU_PauseAct1:
    case MENU_Act1:
        pState = new (g_apPoolBlocks[0]) AAct1MenuState();
        break;
    case MENU_PauseAct2:
    case MENU_Act2:
        pState = new (g_apPoolBlocks[0]) AAct2MenuState();
        break;
    case MENU_PauseAct3:
    case MENU_Act3:
        pState = new (g_apPoolBlocks[0]) AAct3MenuState();
        break;
    case MENU_PauseBonus1:
    case MENU_Bonus1:
        pState = new (g_apPoolBlocks[0]) ABonus1MenuState();
        break;
    case MENU_PauseBonus2:
    case MENU_Bonus2:
        pState = new (g_apPoolBlocks[0]) ABonus2MenuState();
        break;
    case MENU_Debug:
        pState = new (g_apPoolBlocks[0]) ADebugMenuState();
        break;
    case MENU_NewGame:
        pState = new (g_apPoolBlocks[0]) ANewGameMenuState();
        break;
    case MENU_PreNewGame:
        pState = new (g_apPoolBlocks[0]) APreNewGameMenuState();
        break;
    case MENU_ConfirmCreateSaveGame:
        pState = new (g_apPoolBlocks[0]) AConfirmCreateSaveGameMenuState();
        break;
    case MENU_ChangedMemCard:
        pState = new (g_apPoolBlocks[0]) AChangedMemCardConfirmSaveMenuState();
        break;
    case MENU_ConfirmSaveGame:
        pState = new (g_apPoolBlocks[0]) AConfirmSaveGameMenuState();
        break;
    case MENU_NewGameRestart:
        pState = new (g_apPoolBlocks[0]) ANewGameRestartMenuState();
        break;
    case MENU_CreateSaveGame:
        pState = new (g_apPoolBlocks[0]) ACreateSaveGameMenuState();
        break;
    case MENU_NewGameSave:
        pState = new (g_apPoolBlocks[0]) ANewGameSaveMenuState();
        break;
    case MENU_FailedAutosave:
        pState = new (g_apPoolBlocks[0]) AFailedAutosaveMenuState();
        break;
    case MENU_PreLoadGame:
        pState = new (g_apPoolBlocks[0]) APreLoadGameMenuState();
        break;
    case MENU_NoUsedSlots:
        pState = new (g_apPoolBlocks[0]) ANoUsedSlotsMenuState();
        break;
    case MENU_ChoosePlayers:
        pState = new (g_apPoolBlocks[0]) AChoosePlayersState();
        break;
    case MENU_LoadGameChoosePlayers:
        pState = new (g_apPoolBlocks[0]) AChoosePlayersState();
        break;
    case MENU_BonusLevelObjective:
        pState = new (g_apPoolBlocks[0]) ABonusLevelObjectiveMenuState();
        break;
    }
    pState->Enter(a_iId);
}

// Enters the state that a_iId's state goes back to.
void EnterParentMenuState(TINT a_iId)
{
    TINT iParent = MENU_None;
    switch (a_iId) {
    case MENU_Main:
        iParent = MENU_Main;
        break;
    case MENU_LoadGame:
        iParent = MENU_Main;
        break;
    case MENU_Options:
        iParent = MENU_Main;
        break;
    case MENU_Extras:
        iParent = MENU_Main;
        break;
    case MENU_Credits:
        iParent = MENU_Main;
        break;
    case MENU_Pause:
        iParent = MENU_None;
        break;
    case MENU_PauseAudio:
        iParent = MENU_Pause;
        break;
    case MENU_PauseLoadGame:
        iParent = MENU_Pause;
        break;
    case MENU_EnableAutosave:
        iParent = MENU_Pause;
        break;
    case MENU_DisableAutosave:
        iParent = MENU_Pause;
        break;
    case MENU_CheckAutosave:
        iParent = MENU_Pause;
        break;
    case MENU_Quit:
        iParent = MENU_Pause;
        break;
    case MENU_Leave:
        iParent = MENU_Pause;
        break;
    case MENU_ReturnToBaseCamp:
        iParent = MENU_Pause;
        break;
    case MENU_AudioSettings:
        iParent = MENU_Options;
        break;
    case MENU_ControllerHelp:
        iParent = MENU_Options;
        break;
    case MENU_Art:
        break;
    case MENU_Video:
        iParent = MENU_Extras;
        break;
    case MENU_CutSceneBrowser:
        break;
    case MENU_Cheats:
        iParent = MENU_Extras;
        break;
    case MENU_CheatsEntry:
        iParent = MENU_Cheats;
        break;
    case MENU_PauseCheats:
        iParent = MENU_Pause;
        break;
    case MENU_PauseAct1:
        iParent = MENU_PauseCheats;
        break;
    case MENU_PauseAct2:
        iParent = MENU_PauseCheats;
        break;
    case MENU_PauseAct3:
        iParent = MENU_PauseCheats;
        break;
    case MENU_PauseBonus1:
        iParent = MENU_PauseCheats;
        break;
    case MENU_PauseBonus2:
        iParent = MENU_PauseCheats;
        break;
    case MENU_Artist:
        iParent = MENU_Debug;
        break;
    case MENU_TestLevelSelect:
        iParent = MENU_Debug;
        break;
    case MENU_Unused30:
        iParent = MENU_Debug;
        break;
    case MENU_Act1:
        iParent = MENU_Artist;
        break;
    case MENU_Act2:
        iParent = MENU_Artist;
        break;
    case MENU_Act3:
        iParent = MENU_Artist;
        break;
    case MENU_Bonus1:
        iParent = MENU_Artist;
        break;
    case MENU_Bonus2:
        iParent = MENU_Artist;
        break;
    case MENU_NewGame:
        iParent = MENU_Main;
        break;
    case MENU_PreNewGame:
        iParent = MENU_Main;
        break;
    case MENU_ConfirmCreateSaveGame:
        iParent = MENU_Main;
        break;
    case MENU_ChangedMemCard:
        iParent = MENU_Main;
        break;
    case MENU_ConfirmSaveGame:
        iParent = MENU_Main;
        break;
    case MENU_CreateSaveGame:
        iParent = MENU_Main;
        break;
    case MENU_NewGameSave:
        iParent = MENU_Main;
        break;
    case MENU_NewGameRestart:
        iParent = MENU_Main;
        break;
    case MENU_FailedAutosave:
        iParent = MENU_Pause;
        break;
    case MENU_PreLoadGame:
        iParent = MENU_Main;
        break;
    case MENU_Unused41:
        iParent = MENU_Extras;
        break;
    case MENU_Unused42:
        iParent = MENU_Extras;
        break;
    case MENU_NoUsedSlots:
        iParent = MENU_Main;
        break;
    case MENU_ChoosePlayers:
        iParent = MENU_NewGame;
        break;
    case MENU_LoadGameChoosePlayers:
        iParent = MENU_LoadGame;
        break;
    case MENU_Debug:
        iParent = MENU_Main;
        break;
    case MENU_TrophyViewer:
        iParent = MENU_None;
        break;
    case MENU_BonusLevelObjective:
        iParent = MENU_Main;
        break;
    case MENU_Unused54:
        iParent = MENU_Main;
        break;
    case MENU_Unused55:
        iParent = MENU_Main;
        break;
    case MENU_Unused56:
        iParent = MENU_Main;
        break;
    case MENU_Unused57:
        iParent = MENU_Main;
        break;
    case MENU_Unused58:
        iParent = MENU_Main;
        break;
    }
    EnterMenuState(iParent);
}

void ABaseMenuState::Enter(TINT a_iMenuID)
{
    m_iMenuID = a_iMenuID;
    AGameStateController::ms_pSingleton->PushState(this);
}

void AMenuBackground::SetEndLevel(TINT a_iShow, TINT a_iNext)
{
    m_oEndLevel.m_iShow = a_iShow;
    m_oEndLevel.m_iNext = a_iNext;
}

void AMenuBackground::SetShowEndLevel(TINT a_iShow)
{
    m_oEndLevel.m_iShow = a_iShow;
}

void AMenuBackground::ShowVortex1()
{
    m_bShown = TTRUE;
    m_iShowsVortex1 = 1;
    m_pVortex->m_bShown = 1;
}

void AMenuBackground::HideVortex1()
{
    m_bShown = TFALSE;
    m_iShowsVortex1 = 0;
    m_pVortex->m_bShown = 0;
}

void AMenuBackground::ShowVortex2()
{
    m_bShown = TTRUE;
    m_pVortex->m_bShown = 1;
}

void AMenuBackground::HideVortex2()
{
    m_bShown = TFALSE;
    m_pVortex->m_bShown = 0;
}

void AMenuBackground::ShowMovie()
{
    if (!g_pMoviePlayer->IsMoviePlaying())
        g_pMoviePlayer->PlayMovie("Test", 11, 0.0f, 0);
    m_bShown = TTRUE;
}

void AMenuBackground::HideMovie()
{
    g_pMoviePlayer->StopMovie();
    m_bShown = TFALSE;
}

void AMenuBackground::Hide()
{
    switch (m_iType) {
    case Type_Vortex1:
        HideVortex1();
        break;
    case Type_Vortex2:
        HideVortex2();
        break;
    case Type_Movie:
        HideMovie();
        break;
    }
}

void AMenuBackground::Show()
{
    switch (m_iType) {
    case Type_Vortex1:
        ShowVortex1();
        break;
    case Type_Vortex2:
        ShowVortex2();
        break;
    case Type_Movie:
        ShowMovie();
        break;
    }
}

void AMenuBackground::Create()
{
    AFrontEndMenuData *pData = m_pData;
    TFLOAT fWidth;
    TFLOAT fHeight;
    g_pGUI->GetRootElement()->GetDimensions(fWidth, fHeight);
    fWidth += 1.0f;
    fHeight += 1.0f;
    m_oBackdrop.Create(fWidth, fHeight);
    m_oBackdrop.SetColour(((TINT)(pData->m_afColour[0] * 255.0f) << 24) | ((TINT)(pData->m_afColour[1] * 255.0f) << 16) |
                       ((TINT)(pData->m_afColour[2] * 255.0f) << 8) | 0xFF);
    m_pVortex = new AMenuVortex();
    m_pVortex->Load();
}

void AMenuBackground::OnRender()
{
}

// Shows what goes behind the state with the number a_iState.
void AMenuBackground::ShowForState(TINT a_iState)
{
    TINT iType;
    switch (a_iState) {
    case MENU_Main:
    case MENU_LoadGame:
    case MENU_Options:
    case MENU_Extras:
    case MENU_Credits:
    case MENU_EndOfGame:
    case MENU_CheckAutosave:
    case MENU_AudioSettings:
    case MENU_ControllerHelp:
    case MENU_Video:
    case MENU_CutSceneBrowser:
    case MENU_Cheats:
    case MENU_CheatsEntry:
    case MENU_PauseCheats:
    case MENU_PauseAct1:
    case MENU_PauseAct2:
    case MENU_PauseAct3:
    case MENU_Artist:
    case MENU_TestLevelSelect:
    case MENU_Unused30:
    case MENU_NewGame:
    case MENU_PreNewGame:
    case MENU_ConfirmCreateSaveGame:
    case MENU_ChangedMemCard:
    case MENU_ConfirmSaveGame:
    case MENU_CreateSaveGame:
    case MENU_NewGameSave:
    case MENU_NewGameRestart:
    case MENU_FailedAutosave:
    case MENU_PreLoadGame:
    case MENU_Unused41:
    case MENU_Unused42:
    case MENU_NoUsedSlots:
    case MENU_ChoosePlayers:
    case MENU_LoadGameChoosePlayers:
    case MENU_Act1:
    case MENU_Act2:
    case MENU_Act3:
    case MENU_Bonus1:
    case MENU_Bonus2:
    case MENU_Debug:
    case MENU_TrophyViewer:
    case MENU_EndLevel:
    case MENU_SaveLoad:
    case MENU_Unused61:
    case MENU_Unused62:
    case MENU_SplashScreen:
        iType = Type_Vortex1;
        break;
    case MENU_Pause:
    case MENU_PauseAudio:
    case MENU_PauseLoadGame:
    case MENU_EnableAutosave:
    case MENU_DisableAutosave:
    case MENU_Quit:
    case MENU_Leave:
    case MENU_ReturnToBaseCamp:
    case MENU_BonusLevelObjective:
    case MENU_Unused54:
    case MENU_Unused55:
    case MENU_Confirm:
    case MENU_Loading:
    case MENU_AutosaveWait:
        iType = Type_Vortex2;
        break;
    default:
        iType = Type_None;
        break;
    }
    SetType(iType);
}

void AMenuBackground::SetType(TINT a_iType)
{
    if (m_iType != a_iType || !m_bShown) {
        Hide();
        m_iType = a_iType;
        Show();
    }
}

void AMenuBackground::Update(TFLOAT a_fDeltaTime)
{
    if (m_pVortex != TNULL)
        m_pVortex->Update(a_fDeltaTime);
}
