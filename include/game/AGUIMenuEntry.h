#ifndef GAME_AGUIMENUENTRY_H
#define GAME_AGUIMENUENTRY_H

#include "game/AInputHelper.h"
#include "game/AAnimatedValue.h"
#include "game/AGUIUnderline.h"
#include "game/AGUIToggle.h"
#include "game/AGUIValueList.h"
#include "game/AGUISlider.h"
#include "game/AGUIText.h"
#include "game/AGUIFrame.h"

// An entry of a menu with a label on the left and something on the right
// (0x4B8 bytes). Code in game/AGUIMenuEntry.cpp.
class AGUIMenuEntry : public AGUIFrame {
public:
    AGUIMenuEntry(const TWCHAR *a_wszLabel, const AGUIMenuEntryStyle *a_pStyle);
    virtual ~AGUIMenuEntry();
    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void SetStyle(const AGUIFrameStyle *a_pStyle);
    virtual void Select();
    virtual void Deselect();
    virtual void SetEnabled(TBOOL a_bEnabled);
    virtual TBOOL IsPressed();
    virtual void UpdateSize();
    // What is on the right.
    virtual T2GUIElement *GetValueElement() { return TNULL; }
    virtual void UpdateScale(TFLOAT a_fDeltaTime);

    void Init(const TWCHAR *a_wszLabel);
    void InitAnimation();

    T2GUIElement m_oLabelArea;         // 0xD8
    AGUIText m_oLabel;             // 0x12C
    T2GUIElement m_oContent;           // 0x2A0
    TUINT8 m_aUnk2F4[4];
    const AGUIMenuEntryStyle *m_pStyle; // 0x2F8
    AAnimatedValue m_oScale;             // 0x2FC
    T2GUIElement m_oUnderlineArea;     // 0x340
    AGUIUnderline m_oUnderline;         // 0x394
    AInputHelper m_oInput;             // 0x498
};

// One with a choice of two (0x824 bytes). Its constructor isn't left in the
// game. Code in game/AGUIMenuToggle.cpp.
class AGUIMenuToggle : public AGUIMenuEntry {
public:
    AGUIMenuToggle(const TWCHAR *a_wszLabel, const AGUIMenuEntryStyle *a_pStyle);
    virtual ~AGUIMenuToggle();
    virtual void Select();
    virtual void Deselect();
    virtual void SetEnabled(TBOOL a_bEnabled);
    virtual T2GUIElement *GetValueElement();

    TUINT8 m_aUnk4B8[4];
    AGUIToggle m_oChoice; // 0x4BC
};

// One with values side by side (0x9F0 bytes). Code in game/AGUIMenuChoice.cpp.
class AGUIMenuChoice : public AGUIMenuEntry {
public:
    AGUIMenuChoice(const TWCHAR *a_wszLabel, TINT a_iNumVisible, const AGUIValueListStyle *a_pValueStyle, const AGUIMenuEntryStyle *a_pStyle);
    virtual ~AGUIMenuChoice();
    virtual void Select();
    virtual void Deselect();
    virtual void SetEnabled(TBOOL a_bEnabled);
    virtual T2GUIElement *GetValueElement() { return &m_oValues; }
    virtual void UpdateScale(TFLOAT a_fDeltaTime);

    void Init(const TWCHAR *a_wszLabel, TINT a_iNumVisible);
    void AddValue(const TWCHAR *a_wszText, TBOOL a_bEnabled);
    void AddValue(const TWCHAR *a_wszText1, const TWCHAR *a_wszText2, TBOOL a_bEnabled);

    const AGUIValueListStyle *m_pValueStyle; // 0x4B8
    AGUIHorizontalList m_oValues;                 // 0x4BC
    AGUIText m_oUnused87C;                 // 0x87C
};

// One with values one below the other (0x9F0 bytes). Code in
// game/AGUIMenuList.cpp.
class AGUIMenuList : public AGUIMenuEntry {
public:
    AGUIMenuList(const TWCHAR *a_wszLabel, TINT a_iNumVisible, const AGUIValueListStyle *a_pValueStyle, const AGUIMenuEntryStyle *a_pStyle);
    virtual ~AGUIMenuList();
    virtual void Select();
    virtual void Deselect();
    virtual void SetEnabled(TBOOL a_bEnabled);
    virtual T2GUIElement *GetValueElement() { return &m_oValues; }
    virtual void UpdateScale(TFLOAT a_fDeltaTime);
    virtual void UpdateLayout();

    void Init(const TWCHAR *a_wszLabel, TINT a_iNumVisible);
    void AddValue(const TWCHAR *a_wszText, TBOOL a_bEnabled);

    const AGUIValueListStyle *m_pValueStyle; // 0x4B8
    AGUIVerticalList m_oValues;                 // 0x4BC
    AGUIText m_oUnused87C;                 // 0x87C
};

// One with a bar and the bar's value as a number from 0 to 10 (0xC60 bytes).
// Code in game/AGUIMenuSlider.cpp.
class AGUIMenuSlider : public AGUIMenuEntry {
public:
    AGUIMenuSlider(const TWCHAR *a_wszLabel, const AGUISliderStyle *a_pBarStyle, const AGUIMenuSliderStyle *a_pNumberStyle, const AGUIMenuEntryStyle *a_pStyle);
    virtual ~AGUIMenuSlider();
    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void Select();
    virtual void Deselect();
    virtual void SetEnabled(TBOOL a_bEnabled);
    virtual void UpdateSize();
    virtual T2GUIElement *GetValueElement() { return &m_oBar; }
    virtual void UpdateScale(TFLOAT a_fDeltaTime);

    void Init();
    void UpdateNumber();

    void SetSound(TBOOL a_bSound) TSTRIPPED;

    const AGUISliderStyle *m_pBarStyle;    // 0x4B8
    const AGUIMenuSliderStyle *m_pNumberStyle; // 0x4BC
    AGUISlider m_oBar;                     // 0x4C0
    AGUIText m_oNumber;                  // 0xAD8
    TWCHAR m_awNumber[10];                   // 0xC4C
};

inline void AGUIMenuSlider::SetSound(TBOOL a_bSound) { m_oBar.SetSound(a_bSound); }

#endif
