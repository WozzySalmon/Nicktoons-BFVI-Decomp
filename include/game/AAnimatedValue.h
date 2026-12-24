#ifndef GAME_AANIMATEDVALUE_H
#define GAME_AANIMATEDVALUE_H

#include "game/AAnimatedValueSettings.h"

// A value that swings between two others (0x44 bytes). Code in
// game/AAnimatedValue.cpp.
class AAnimatedValue {
public:
    AAnimatedValue();
    virtual ~AAnimatedValue();

    void Init(const AAnimatedValueSettings &a_rcSettings);
    // How far into its swing it is when it has this value (from 0 to 1).
    TFLOAT GetTime(TFLOAT a_fValue);
    void SetPlaying(TBOOL a_bPlaying, TBOOL a_bReset);
    void Reset();
    void Update(TFLOAT a_fDeltaTime);
    TFLOAT GetValue();
    TBOOL IsFinished() const TSTRIPPED;
    void SetSettings(const AAnimatedValueSettings &a_rcSettings);

    AAnimatedValueSettings m_oSettings; // 0x0
    TFLOAT m_fValue;     // 0x20: from 0 to 1
    TFLOAT m_fRange;     // 0x24
    TFLOAT m_fFrequency; // 0x28
    TFLOAT m_fStartTime; // 0x2C
    TFLOAT m_fTime;      // 0x30
    TFLOAT m_fEndTime;   // 0x34
    TBOOL m_bPlaying;    // 0x38
    TBOOL m_bFinished;   // 0x3C
};

inline TBOOL AAnimatedValue::IsFinished() const { return m_bFinished; }

#endif
