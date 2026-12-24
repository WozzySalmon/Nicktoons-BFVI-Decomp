#ifndef GAME_TUNK7F0705DC_H
#define GAME_TUNK7F0705DC_H

#include "game/TUnk7F0677D4.h"
#include "game/TUnk7F069FD0.h"

// An animation that turns GUI elements round (0x88 bytes). Code in
// game/Unk7F0705DC.cpp.
class TUnk7F0705DC : public TUnk7F069FD0 {
public:
    TUnk7F0705DC();
    virtual ~TUnk7F0705DC();
    virtual void SetPlaying(TBOOL a_bPlaying);
    virtual void Update(TFLOAT a_fDeltaTime);
    virtual void Reset();
    // Starts with these settings, for one more element (or TNULL).
    virtual void Start(const TUnk7F0676F4 &a_rcSettings, T2GUIElement *a_pElement, TBOOL a_bForwards, TFLOAT a_fUnk80);

    void Init();
    static void GetDefaults(TUnk7F0676F4 &a_rSettings, TBOOL &a_rbForwards, TFLOAT &a_rfUnk80);

    TUnk7F0677D4 m_oValue;  // 0x34: in turns
    TBOOL m_bForwards;      // 0x78
    TBOOL m_bRemoveScale;   // 0x7C: makes the element's transform new each time
    TFLOAT m_fUnk80;        // 0x80
    TFLOAT m_fUnk84;        // 0x84
};

#endif
