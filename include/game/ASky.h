#ifndef GAME_ASKY_H
#define GAME_ASKY_H

#include "game/TUnkSingletonBase.h"

class AModelInstance;

// The models of the sky: the dome and up to three with moving air.
struct ASkyModels {
    ASkyModels()
    {
        for (TINT i = 0; i < 4; i++)
            m_aszNames[i] = TNULL;
    }

    const TCHAR *m_aszNames[4]; // the dome, then the others
};

// The sky (0x1C bytes), kept in lbl_8013514C: it stays around the camera.
// Code in game/Unk7F032FE4.cpp.
class ASky : public TUnkSingletonBase<ASky> {
public:
    enum { NUM_BREEZES = 3 };

    ASky();
    ~ASky();

    // a_ppszMeshes: ASkyModels' names.
    void Create(const TCHAR *const *a_ppszMeshes, TBOOL a_bFixed);
    void Destroy() TSTRIPPED;
    void Render();

    static ASky *ms_pSingleton __asm__("lbl_8013514C");

    AModelInstance *m_pDome;                 // 0x4
    AModelInstance *m_apBreezes[NUM_BREEZES]; // 0x8
    TFLOAT m_fHeight;                        // 0x14
    TBOOL m_bFixed;                          // 0x18: always at that height, else never below it
};

#endif
