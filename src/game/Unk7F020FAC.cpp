// Unit 0x7F020FAC-0x7F021144: the game's memory pools.

#include <new>
#include "toshi/TMemory.h"
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TRenderName.h"

class TUnk7F020990 {
public:
    void Unk7F020FAC() __asm__("fn_7F020FAC");
};

// The virtual-memory area that main.dol maps (address and size).
extern void *g_pVirtualMemory __asm__("lbl_80196B40");

extern TUINT g_uiVirtualMemorySize __asm__("lbl_80196B44");

// The game's memory pools ("POOL_FrequentAllocations", "POOL_VirtualMemory").
struct APoolInfo {
    const TCHAR *m_szName;
    TINT m_iParent;
    TUINT m_uiSize;
};

static const APoolInfo s_aPools[2] = {
    { "POOL_FrequentAllocations", 0, 0x40000 },
    { "POOL_VirtualMemory", 1, 0 },
};

struct SPoolInit {
    TUINT8 m_aUnk00[8];
    TINT m_iValue; // 0x8
    SPoolInit() : m_iValue(0) {}
};

SPoolInit g_oPoolInit __asm__("lbl_800ADA3C");

TMemory::MemBlock *Unk7F175EFC() __asm__("fn_7F175EFC");

TMemory::MemBlock *g_apPoolBlocks[2] __asm__("lbl_801361A0") = { Unk7F175EFC(), Unk7F175EFC() };

T2MemoryAllocator g_aPoolAllocators[2] __asm__("lbl_800ADA48");

void TUnk7F020990::Unk7F020FAC() {}

void CreatePool(TINT a_iPool)
{
    TMemory::MemBlock *pParent = TNULL;
    if (s_aPools[a_iPool].m_iParent != a_iPool)
        pParent = g_apPoolBlocks[s_aPools[a_iPool].m_iParent];

    TMemory::MemBlock *pBlock =
        TMemory::GetSingleton()->CreateMemBlock(s_aPools[a_iPool].m_uiSize, s_aPools[a_iPool].m_szName, pParent, 0);
    g_apPoolBlocks[a_iPool] = pBlock;
    T2MemoryAllocator *pAllocator = &g_aPoolAllocators[a_iPool];
    pAllocator->m_pMemBlock = pBlock;
}

void DestroyPool(TINT a_iPool)
{
    TMemory::GetSingleton()->DestroyMemBlock(g_apPoolBlocks[a_iPool]);
    g_apPoolBlocks[a_iPool] = Unk7F175EFC();
    T2MemoryAllocator *pAllocator = &g_aPoolAllocators[a_iPool];
    pAllocator->m_pMemBlock = TNULL;
}
