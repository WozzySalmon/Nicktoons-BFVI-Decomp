#ifndef GAME_TUNK7F06E174_H
#define GAME_TUNK7F06E174_H

#include "game/TUnk7F008A70.h"
#include "game/TUnk7F0677D4.h"
#include "game/TUnk7F067E14.h"
#include "game/TUnk7F069934.h"
#include "game/TUnk7F06A4D8.h"
#include "game/TUnk7F071360.h"
#include "game/TUnk7F071B74.h"
#include "game/TUnk7F07347C.h"

// An entry of a menu with a label on the left and something on the right
// (0x4B8 bytes). Code in game/Unk7F06E174.cpp.
class TUnk7F06E174 : public TUnk7F07347C {
public:
    TUnk7F06E174(const TWCHAR *a_wszLabel, const TUnk7F06E174Style *a_pStyle);
    virtual ~TUnk7F06E174();
    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void SetStyle(const TUnk7F07347CStyle *a_pStyle);
    virtual void Select();
    virtual void Deselect();
    virtual void SetEnabled(TBOOL a_bEnabled);
    virtual TBOOL IsPressed();
    virtual void UpdateSize();
    // What is on the right.
    virtual TUnk7F18BD34 *GetValueElement() { return TNULL; }
    virtual void UpdateScale(TFLOAT a_fDeltaTime);

    void Init(const TWCHAR *a_wszLabel);
    void InitAnimation();

    TUnk7F18BD34 m_oLabelArea;         // 0xD8
    TUnk7F071B74 m_oLabel;             // 0x12C
    TUnk7F18BD34 m_oContent;           // 0x2A0
    TUINT8 m_aUnk2F4[4];
    const TUnk7F06E174Style *m_pStyle; // 0x2F8
    TUnk7F0677D4 m_oScale;             // 0x2FC
    TUnk7F18BD34 m_oUnderlineArea;     // 0x340
    TUnk7F067E14 m_oUnderline;         // 0x394
    TUnk7F008A70 m_oInput;             // 0x498
};

// One with a choice of two (0x824 bytes). Its constructor isn't left in the
// game. Code in game/Unk7F06CD00.cpp.
class TUnk7F06CD00 : public TUnk7F06E174 {
public:
    TUnk7F06CD00(const TWCHAR *a_wszLabel, const TUnk7F06E174Style *a_pStyle);
    virtual ~TUnk7F06CD00();
    virtual void Select();
    virtual void Deselect();
    virtual void SetEnabled(TBOOL a_bEnabled);
    virtual TUnk7F18BD34 *GetValueElement();

    TUINT8 m_aUnk4B8[4];
    TUnk7F069934 m_oChoice; // 0x4BC
};

// One with values side by side (0x9F0 bytes). Code in game/Unk7F06DE8C.cpp.
class TUnk7F06DE8C : public TUnk7F06E174 {
public:
    TUnk7F06DE8C(const TWCHAR *a_wszLabel, TINT a_iNumVisible, const TUnk7F06A4D8Style *a_pValueStyle, const TUnk7F06E174Style *a_pStyle);
    virtual ~TUnk7F06DE8C();
    virtual void Select();
    virtual void Deselect();
    virtual void SetEnabled(TBOOL a_bEnabled);
    virtual TUnk7F18BD34 *GetValueElement() { return &m_oValues; }
    virtual void UpdateScale(TFLOAT a_fDeltaTime);

    void Init(const TWCHAR *a_wszLabel, TINT a_iNumVisible);
    void AddValue(const TWCHAR *a_wszText, TBOOL a_bEnabled);
    void AddValue(const TWCHAR *a_wszText1, const TWCHAR *a_wszText2, TBOOL a_bEnabled);

    const TUnk7F06A4D8Style *m_pValueStyle; // 0x4B8
    TUnk7F06FAE0 m_oValues;                 // 0x4BC
    TUnk7F071B74 m_oUnk87C;                 // 0x87C
};

// One with values one below the other (0x9F0 bytes). Code in
// game/Unk7F06F088.cpp.
class TUnk7F06F088 : public TUnk7F06E174 {
public:
    TUnk7F06F088(const TWCHAR *a_wszLabel, TINT a_iNumVisible, const TUnk7F06A4D8Style *a_pValueStyle, const TUnk7F06E174Style *a_pStyle);
    virtual ~TUnk7F06F088();
    virtual void Select();
    virtual void Deselect();
    virtual void SetEnabled(TBOOL a_bEnabled);
    virtual TUnk7F18BD34 *GetValueElement() { return &m_oValues; }
    virtual void UpdateScale(TFLOAT a_fDeltaTime);
    virtual void UpdateLayout();

    void Init(const TWCHAR *a_wszLabel, TINT a_iNumVisible);
    void AddValue(const TWCHAR *a_wszText, TBOOL a_bEnabled);

    const TUnk7F06A4D8Style *m_pValueStyle; // 0x4B8
    TUnk7F0728C4 m_oValues;                 // 0x4BC
    TUnk7F071B74 m_oUnk87C;                 // 0x87C
};

// One with a bar and the bar's value as a number from 0 to 10 (0xC60 bytes).
// Code in game/Unk7F06EA74.cpp.
class TUnk7F06EA74 : public TUnk7F06E174 {
public:
    TUnk7F06EA74(const TWCHAR *a_wszLabel, const TUnk7F071360Style *a_pBarStyle, const TUnk7F06EA74Style *a_pNumberStyle, const TUnk7F06E174Style *a_pStyle);
    virtual ~TUnk7F06EA74();
    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void Select();
    virtual void Deselect();
    virtual void SetEnabled(TBOOL a_bEnabled);
    virtual void UpdateSize();
    virtual TUnk7F18BD34 *GetValueElement() { return &m_oBar; }
    virtual void UpdateScale(TFLOAT a_fDeltaTime);

    void Init();
    void UpdateNumber();

    void SetSound(TBOOL a_bSound) TSTRIPPED;

    const TUnk7F071360Style *m_pBarStyle;    // 0x4B8
    const TUnk7F06EA74Style *m_pNumberStyle; // 0x4BC
    TUnk7F071360 m_oBar;                     // 0x4C0
    TUnk7F071B74 m_oNumber;                  // 0xAD8
    TWCHAR m_awNumber[10];                   // 0xC4C
};

inline void TUnk7F06EA74::SetSound(TBOOL a_bSound) { m_oBar.SetSound(a_bSound); }

#endif
