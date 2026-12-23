#ifndef GAME_TUNK7F027CFC_H
#define GAME_TUNK7F027CFC_H

#include "toshi/Defines.h"

class AModelInstance;

struct TUnk7F027C74Record {
    TINT m_iUnk00;
    TINT m_iUnk04;
    TINT m_iUnk08;
    const TCHAR *m_szUnk0C;
};

class TUnk7F027C74Table {
public:
    TINT m_iCount;                    // 0x0
    TUnk7F027C74Record *m_pRecords;   // 0x4
};

struct TUnk7F027CFCEntry {
    TINT m_iUnk00;
    TINT m_iUnk04;
    TINT m_iUnk08;
};

struct TUnk7F027CFCArray {
    TINT m_iCount;
    TUnk7F027CFCEntry m_aEntries[5];

    TINT Unk7F0283A0() __asm__("fn_7F0283A0");
};

// What plays a model's sounds (OpenToshi's ASoundBreakpointComponent). Code in
// game/Unk7F0278BC.cpp.
class TUnk7F027CFC {
public:
    TUnk7F027CFC(AModelInstance *a_pModel) __asm__("fn_7F0278BC");

    void Unk7F027CFC() __asm__("fn_7F027CFC");
    TBOOL Unk7F0282F4(TINT a_iUnk) __asm__("fn_7F0282F4");
    void Unk7F027C74() __asm__("fn_7F027C74");

    AModelInstance *m_pModel;          // 0x0
    TINT m_iSurface;                   // 0x4: the kind of ground it is on, for the footsteps
    TUINT8 m_aUnk08[0x4];              // 0x8
    TUnk7F027C74Table *m_pUnk0C;       // 0xC
    TUnk7F027CFCArray m_oArray;        // 0x10
    virtual ~TUnk7F027CFC();           // vtable at 0x50
};

#endif
