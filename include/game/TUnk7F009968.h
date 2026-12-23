#ifndef GAME_TUNK7F009968_H
#define GAME_TUNK7F009968_H

#include "toshi/Defines.h"

class TInputDevice;

// A list of one input device's buttons (0x10 bytes).
class TUnk7F009968 {
public:
    struct Entry {
        TINT m_iDoodad;
        TINT m_iState;
    };

    TUnk7F009968();
    TUnk7F009968(TINT a_iCapacity, TInputDevice *a_pDevice);
    ~TUnk7F009968();

    // Adds a button.
    void Unk7F009A88(TINT a_iDoodad);
    // Whether that button has just been pressed.
    TBOOL Unk7F009C40(TINT a_iDoodad) __asm__("fn_7F009C40");
    // Reads the device and sets the state of each button (1 just pressed, 2
    // held, 3 just released).
    void Update() __asm__("fn_7F009AA4");
    // Whether that button is held.
    TBOOL Unk7F009C90(TINT a_iDoodad) __asm__("fn_7F009C90");
    // Whether that button has just been released.
    TBOOL Unk7F009CE0(TINT a_iDoodad) __asm__("fn_7F009CE0");

    Entry *m_pEntries;       // 0x0
    TINT m_iCount;           // 0x4
    TINT m_iCapacity;        // 0x8
    TInputDevice *m_pDevice; // 0xC
};

#endif
