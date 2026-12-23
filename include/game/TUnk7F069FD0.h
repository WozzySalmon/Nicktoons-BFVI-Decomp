#ifndef GAME_TUNK7F069FD0_H
#define GAME_TUNK7F069FD0_H

#include "toshi/T2Vector.h"

class TUnk7F18BD34;

// An animation of up to ten GUI elements (0x34 bytes). Code in
// game/Unk7F069FD0.cpp.
class TUnk7F069FD0 {
public:
    TUnk7F069FD0(TUnk7F18BD34 *a_pElement);
    virtual ~TUnk7F069FD0();
    virtual void SetPlaying(TBOOL a_bPlaying) { m_bPlaying = a_bPlaying; }
    virtual void Update(TFLOAT a_fDeltaTime) {}
    virtual void Reset() {}

    // Adds an element unless it has it.
    void AddElement(TUnk7F18BD34 *a_pElement);
    TUnk7F18BD34 *GetElement(TINT a_iIndex);
    void RemoveElement(TUnk7F18BD34 *a_pElement);
    TBOOL IsPlaying() const TSTRIPPED;

    T2Vector<TUnk7F18BD34 *, 10> m_oElements; // 0x0
    TBOOL m_bPlaying;                         // 0x2C
};

inline TBOOL TUnk7F069FD0::IsPlaying() const { return m_bPlaying; }

#endif
