// The game's start.
#include <new>
#include "toshi/TTextureNames.h"
#include "game/AApplication.h"
#include "game/AAppInitState.h"
#include "game/AAssetStreaming.h"
#include "game/ARenderer.h"
#include "game/ATextureLibraryManager.h"
#include "game/ADiscErrorScreen.h"
#include "game/A2GUIRenderer.h"
#include "game/AInputManager2.h"
#include "game/ACameraManager.h"
#include "game/AGUIManager.h"
#include "toshi/T2GUI.h"
#include "toshi/TResetMonitor.h"
#include "game/AGameStateController.h"
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TDebug.h"
#include "toshi/TMemory.h"
#include "toshi/TObject.h"

extern T2MemoryAllocator g_aPoolAllocators[2];
extern T2Allocator *(*g_cbString16Allocator)();
extern T2Allocator *(*g_cbString8Allocator)();

void CreatePool(TINT a_iPool);
void ExitApplication() __asm__("ExitApplication__Fv"); // exits
void Unk7F18D37C() __asm__("fn_7F18D37C");
// The picture of the health warning, and its text.
void CreateHealthPicture();
void ShowHealthScreen();

// The allocator of the strings.
T2Allocator *GetStringAllocator()
{
    return &g_aPoolAllocators[0];
}

TBOOL InitialiseClassCallback(TClass *a_pClass, void *a_pData)
{
    if (!a_pClass->IsInitialized())
        a_pClass->Initialize();
    return TTRUE;
}

TBOOL AApplication::OnCreate(TINT argc, TCHAR **argv)
{
    new TResetMonitor(ExitApplication);
    ParseCommandLine(argc, argv);
    TDebug_FinalPrintf("Starting Nicktoons...\n");
    TResetMonitor::GetSingleton()->ExitOnReset(1);
    Unk7F004D64();
    CreatePool(0);
    g_cbString8Allocator = GetStringAllocator;
    g_cbString16Allocator = GetStringAllocator;
    TResetMonitor::GetSingleton()->ExitOnReset(1);

    m_pRenderer = new ARenderer();
    if (!m_pRenderer->CreateInterface())
        return TFALSE;
    new ADiscErrorScreen();
    TObject::ms_oClass.RecurseTree(TNULL, TNULL, InitialiseClassCallback, TNULL);
    TResetMonitor::GetSingleton()->ExitOnReset(1);
    T2GUI::CreateSingleton();
    Unk7F18D37C();
    new AAssetStreaming();
    AAssetStreaming::ms_pSingleton->m_bFlag = TFALSE;
    new ATextureLibraryManager();
    ATextureLibraryManager::ms_pSingleton->Create();
    TResetMonitor::GetSingleton()->ExitOnReset(1);
    if (!m_pRenderer->Create())
        return TFALSE;
    TResetMonitor::GetSingleton()->ExitOnReset(1);

    new AGUIManager();
    TResetMonitor::GetSingleton()->ExitOnReset(1);
    g_pGUI->SetRenderer(new A2GUIRenderer());
    TResetMonitor::GetSingleton()->ExitOnReset(1);
    CreateHealthPicture();
    TResetMonitor::GetSingleton()->ExitOnReset(1);
    ShowHealthScreen();
    TResetMonitor::GetSingleton()->ExitOnReset(1);
    ATextureLibraryManager::ms_pSingleton->m_bUnused1C = TTRUE;
    TResetMonitor::GetSingleton()->ExitOnReset(1);
    g_oTheApp.SetRenderWorld(TTRUE);
    TResetMonitor::GetSingleton()->ExitOnReset(1);
    new AInputManager2();
    TResetMonitor::GetSingleton()->ExitOnReset(1);

    m_pStates = new AGameStateController();
    m_pStates->Create();
    m_bCreated = TTRUE;
    new ACameraManager();
    AGameStateController::ms_pSingleton->PushState(new AAppInitState());
    TResetMonitor::GetSingleton()->ExitOnReset(1);
    TResetMonitor::GetSingleton()->ExitOnReset(1);
    return TApplication::OnCreate(argc, argv);
}
