#ifndef GAME_TUNK7F0C73AC_H
#define GAME_TUNK7F0C73AC_H

#include "game/ABaseEntity.h"
#include "game/AMainThreadJob.h"
#include "game/AEntityParams.h"
#include "toshi/TTRB.h"

// Loads a level's LevelData.trb and makes its entities, a few each frame
// (0x18 bytes). Code in game/Unk7F0C73AC.cpp.
class TUnk7F0C73AC {
public:
    TUnk7F0C73AC(const TCHAR *a_szPath);
    ~TUnk7F0C73AC();

    // TFALSE once everything is made.
    TBOOL Update(TFLOAT a_fDeltaTime) __asm__("fn_7F0C74CC");

    enum {
        STATE_Loading,
        STATE_Creating,
        STATE_Finishing
    };

    // What the file has.
    struct Data {
        AEntityParams *m_pEntities;
        TINT m_iNumEntities;
    };

    ATRBLoaderJob *m_pUnk00; // 0x0: the loading of the file
    TTRB *m_pTRB04;         // 0x4
    TINT m_eState;          // 0x8
    Data *m_pData;          // 0xC
    TINT m_iNumCreated;     // 0x10
    T2DList<ABaseEntity>::Iterator m_itEntity; // 0x14
};

#endif
