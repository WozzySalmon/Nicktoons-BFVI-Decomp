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
#include "game/T2GUI.h"
#include "game/AGameStateController.h"

AMenuBackground *TSingleton<AMenuBackground>::ms_pSingleton = TNULL;

class AArtistMenuState : public ABaseMenuState {
public:
    AArtistMenuState() __asm__("__16AArtistMenuState");
};

class ATestLevelSelectState : public ABaseMenuState {
public:
    ATestLevelSelectState() __asm__("__21ATestLevelSelectState");
};

class AAct1MenuState : public ABaseMenuState {
public:
    AAct1MenuState() __asm__("__14AAct1MenuState");
};

class AAct2MenuState : public ABaseMenuState {
public:
    AAct2MenuState() __asm__("__14AAct2MenuState");
};

class AAct3MenuState : public ABaseMenuState {
public:
    AAct3MenuState() __asm__("__14AAct3MenuState");
};

class ABonus1MenuState : public ABaseMenuState {
public:
    ABonus1MenuState() __asm__("__16ABonus1MenuState");
};

class ABonus2MenuState : public ABaseMenuState {
public:
    ABonus2MenuState() __asm__("__16ABonus2MenuState");
};

class AChoosePlayersState : public ABaseMenuState {
public:
    AChoosePlayersState() __asm__("__19AChoosePlayersState");
    TUINT8 m_aUnkPad[0xc];
};

class ABonusLevelObjectiveMenuState : public ABaseMenuState {
public:
    ABonusLevelObjectiveMenuState() __asm__("__29ABonusLevelObjectiveMenuState");
    TUINT8 m_aUnkPad[0x8];
};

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
    case 0x00:
        pState = new (g_apPoolBlocks[0]) AMainMenuState();
        break;
    case 0x02:
        pState = new (g_apPoolBlocks[0]) AOptionsMenuState();
        break;
    case 0x03:
        pState = new (g_apPoolBlocks[0]) AExtrasMenuState();
        break;
    case 0x04:
        pState = new (g_apPoolBlocks[0]) ACreditsMenuState();
        break;
    case 0x06:
        pState = new (g_apPoolBlocks[0]) AInGamePauseState();
        break;
    case 0x01:
    case 0x08:
        pState = new (g_apPoolBlocks[0]) ALoadGameMenuState();
        break;
    case 0x09:
        pState = new (g_apPoolBlocks[0]) AInGameEnableAutosaveState();
        break;
    case 0x0a:
        pState = new (g_apPoolBlocks[0]) AInGameDisableAutosaveState();
        break;
    case 0x0b:
        pState = new (g_apPoolBlocks[0]) ACheckAutosaveMenuState();
        break;
    case 0x0c:
        pState = new (g_apPoolBlocks[0]) AInGameQuitState();
        break;
    case 0x0d:
        pState = new (g_apPoolBlocks[0]) AInGameLeaveState();
        break;
    case 0x0e:
        pState = new (g_apPoolBlocks[0]) AReturnToBaseCampState();
        break;
    case 0x07:
    case 0x0f:
        pState = new (g_apPoolBlocks[0]) AAudioSettingsMenuState();
        break;
    case 0x10:
        pState = new (g_apPoolBlocks[0]) AControllerHelpMenuState();
        break;
    case 0x11:
        pState = new (g_apPoolBlocks[0]) AArtMenuState();
        break;
    case 0x12:
        pState = new (g_apPoolBlocks[0]) AVideoMenuState();
        break;
    case 0x15:
        pState = new (g_apPoolBlocks[0]) ACheatsEntryMenuState();
        break;
    case 0x14:
    case 0x16:
        pState = new (g_apPoolBlocks[0]) ACheatsMenuState();
        break;
    case 0x1c:
        pState = new (g_apPoolBlocks[0]) AArtistMenuState();
        break;
    case 0x1d:
        pState = new (g_apPoolBlocks[0]) ATestLevelSelectState();
        break;
    case 0x17:
    case 0x2e:
        pState = new (g_apPoolBlocks[0]) AAct1MenuState();
        break;
    case 0x18:
    case 0x2f:
        pState = new (g_apPoolBlocks[0]) AAct2MenuState();
        break;
    case 0x19:
    case 0x30:
        pState = new (g_apPoolBlocks[0]) AAct3MenuState();
        break;
    case 0x1a:
    case 0x31:
        pState = new (g_apPoolBlocks[0]) ABonus1MenuState();
        break;
    case 0x1b:
    case 0x32:
        pState = new (g_apPoolBlocks[0]) ABonus2MenuState();
        break;
    case 0x33:
        pState = new (g_apPoolBlocks[0]) ADebugMenuState();
        break;
    case 0x1f:
        pState = new (g_apPoolBlocks[0]) ANewGameMenuState();
        break;
    case 0x20:
        pState = new (g_apPoolBlocks[0]) APreNewGameMenuState();
        break;
    case 0x21:
        pState = new (g_apPoolBlocks[0]) AConfirmCreateSaveGameMenuState();
        break;
    case 0x22:
        pState = new (g_apPoolBlocks[0]) AChangedMemCardConfirmSaveMenuState();
        break;
    case 0x23:
        pState = new (g_apPoolBlocks[0]) AConfirmSaveGameMenuState();
        break;
    case 0x26:
        pState = new (g_apPoolBlocks[0]) ANewGameRestartMenuState();
        break;
    case 0x24:
        pState = new (g_apPoolBlocks[0]) ACreateSaveGameMenuState();
        break;
    case 0x25:
        pState = new (g_apPoolBlocks[0]) ANewGameSaveMenuState();
        break;
    case 0x27:
        pState = new (g_apPoolBlocks[0]) AFailedAutosaveMenuState();
        break;
    case 0x28:
        pState = new (g_apPoolBlocks[0]) APreLoadGameMenuState();
        break;
    case 0x2b:
        pState = new (g_apPoolBlocks[0]) ANoUsedSlotsMenuState();
        break;
    case 0x2c:
        pState = new (g_apPoolBlocks[0]) AChoosePlayersState();
        break;
    case 0x2d:
        pState = new (g_apPoolBlocks[0]) AChoosePlayersState();
        break;
    case 0x35:
        pState = new (g_apPoolBlocks[0]) ABonusLevelObjectiveMenuState();
        break;
    }
    pState->Enter(a_iId);
}

