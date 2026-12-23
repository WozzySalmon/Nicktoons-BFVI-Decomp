// The game's start.
#include <new>
#include "game/PoolBlocks.h"
#include "toshi/TApplication.h"
#include "toshi/TFreeList.h"
#include "toshi/TMemory.h"
#include "toshi/TObject.h"
#include "toshi/TString16.h"
#include "toshi/TString8.h"
#include "toshi/TUtil.h"

extern "C" void fn_80010A7C(); // libsn's set-up
void fn_7F179370(int a_iArgc, char **a_ppszArgv) __asm__("fn_7F179370");
void fn_7F021144(TMemory::MemBlock *a_pMemBlock, TUINT a_uiSize, TUINT a_uiAlignment) __asm__("fn_7F021144");
void DestroyPool(TINT a_iPool);
void fn_7F00DAF8() __asm__("fn_7F00DAF8"); // keeps the classes that are made by name

extern void (*lbl_801356C0)(TMemory::MemBlock *a_pMemBlock, TUINT a_uiSize, TUINT a_uiAlignment); // when no memory is left
extern T2Allocator *(*lbl_801356E4)();
extern T2Allocator *(*lbl_801356EC)();

extern TApplication lbl_800AD55C __asm__("lbl_800AD55C"); // the game's application

TBOOL fn_7F00FCE8(TClass *a_pClass, void *a_pData) __asm__("fn_7F00FCE8");
TBOOL fn_7F00FCE8(TClass *a_pClass, void *a_pData)
{
    if (a_pClass->IsInitialized())
        a_pClass->Deinitialize();
    return TTRUE;
}

int fn_7F00FD28(int argc, char **argv) __asm__("fn_7F00FD28");
int fn_7F00FD28(int argc, char **argv)
{
    fn_80010A7C();
    fn_7F179370(argc, argv);
    TUtil::ToshiCreate("", 0, 0);
    lbl_801356C0 = fn_7F021144;
    fn_7F00DAF8();
    if (lbl_800AD55C.Create("NickToons06 - (c) Blue Tongue Software", argc, argv) == TTRUE) {
        TMemory::DebugPrintHALMemInfo(TNULL);
        lbl_800AD55C.Execute();
    }
    TObject::ms_oClass.RecurseTree(TNULL, TNULL, fn_7F00FCE8, TNULL);
    TFreeList::DeinitialiseAll();
    lbl_801356EC = TString8::GetDefaultAllocatorCB;
    lbl_801356E4 = TString8::GetDefaultAllocatorCB;
    DestroyPool(0);
    TUtil::ToshiDestroy();
    return 0;
}
