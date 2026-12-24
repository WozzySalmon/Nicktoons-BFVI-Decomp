#ifndef GAME_ABREAKPOINTCOMPONENT_H
#define GAME_ABREAKPOINTCOMPONENT_H

#include "toshi/T2SList.h"

class AModelInstance;

// Calls functions at times of a model instance's animations (0xC bytes;
// OpenToshi's ABreakpointComponent). Code in game/ABreakpointComponent.cpp.
class ABreakpointComponent {
public:
    typedef void (*Callback)(TINT a_iSequence, TFLOAT a_fTime, void *a_pUserData);

    // A time in a sequence at which a function is called.
    struct Breakpoint : public T2GenericSList::Node {
        TFLOAT m_fTime;       // 0x4
        TBOOL m_bUnk8;        // 0x8: also when the animation has ended
        Callback m_fnCallback; // 0xC
        void *m_pUserData;    // 0x10
    };

    // The ones of a sequence.
    struct Sequence : public T2GenericSList::Node {
        ~Sequence() { m_oBreakpoints.Clear(); }

        T2GenericSList m_oBreakpoints; // 0x4
        TINT16 m_iSequence;            // 0x8
    };

    ABreakpointComponent(AModelInstance *a_pModel);
    virtual ~ABreakpointComponent();

    void Unk7F0250EC();

    AModelInstance *m_pModel; // 0x0
    T2SList<Sequence> m_oList; // 0x4
};

#endif
