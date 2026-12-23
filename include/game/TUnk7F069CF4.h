#ifndef GAME_TUNK7F069CF4_H
#define GAME_TUNK7F069CF4_H

#include "game/TUnk7F0677D4.h"
#include "game/TUnk7F069FD0.h"

// An animation that changes the colour of GUI elements (0x80 bytes). Code in
// game/Unk7F069CF4.cpp.
class TUnk7F069CF4 : public TUnk7F069FD0 {
public:
    TUnk7F069CF4();
    virtual ~TUnk7F069CF4();
    virtual void SetPlaying(TBOOL a_bPlaying);
    virtual void Update(TFLOAT a_fDeltaTime);
    virtual void Reset();

    void Start(TUnk7F18BD34 *a_pElement, TUINT32 a_uiFrom, TUINT32 a_uiTo, TFLOAT a_fTime);
    void SetColours(TUINT32 a_uiFrom, TUINT32 a_uiTo, TFLOAT a_fTime);

    TUINT32 m_uiFrom;      // 0x34
    TUINT32 m_uiTo;        // 0x38
    TUnk7F0677D4 m_oValue; // 0x3C: how far the colour is from the first one
};

#endif
