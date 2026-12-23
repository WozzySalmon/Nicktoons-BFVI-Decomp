#ifndef GAME_TUNK7F06F378_H
#define GAME_TUNK7F06F378_H

#include "game/TUnk7F0677D4.h"
#include "game/TUnk7F069FD0.h"

// An animation that fades GUI elements (0x78 bytes). Code in
// game/Unk7F06F378.cpp.
class TUnk7F06F378 : public TUnk7F069FD0 {
public:
    TUnk7F06F378();
    virtual ~TUnk7F06F378();
    virtual void SetPlaying(TBOOL a_bPlaying);
    virtual void Update(TFLOAT a_fDeltaTime);
    virtual void Reset();
    // Starts with these settings, for one more element (or TNULL).
    virtual void Start(const TUnk7F0676F4 &a_rcSettings, TUnk7F18BD34 *a_pElement);

    TUnk7F0677D4 m_oValue; // 0x34
};

#endif
