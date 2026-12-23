#ifndef GAME_ASOUNDDEBUGSTATE_H
#define GAME_ASOUNDDEBUGSTATE_H

#include "game/AGameState.h"
#include "game/TUnk7F008A70.h"
#include "game/TUnk7F18DF4C.h"

class ASoundBank;

// The sound test's list (0x4BEC bytes): the memory that is left, a row for
// each sound bank (a button loads or unloads it), the number of a sound and
// a row that plays it.
class TUnk7F013D50 : public TUnk7F18BD34 {
public:
    enum {
        ROW_MEMORY = 0,
        ROW_FIRST_BANK = 1,
        ROW_SOUND = 51,
        ROW_TEST = 52,
        NUM_ROWS = 53
    };

    // A row with its text's buffer (0x16C bytes).
    struct Row {
        TUnk7F18DF4C m_oText;    // 0x0
        TWCHAR m_wszBuffer[120]; // 0x7C
    };

    TUnk7F013D50() __asm__("fn_7F013D50");
    virtual ~TUnk7F013D50();
    virtual void Tick(TFLOAT a_fDeltaTime) __asm__("fn_7F0140A4");

    void Unk7F013EA4() __asm__("fn_7F013EA4");
    // Colours the rows: the selected one is green.
    void UpdateColours() __asm__("fn_7F01436C");
    void HandleInput(TFLOAT a_fDeltaTime) __asm__("fn_7F0143B0");
    void LoadBank(ASoundBank *a_pBank) __asm__("fn_7F014630");
    // Changes a_riValue while left or right is held, faster and faster.
    void ChangeValue(TINT &a_riValue, TFLOAT a_fDeltaTime) __asm__("fn_7F014698");
    // Whether it is time for the next step.
    TBOOL IsStepDue(TFLOAT a_fDeltaTime) __asm__("fn_7F0147C8");
    TINT GetOldMask() const TSTRIPPED;

    Row m_aRows[NUM_ROWS];   // 0x54
    TINT m_iSelected;        // 0x4BB0
    TINT m_iSound;           // 0x4BB4
    TBOOL m_bPlaying;        // 0x4BB8
    TINT m_iVoice;           // 0x4BBC
    TINT m_iOldMask;         // 0x4BC0
    TUnk7F008A70 m_oButtons; // 0x4BC4
    TFLOAT m_fHeldTime;      // 0x4BE4: how long left or right is held
    TFLOAT m_fStepTime;      // 0x4BE8: the time since the last step
};

inline TINT TUnk7F013D50::GetOldMask() const { return m_iOldMask; }

// The sound test (0x4C3C bytes).
class ASoundDebugState : public AGameState {
    TDECLARE_CLASS();

public:
    ASoundDebugState() __asm__("fn_7F014870");
    virtual ~ASoundDebugState();
    virtual TBOOL Unk7F045AFC() { return TTRUE; }
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual void OnInsertion();
    virtual void OnRemoval();
    virtual void OnActivate();

    TUnk7F013D50 m_oList;    // 0x2C
    TUnk7F008A70 m_oButtons; // 0x4C18
    TINT m_iOldMask;         // 0x4C38
};

#endif
