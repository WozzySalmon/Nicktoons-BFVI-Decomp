#ifndef GAME_TUNK7F072E50_H
#define GAME_TUNK7F072E50_H

#include "toshi/Defines.h"

class AMatLibLoaderJob;
class AModel;
class AModelInstance;
class ATextureLibrary;
class TKeyframeLibrary;
class AKeyLibLoaderJob;

// The turning vortex behind the menus (0x24 bytes), kept in lbl_80135240. Code
// in game/Unk7F072E50.cpp.
class TUnk7F072E50 {
public:
    TUnk7F072E50();
    ~TUnk7F072E50();

    // Loads its files, and waits for them.
    void Load();
    void Unload();
    // Draws it, a_fDistance in front of the camera.
    void Render(TFLOAT a_fDistance);
    // Moves its textures.
    void Update(TFLOAT a_fDeltaTime);
    // Shows it in front of the world, a little transparent. Inline: with the
    // constant in it AInGameState::OnInsertion loads 0.8f where the original does.
    void ShowInFront()
    {
        m_bBehindWorld = TFALSE;
        m_fAlpha = 0.8f;
    }

    static TUnk7F072E50 *ms_pSingleton __asm__("lbl_80135240");

    AMatLibLoaderJob *m_pTexturesJob; // 0x0
    AKeyLibLoaderJob *m_pKeyframesJob;    // 0x4
    AModel *m_pModel;                 // 0x8
    AModelInstance *m_pInstance;      // 0xC
    ATextureLibrary *m_pTextures;     // 0x10
    TKeyframeLibrary *m_pKeyframes;   // 0x14
    TBOOL m_bBehindWorld;             // 0x18
    TFLOAT m_fAlpha;                  // 0x1C
    TBOOL m_bShown;                   // 0x20
};

#endif
