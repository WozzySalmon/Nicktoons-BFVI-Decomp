#ifndef GAME_TUNK7F032FE4_H
#define GAME_TUNK7F032FE4_H

#include "game/TUnkSingletonBase.h"

class AModelInstance;

// The models of the sky: the dome and up to three with moving air.
struct TUnk7F032FE4Meshes {
    TUnk7F032FE4Meshes()
    {
        for (TINT i = 0; i < 4; i++)
            m_aszNames[i] = TNULL;
    }

    const TCHAR *m_aszNames[4]; // the dome, then the others
};

// The sky (0x1C bytes), kept in lbl_8013514C: it stays around the camera.
// Code in game/Unk7F032FE4.cpp.
class TUnk7F032FE4 : public TUnkSingletonBase<TUnk7F032FE4> {
public:
    enum { NUM_BREEZES = 3 };

    TUnk7F032FE4();
    ~TUnk7F032FE4();

    // a_ppszMeshes: TUnk7F032FE4Meshes' names.
    void Create(const TCHAR *const *a_ppszMeshes, TBOOL a_bFixed);
    void Destroy() TSTRIPPED;
    void Render();

    static TUnk7F032FE4 *ms_pSingleton __asm__("lbl_8013514C");

    AModelInstance *m_pDome;                 // 0x4
    AModelInstance *m_apBreezes[NUM_BREEZES]; // 0x8
    TFLOAT m_fHeight;                        // 0x14
    TBOOL m_bFixed;                          // 0x18: always at that height, else never below it
};

#endif
