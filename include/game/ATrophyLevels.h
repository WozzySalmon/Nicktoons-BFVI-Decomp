#ifndef GAME_ATROPHYLEVELS_H
#define GAME_ATROPHYLEVELS_H

#include "game/AInputHelper.h"
#include "game/AGUIText.h"
#include "toshi/T2GUIRectangle.h"
#include "toshi/T2GUITextBox.h"

// The levels in the trophy viewer (0x818 bytes): their pictures in three rows,
// and what is found in the selected one. Code in game/ATrophyLevels.cpp.
class ATrophyLevels : public T2GUIElement {
public:
    enum {
        NUM_ROWS = 3,
        NUM_FINDS = 12
    };

    struct Level {
        T2GUIRectangle m_oPicture; // 0x0
        T2GUIRectangle m_oFrame;   // 0x78
        const TCHAR *m_szLevel;  // 0xF0
        TINT m_iName;            // 0xF4
        TFLOAT m_fWidth;         // 0xF8: of the picture
        TFLOAT m_fHeight;        // 0xFC
        TFLOAT m_fFrameWidth;    // 0x100
        TFLOAT m_fFrameHeight;   // 0x104
    };

    struct Row {
        Level *m_pLevels;  // 0x0
        TINT m_iNumLevels; // 0x4
    };

    ATrophyLevels(TFLOAT a_fWidth, TFLOAT a_fHeight, TBOOL *a_pbCanPlay);
    virtual ~ATrophyLevels();
    virtual void Tick(TFLOAT a_fDeltaTime);

    void Create();
    void RemoveAll();
    void UpdateInput(TFLOAT a_fDeltaTime);
    void PlayMoveSound();
    Level *GetSelected();
    void SelectLevel(TINT a_iColumn, TINT a_iRow);

    Row *m_pRows;                            // 0x54
    TINT m_iColumn;                          // 0x58
    TINT m_iRow;                             // 0x5C
    TFLOAT m_fTime;                          // 0x60: the angle of the selected one's pulse
    T2GUITextBox m_oName;                    // 0x64
    AInputHelper m_oInput;                   // 0xE0
    T2GUIRectangle m_aFinds[NUM_FINDS];         // 0x100
    TBOOL *m_pbCanPlay;                      // 0x6A0: whether the selected level is done
    AGUIText m_oText;                    // 0x6A4
};

#endif
