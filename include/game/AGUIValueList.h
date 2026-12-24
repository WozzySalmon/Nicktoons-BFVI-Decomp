#ifndef GAME_AGUIVALUELIST_H
#define GAME_AGUIVALUELIST_H

#include "game/GUIStyles.h"
#include "game/AInputHelper.h"
#include "game/AGUIPicture.h"
#include "toshi/T2DynamicVector.h"

// A value of the list and whether it can be chosen.
struct AGUIValueListEntry {
    T2GUIElement *m_pElement; // 0x0
    TBOOL m_bEnabled;         // 0x4
    TBOOL m_bOwnColour;       // 0x8: its colour doesn't change
};

// A list of values some of which are shown and one of which is chosen, with
// an arrow at each end (0x3C0 bytes). Code in game/AGUIValueList.cpp.
class AGUIValueList : public T2GUIElement {
public:
    enum {
        ARROW_Previous,
        ARROW_Next,
        NUM_ARROWS
    };

    AGUIValueList(TINT a_iNumVisible, const AGUIValueListStyle *a_pStyle);
    virtual ~AGUIValueList();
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
    T2GUIElement *GetChosenElement() TSTRIPPED;

    T2DynamicVector<TINT> m_aVisible;               // 0x54: the values that are shown
    T2DynamicVector<AGUIValueListEntry> m_aEntries;  // 0x6C
    AInputHelper m_oInput;                          // 0x84
    const AGUIValueListStyle *m_pStyle;              // 0xA4
    AGUIPolygon m_aArrows[NUM_ARROWS];             // 0xA8
    T2GUIElement m_oValues;                         // 0x360: what the values are in
    TINT m_iChosen;                                 // 0x3B4: of those that are shown
    void *m_pLastController;                        // 0x3B8: whose button changed it
    TBOOL m_bActive;                                // 0x3BC
};

// The number of the chosen value.
inline TINT AGUIValueList::GetChosen() { return m_aVisible.At(m_iChosen); }

inline T2GUIElement *AGUIValueList::GetChosenElement() { return m_aEntries.At(m_aVisible.At(m_iChosen)).m_pElement; }

// The values one below the other. Code in game/AGUIVerticalList.cpp.
class AGUIVerticalList : public AGUIValueList {
public:
    AGUIVerticalList(TINT a_iNumVisible, const AGUIValueListStyle *a_pStyle);
    virtual ~AGUIVerticalList();
    virtual void Layout();
    virtual void UpdateInput(TFLOAT a_fDeltaTime);
    virtual void UpdateColours();

    void Init();
};

// The values side by side. Code in game/AGUIHorizontalList.cpp.
class AGUIHorizontalList : public AGUIValueList {
public:
    AGUIHorizontalList(TINT a_iNumVisible, const AGUIValueListStyle *a_pStyle);
    virtual ~AGUIHorizontalList();
    virtual void Layout();
    virtual void UpdateInput(TFLOAT a_fDeltaTime);

    void Init();
};

#endif
