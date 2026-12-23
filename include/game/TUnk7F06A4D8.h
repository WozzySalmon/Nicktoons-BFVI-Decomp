#ifndef GAME_TUNK7F06A4D8_H
#define GAME_TUNK7F06A4D8_H

#include "game/GUIStyles.h"
#include "game/TUnk7F008A70.h"
#include "game/TUnk7F0703CC.h"
#include "toshi/T2DynamicVector.h"

// A value of the list and whether it can be chosen.
struct TUnk7F06A4D8Entry {
    TUnk7F18BD34 *m_pElement; // 0x0
    TBOOL m_bEnabled;         // 0x4
    TBOOL m_bOwnColour;       // 0x8: its colour doesn't change
};

// A list of values some of which are shown and one of which is chosen, with
// an arrow at each end (0x3C0 bytes). Code in game/Unk7F06A3F4.cpp.
class TUnk7F06A4D8 : public TUnk7F18BD34 {
public:
    enum {
        ARROW_Previous,
        ARROW_Next,
        NUM_ARROWS
    };

    TUnk7F06A4D8(TINT a_iNumVisible, const TUnk7F06A4D8Style *a_pStyle);
    virtual ~TUnk7F06A4D8();
    virtual void Tick(TFLOAT a_fDeltaTime);
    // Places the values.
    virtual void Layout() {}
    virtual void UpdateInput(TFLOAT a_fDeltaTime) {}
    virtual void UpdateColours();

    void Init();
    void SetActive(TBOOL a_bActive);
    void ChoosePrevious();
    void ChooseNext(TBOOL a_bSound);
    // Whether there is no value to choose before, or after, the chosen one.
    TBOOL IsFirst();
    TBOOL IsLast();
    void AddValue(const TWCHAR *a_wszText, TBOOL a_bEnabled);
    void AddValue(const TWCHAR *a_wszText1, const TWCHAR *a_wszText2, TBOOL a_bEnabled);
    void SetValueEnabled(TBOOL a_bEnabled, TINT a_iValue);
    void Choose(TINT a_iValue);

    TINT GetChosen() TSTRIPPED;
    TUnk7F18BD34 *GetChosenElement() TSTRIPPED;

    T2DynamicVector<TINT> m_aVisible;               // 0x54: the values that are shown
    T2DynamicVector<TUnk7F06A4D8Entry> m_aEntries;  // 0x6C
    TUnk7F008A70 m_oInput;                          // 0x84
    const TUnk7F06A4D8Style *m_pStyle;              // 0xA4
    TUnk7F0701C0 m_aArrows[NUM_ARROWS];             // 0xA8
    TUnk7F18BD34 m_oValues;                         // 0x360: what the values are in
    TINT m_iChosen;                                 // 0x3B4: of those that are shown
    void *m_pLastController;                        // 0x3B8: whose button changed it
    TBOOL m_bActive;                                // 0x3BC
};

// The number of the chosen value.
inline TINT TUnk7F06A4D8::GetChosen() { return m_aVisible.At(m_iChosen); }

inline TUnk7F18BD34 *TUnk7F06A4D8::GetChosenElement() { return m_aEntries.At(m_aVisible.At(m_iChosen)).m_pElement; }

// The values one below the other. Code in game/Unk7F0728C4.cpp.
class TUnk7F0728C4 : public TUnk7F06A4D8 {
public:
    TUnk7F0728C4(TINT a_iNumVisible, const TUnk7F06A4D8Style *a_pStyle);
    virtual ~TUnk7F0728C4();
    virtual void Layout();
    virtual void UpdateInput(TFLOAT a_fDeltaTime);
    virtual void UpdateColours();

    void Init();
};

// The values side by side. Code in game/Unk7F06FAE0.cpp.
class TUnk7F06FAE0 : public TUnk7F06A4D8 {
public:
    TUnk7F06FAE0(TINT a_iNumVisible, const TUnk7F06A4D8Style *a_pStyle);
    virtual ~TUnk7F06FAE0();
    virtual void Layout();
    virtual void UpdateInput(TFLOAT a_fDeltaTime);

    void Init();
};

#endif
