// The game's start.
#include <new>
#include "game/AApplication.h"
#include "game/PoolBlocks.h"
#include "toshi/TApplication.h"
#include "toshi/TFreeList.h"
#include "toshi/TMemory.h"
#include "toshi/TObject.h"
#include "toshi/TString16.h"
#include "toshi/TString8.h"
#include "toshi/TUtil.h"

extern "C" void fn_80010A7C(); // libsn's set-up
void InitialiseGC(int a_iArgc, char **a_ppszArgv) __asm__("InitialiseGC__Fv");
void OnOutOfMemory(TMemory::MemBlock *a_pMemBlock, TUINT a_uiSize, TUINT a_uiAlignment) __asm__("OnOutOfMemory__FPQ27TMemory8MemBlockUiUi");
void DestroyPool(TINT a_iPool);
void LinkAllClasses() __asm__("LinkAllClasses__Fv"); // keeps the classes that are made by name

extern void (*lbl_801356C0)(TMemory::MemBlock *a_pMemBlock, TUINT a_uiSize, TUINT a_uiAlignment); // when no memory is left
extern T2Allocator *(*lbl_801356E4)();
extern T2Allocator *(*lbl_801356EC)();


TBOOL DeinitialiseClassCallback(TClass *a_pClass, void *a_pData);
TBOOL DeinitialiseClassCallback(TClass *a_pClass, void *a_pData)
{
    if (a_pClass->IsInitialized())
        a_pClass->Deinitialize();
    return TTRUE;
}

int GameMain(int argc, char **argv);
int GameMain(int argc, char **argv)
{
    fn_80010A7C();
    InitialiseGC(argc, argv);
    TUtil::ToshiCreate("", 0, 0);
    lbl_801356C0 = OnOutOfMemory;
    LinkAllClasses();
    if (g_oTheApp.Create("NickToons06 - (c) Blue Tongue Software", argc, argv) == TTRUE) {
        TMemory::DebugPrintHALMemInfo(TNULL);
        g_oTheApp.Execute();
    }
    TObject::ms_oClass.RecurseTree(TNULL, TNULL, DeinitialiseClassCallback, TNULL);
    TFreeList::DeinitialiseAll();
    lbl_801356EC = TString8::GetDefaultAllocatorCB;
    lbl_801356E4 = TString8::GetDefaultAllocatorCB;
    DestroyPool(0);
    TUtil::ToshiDestroy();
    return 0;
}
