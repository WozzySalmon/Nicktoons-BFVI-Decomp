#ifndef GAME_TUNK7F05F168_H
#define GAME_TUNK7F05F168_H

#include "game/AInputHelper.h"
#include "game/TUnk7F0683D0.h"
#include "game/TUnk7F06F588.h"
#include "game/T2GUIRectangle.h"
#include "toshi/T2Array.h"

// A key of the cheat screen (0x458 bytes). Code in game/Unk7F05F168.cpp.
class TUnk7F05F168 : public TUnk7F0683D0 {
public:
    TUnk7F05F168();
    virtual ~TUnk7F05F168();
    virtual void Select();
    virtual void Deselect();
    virtual void SetEnabled(TBOOL a_bEnabled);
    virtual void SetKeyText(const TWCHAR *a_wszText);

    void Init();
    void UpdateSize();

    const TUnk7F07347CStyle *m_pFrameStyle; // 0x364
    T2GUIRectangle m_oOver;                   // 0x368: its picture while it is selected
    T2GUIRectangle m_oNormal;                 // 0x3E0
};

// The keys of the cheat screen, 1 to 9 (0x2830 bytes). Code in
// game/Unk7F05F168.cpp.
class TUnk7F05F4C0 : public T2GUIElement {
public:
    enum {
        NUM_ROWS = 3,
        NUM_COLUMNS = 3,
        NUM_KEYS = NUM_ROWS * NUM_COLUMNS
    };

    struct Key {
        TUnk7F05F168 m_oButton; // 0x0
        TWCHAR m_awText[2];     // 0x458
    };

    TUnk7F05F4C0();
    virtual ~TUnk7F05F4C0();
    virtual void Tick(TFLOAT a_fDeltaTime);

    void Init();
    void UpdateKeys();
    void UpdateInput(TFLOAT a_fDeltaTime);
    void UpdatePosition();
    void PlayMoveSound();
    void Reset();

    TUnk7F06F588 m_oTable;                         // 0x54
    T2Array<Key, NUM_KEYS> m_aKeys;                // 0xC8
    TINT m_iRow;                                   // 0x2804
    TINT m_iColumn;                                // 0x2808
    AInputHelper m_oInput;                         // 0x280C
    TINT m_iPressed;                               // 0x282C: the number of the key, or -1
};

#endif
