#ifndef GAME_AUVANIMATION_H
#define GAME_AUVANIMATION_H

#include "toshi/Defines.h"

struct TMaterialTableEntry;

// The moving texture coordinates of a material (OpenToshi's AUVAnimation,
// 0x14 bytes): they scroll, swing or go through the pictures of a sprite
// sheet. Code in game/AUVAnimation.cpp.
class AUVAnimation {
public:
    enum TYPE {
        TYPE_UVOFFSET = 0,
        TYPE_SPRITE = 1,
        TYPE_NONE = 2, // not updated
        TYPE_UNSET = 3
    };

    AUVAnimation();

    void SetupOffset();
    // Goes through the pictures in order, or at random.
    void SetupSprite(TBOOL a_bRandom);
    void SetupNone();

    // Moves it on by a_fDeltaTime (once a frame) and gives the offset.
    void Update(const TMaterialTableEntry &a_rcEntry, TFLOAT &a_rfU, TFLOAT &a_rfV, TUINT a_uiFrame, TFLOAT a_fDeltaTime);

    TINT GetType() const { return m_eType; }

private:
    void UpdateUVOffset(const TMaterialTableEntry &a_rcEntry, TFLOAT &a_rfU, TFLOAT &a_rfV, TUINT a_uiFrame, TFLOAT a_fDeltaTime);
    void UpdateSprite(const TMaterialTableEntry &a_rcEntry, TFLOAT &a_rfU, TFLOAT &a_rfV, TUINT a_uiFrame, TFLOAT a_fDeltaTime);

    // The functions of a coordinate; the time is kept in a_rfTime.
    TFLOAT Sawtooth(TFLOAT &a_rfTime, TFLOAT a_fDeltaTime);
    TFLOAT Sine(TFLOAT &a_rfTime, TFLOAT a_fPeriod, TFLOAT a_fAmplitude, TFLOAT a_fDeltaTime);
    TFLOAT Triangle(TFLOAT &a_rfTime, TFLOAT a_fPeriod, TFLOAT a_fAmplitude, TFLOAT a_fDeltaTime);
    TFLOAT Square(TFLOAT &a_rfTime, TFLOAT a_fPeriod, TFLOAT a_fAmplitude, TFLOAT a_fDeltaTime);

    union {
        TFLOAT m_fUOffset; // 0x0
        TBOOL m_bRandom;   // 0x0: TYPE_SPRITE
    };
    union {
        TFLOAT m_fVOffset;    // 0x4
        TFLOAT m_fSpriteTime; // 0x4: TYPE_SPRITE
    };
    TINT m_iSpriteFrame; // 0x8
    TINT m_eType;        // 0xC
    TUINT m_uiLastFrame; // 0x10: the frame of the last update
};

#endif
