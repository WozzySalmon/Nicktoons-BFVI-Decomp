// The game's start.
#include <new>
#include "toshi/TTextureNames.h"
#include "game/AApplication.h"
#include "game/AAppInitState.h"
#include "game/AAssetStreaming.h"
#include "game/ARenderer.h"
#include "game/ATextureLibraryManager.h"
#include "game/TUnk7F00D5F8.h"
#include "game/A2GUIRenderer.h"
#include "game/AInputManager2.h"
#include "game/ACameraManager.h"
#include "game/AGUIManager.h"
#include "game/T2GUI.h"
#include "game/TUnk80196104.h"
#include "game/AGameStateController.h"
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TDebug.h"
#include "toshi/TMemory.h"
#include "toshi/TObject.h"

extern TUnk800AEA30 g_aPoolAllocators[2] __asm__("lbl_800ADA48");
extern T2Allocator *(*lbl_801356E4)();
extern T2Allocator *(*lbl_801356EC)();

void CreatePool(TINT a_iPool);
void Unk7F004100() __asm__("fn_7F004100"); // exits
void Unk7F18D37C() __asm__("fn_7F18D37C");
// The picture of the health warning, and its text.
void Unk7F04E1B8();
void Unk7F04E200();

// The allocator of the strings.
T2Allocator *Unk7F00872C()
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
    new TUnk80196104(Unk7F004100);
    ParseCommandLine(argc, argv);
    TDebug_FinalPrintf("Starting Nicktoons...\n");
    TUnk80196104::GetSingleton()->Unk7F1794D0(1);
    Unk7F004D64();
    CreatePool(0);
    lbl_801356EC = Unk7F00872C;
    lbl_801356E4 = Unk7F00872C;
    TUnk80196104::GetSingleton()->Unk7F1794D0(1);

    m_pRenderer = new ARenderer();
    if (!m_pRenderer->CreateInterface())
        return TFALSE;
    new TUnk7F00D5F8();
    TObject::ms_oClass.RecurseTree(TNULL, TNULL, InitialiseClassCallback, TNULL);
    TUnk80196104::GetSingleton()->Unk7F1794D0(1);
    T2GUI::CreateSingleton();
    Unk7F18D37C();
    new AAssetStreaming();
    AAssetStreaming::ms_pSingleton->m_bFlag = TFALSE;
    new ATextureLibraryManager();
    ATextureLibraryManager::ms_pSingleton->Create();
    TUnk80196104::GetSingleton()->Unk7F1794D0(1);
    if (!m_pRenderer->Create())
        return TFALSE;
    TUnk80196104::GetSingleton()->Unk7F1794D0(1);

    new AGUIManager();
    TUnk80196104::GetSingleton()->Unk7F1794D0(1);
    lbl_80135760->SetRenderer(new A2GUIRenderer());
    TUnk80196104::GetSingleton()->Unk7F1794D0(1);
    Unk7F04E1B8();
    TUnk80196104::GetSingleton()->Unk7F1794D0(1);
    Unk7F04E200();
    TUnk80196104::GetSingleton()->Unk7F1794D0(1);
    ATextureLibraryManager::ms_pSingleton->m_bUnk1C = TTRUE;
    TUnk80196104::GetSingleton()->Unk7F1794D0(1);
    g_oTheApp.SetRenderWorld(TTRUE);
    TUnk80196104::GetSingleton()->Unk7F1794D0(1);
    new AInputManager2();
    TUnk80196104::GetSingleton()->Unk7F1794D0(1);

    m_pStates = new AGameStateController();
    m_pStates->Create();
    m_bCreated = TTRUE;
    new ACameraManager();
    AGameStateController::ms_pSingleton->PushState(new AAppInitState());
    TUnk80196104::GetSingleton()->Unk7F1794D0(1);
    TUnk80196104::GetSingleton()->Unk7F1794D0(1);
    return TApplication::OnCreate(argc, argv);
}