// Enters the state that a_iId's state goes back to.
void EnterParentMenuState(TINT a_iId)
{
    TINT iParent = -1;
    switch (a_iId) {
    case 0:
        iParent = 0;
        break;
    case 1:
        iParent = 0;
        break;
    case 2:
        iParent = 0;
        break;
    case 3:
        iParent = 0;
        break;
    case 4:
        iParent = 0;
        break;
    case 6:
        iParent = -1;
        break;
    case 7:
        iParent = 6;
        break;
    case 8:
        iParent = 6;
        break;
    case 9:
        iParent = 6;
        break;
    case 10:
        iParent = 6;
        break;
    case 11:
        iParent = 6;
        break;
    case 12:
        iParent = 6;
        break;
    case 13:
        iParent = 6;
        break;
    case 14:
        iParent = 6;
        break;
    case 15:
        iParent = 2;
        break;
    case 16:
        iParent = 2;
        break;
    case 17:
        break;
    case 18:
        iParent = 3;
        break;
    case 19:
        break;
    case 20:
        iParent = 3;
        break;
    case 21:
        iParent = 20;
        break;
    case 22:
        iParent = 6;
        break;
    case 23:
        iParent = 22;
        break;
    case 24:
        iParent = 22;
        break;
    case 25:
        iParent = 22;
        break;
    case 26:
        iParent = 22;
        break;
    case 27:
        iParent = 22;
        break;
    case 28:
        iParent = 51;
        break;
    case 29:
        iParent = 51;
        break;
    case 30:
        iParent = 51;
        break;
    case 46:
        iParent = 28;
        break;
    case 47:
        iParent = 28;
        break;
    case 48:
        iParent = 28;
        break;
    case 49:
        iParent = 28;
        break;
    case 50:
        iParent = 28;
        break;
    case 31:
        iParent = 0;
        break;
    case 32:
        iParent = 0;
        break;
    case 33:
        iParent = 0;
        break;
    case 34:
        iParent = 0;
        break;
    case 35:
        iParent = 0;
        break;
    case 36:
        iParent = 0;
        break;
    case 37:
        iParent = 0;
        break;
    case 38:
        iParent = 0;
        break;
    case 39:
        iParent = 6;
        break;
    case 40:
        iParent = 0;
        break;
    case 41:
        iParent = 3;
        break;
    case 42:
        iParent = 3;
        break;
    case 43:
        iParent = 0;
        break;
    case 44:
        iParent = 31;
        break;
    case 45:
        iParent = 1;
        break;
    case 51:
        iParent = 0;
        break;
    case 52:
        iParent = -1;
        break;
    case 53:
        iParent = 0;
        break;
    case 54:
        iParent = 0;
        break;
    case 55:
        iParent = 0;
        break;
    case 56:
        iParent = 0;
        break;
    case 57:
        iParent = 0;
        break;
    case 58:
        iParent = 0;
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
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 11:
    case 15:
    case 16:
    case 18:
    case 19:
    case 20:
    case 21:
    case 22:
    case 23:
    case 24:
    case 25:
    case 28:
    case 29:
    case 30:
    case 31:
    case 32:
    case 33:
    case 34:
    case 35:
    case 36:
    case 37:
    case 38:
    case 39:
    case 40:
    case 41:
    case 42:
    case 43:
    case 44:
    case 45:
    case 46:
    case 47:
    case 48:
    case 49:
    case 50:
    case 51:
    case 52:
    case 59:
    case 60:
    case 61:
    case 62:
    case 64:
        iType = Type_Vortex1;
        break;
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 12:
    case 13:
    case 14:
    case 53:
    case 54:
    case 55:
    case 63:
    case 65:
    case 66:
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
