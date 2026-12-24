#ifndef GAME_TUNK7F06F588_H
#define GAME_TUNK7F06F588_H

#include "game/T2GUIElement.h"

// A table of elements (0x74 bytes). Code in game/Unk7F06F588.cpp.
class TUnk7F06F588 : public T2GUIElement {
public:
    TUnk7F06F588(TINT a_iNumRows, TINT a_iNumColumns, TFLOAT a_fRowGap, TFLOAT a_fColumnGap);
    virtual ~TUnk7F06F588();
    virtual void Tick(TFLOAT a_fDeltaTime);

    void AddElement(T2GUIElement *a_pElement, TINT a_iRow, TINT a_iColumn);
    void RemoveElement(T2GUIElement *a_pElement);
    T2GUIElement *GetElement(TINT a_iRow, TINT a_iColumn);
    // Places the elements.
    void Layout();

    TBOOL m_bPlaced;            // 0x54
    TINT m_iNumRows;            // 0x58
    TINT m_iNumColumns;         // 0x5C
    TFLOAT *m_pHeights;         // 0x60: of the rows
    TFLOAT *m_pWidths;          // 0x64: of the columns
    TFLOAT m_fRowGap;           // 0x68
    TFLOAT m_fColumnGap;        // 0x6C
    T2GUIElement **m_ppElements; // 0x70
};

#endif
