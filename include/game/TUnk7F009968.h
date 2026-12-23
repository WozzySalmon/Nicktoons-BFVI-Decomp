#ifndef GAME_TUNK7F009968_H
#define GAME_TUNK7F009968_H

#include "toshi/Defines.h"

class TInputDevice;

// A list of one input device's buttons (0x10 bytes).
class TUnk7F009968 {
public:
    // Of a button.
    enum STATE {
        STATE_Up,
        STATE_Pressed, // since the last Update
        STATE_Held,
        STATE_Released // since the last Update
    };

    struct Entry {
        TINT m_iDoodad;
        TINT m_iState;
    };

    TUnk7F009968();
    TUnk7F009968(TINT a_iCapacity, TInputDevice *a_pDevice);
    ~TUnk7F009968();

    // The same as the constructor.
    void Create(TINT a_iCapacity, TInputDevice *a_pDevice);
    // Adds a button.
    void Unk7F009A88(TINT a_iDoodad);
    // Whether that button has just been pressed.
    TBOOL Unk7F009C40(TINT a_iDoodad);
    // Reads the device and sets the state of each button.
    void Update();
    // Whether that button is held.
    TBOOL Unk7F009C90(TINT a_iDoodad);
    // Whether that button has just been released.
    TBOOL Unk7F009CE0(TINT a_iDoodad);

    Entry *m_pEntries;       // 0x0
    TINT m_iCount;           // 0x4
    TINT m_iCapacity;        // 0x8
    TInputDevice *m_pDevice; // 0xC
};

#endif
