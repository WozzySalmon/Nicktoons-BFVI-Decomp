#ifndef GAME_TUNK7F06CE24_H
#define GAME_TUNK7F06CE24_H

#include "game/TUnk7F008A70.h"
#include "game/TUnk7F0677D4.h"
#include "game/TUnk7F067F80.h"
#include "game/TUnk7F0703CC.h"
#include "game/TUnk7F071B74.h"
#include "game/TUnk7F07347C.h"
#include "toshi/T2Array.h"

class TUnk7F0A7C28Record;

// A save slot in a menu (0x15E8 bytes): its number, a picture of its level
// and what has been found. Code in game/Unk7F06CE24.cpp.
class TUnk7F06CE24 : public TUnk7F07347C {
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
        TUnk7F071B74 m_oText;  // 0x0
        TWCHAR m_awText[0x100]; // 0x174
    };

    TUnk7F06CE24(TINT a_iNumber, TUnk7F0A7C28Record *a_pSlot, const TWCHAR *a_wszEmpty, TBOOL a_bUnk);
    virtual ~TUnk7F06CE24();
    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void Select();
    virtual void Deselect();
    virtual void SetEnabled(TBOOL a_bEnabled);
    virtual TBOOL IsPressed();
    virtual void UpdateScale(TFLOAT a_fDeltaTime);

    void Create(TINT a_iNumber, TUnk7F0A7C28Record *a_pSlot, const TWCHAR *a_wszEmpty, TBOOL a_bUnk);
    void SetTextColour(TUINT32 a_uiColour);
    void InitAnimation();
    T2GUITextureSection *GetLevelSection(TINT a_iLevel);

    TUnk7F18BD34 m_oContent;             // 0xD8
    TUnk7F18BD34 m_oTextArea;            // 0x12C
    TUnk7F18BD34 m_oNumberArea;          // 0x180
    T2Array<Text, NUM_TEXTS> m_aTexts;   // 0x1D4
    TUnk7F0703CC m_oPicture;             // 0x1318
    TUnk7F067F80 m_oCursor;              // 0x1484
    TUnk7F0677D4 m_oScale;               // 0x1584
    TUnk7F008A70 m_oInput;               // 0x15C8
};

#endif
