#ifndef GAME_AGUITABLE_H
#define GAME_AGUITABLE_H

#include "game/T2GUIElement.h"

// A table of elements (0x74 bytes). Code in game/Unk7F06F588.cpp.
class AGUITable : public T2GUIElement {
public:
    AGUITable(TINT a_iNumRows, TINT a_iNumColumns, TFLOAT a_fRowGap, TFLOAT a_fColumnGap);
    virtual ~AGUITable();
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
