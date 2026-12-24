#ifndef GAME_POOLBLOCKS_H
#define GAME_POOLBLOCKS_H

#include "toshi/TMemory.h"

// The memory blocks the game makes its states from (defined in
// game/MemoryPools.cpp). It has to be an array: the compiler then keeps a read
// of an entry after the store before it, as AEndLevelSaveState::OnRemoval does.
extern TMemory::MemBlock *g_apPoolBlocks[2] __asm__("lbl_801361A0");

#endif
