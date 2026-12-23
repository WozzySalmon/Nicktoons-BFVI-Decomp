#ifndef GAME_TUNK7F06F588_H
#define GAME_TUNK7F06F588_H

#include "game/TUnk7F18BD34.h"

// A table of elements (0x74 bytes). Code in game/Unk7F06F588.cpp.
class TUnk7F06F588 : public TUnk7F18BD34 {
public:
    TUnk7F06F588(TINT a_iNumRows, TINT a_iNumColumns, TFLOAT a_fRowGap, TFLOAT a_fColumnGap);
    virtual ~TUnk7F06F588();
    virtual void Tick(TFLOAT a_fDeltaTime);

    void AddElement(TUnk7F18BD34 *a_pElement, TINT a_iRow, TINT a_iColumn);
    void RemoveElement(TUnk7F18BD34 *a_pElement);
    TUnk7F18BD34 *GetElement(TINT a_iRow, TINT a_iColumn);
    // Places the elements.
    void Layout();

    TBOOL m_bPlaced;            // 0x54
    TINT m_iNumRows;            // 0x58
    TINT m_iNumColumns;         // 0x5C
    TFLOAT *m_pHeights;         // 0x60: of the rows
    TFLOAT *m_pWidths;          // 0x64: of the columns
    TFLOAT m_fRowGap;           // 0x68
    TFLOAT m_fColumnGap;        // 0x6C
    TUnk7F18BD34 **m_ppElements; // 0x70
};

#endif
