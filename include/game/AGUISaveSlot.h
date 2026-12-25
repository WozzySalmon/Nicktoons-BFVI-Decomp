#ifndef GAME_AGUISAVESLOT_H
#define GAME_AGUISAVESLOT_H

#include "game/AInputHelper.h"
#include "game/AAnimatedValue.h"
#include "game/AGUIAnimatedPicture.h"
#include "game/AGUIPicture.h"
#include "game/AGUIText.h"
#include "game/AGUIFrame.h"
#include "toshi/T2Array.h"

class ASaveSlot;

// A save slot in a menu (0x15E8 bytes): its number, a picture of its level
// and what has been found. Code in game/AGUISaveSlot.cpp.
class AGUISaveSlot : public AGUIFrame {
public:
    enum {
        TEXT_Number,
        TEXT_Level,
        TEXT_Percent,
        TEXT_Count,
        TEXT_Empty, // for an empty slot
        NUM_TEXTS
    };

    struct Text {
        AGUIText m_oText;  // 0x0
        TWCHAR m_awText[0x100]; // 0x174
    };

    AGUISaveSlot(TINT a_iNumber, ASaveSlot *a_pSlot, const TWCHAR *a_wszEmpty, TBOOL a_bNewGame);
    virtual ~AGUISaveSlot();
    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void Select();
    virtual void Deselect();
    virtual void SetEnabled(TBOOL a_bEnabled);
    virtual TBOOL IsPressed();
    virtual void UpdateScale(TFLOAT a_fDeltaTime);

    void Create(TINT a_iNumber, ASaveSlot *a_pSlot, const TWCHAR *a_wszEmpty, TBOOL a_bNewGame);
    void SetTextColour(TUINT32 a_uiColour);
    void InitAnimation();
    T2GUITextureSection *GetLevelSection(TINT a_iLevel);

    T2GUIElement m_oContent;             // 0xD8
    T2GUIElement m_oTextArea;            // 0x12C
    T2GUIElement m_oNumberArea;          // 0x180
    T2Array<Text, NUM_TEXTS> m_aTexts;   // 0x1D4
    AGUIPicture m_oPicture;             // 0x1318
    AGUIAnimatedPicture m_oCursor;              // 0x1484
    AAnimatedValue m_oScale;               // 0x1584
    AInputHelper m_oInput;               // 0x15C8
};

#endif
