#ifndef GAME_TUNK7F0A42D4_H
#define GAME_TUNK7F0A42D4_H

#include "toshi/TVector4.h"

class TUnk7F0A5AF0Item;

// Base fields of the class whose vtable is lbl_800553B8 (constructor fn_7F0A42D4).
class TUnk7F0A42D4Base {
public:
    TVector4 m_vUnk00;   // 0x00
    TINT m_iUnk10;       // 0x10
    TINT m_iUnk14;       // 0x14
    TINT m_iUnk18;       // 0x18
    TFLOAT m_fUnk1C;     // 0x1C
    TINT m_iUnk20;       // 0x20
};

class TUnk7F0A42D4 : public TUnk7F0A42D4Base {
public:
    TUnk7F0A42D4();
    virtual ~TUnk7F0A42D4();
    virtual void Unk7F0A7894() = 0;
    virtual void Unk7F0A78A4() __asm__("fn_7F0A4380");
    virtual TINT Unk7F0A48C8(TINT a_iIndex);
    virtual TINT Unk4() __asm__("fn_7F0A48D0");
    virtual void Unk5(TINT a_iVal) __asm__("fn_7F0A48D8");
    virtual void Unk6(TINT a_iVal) __asm__("fn_7F0A4368");
    virtual void Unk7() __asm__("fn_7F0A43B8");
    virtual TBOOL Unk7F0A78C4(TFLOAT a_fValue) = 0;
    virtual void Unk7F0A78EC() = 0;

    // Fills one vertex of an item: position, colour or texture coordinate.
    typedef void (*t_Vertex)(TUnk7F0A5AF0Item *a_pItem, TINT a_iVertex, TINT a_iIndex, TUnk7F0A42D4 *a_pThis);
    typedef TINT (*t_Indices)(TUnk7F0A5AF0Item *a_pItem, TINT a_iCount, TUnk7F0A42D4 *a_pThis);

    void Unk7F0A4470(t_Vertex a_fnPosition, t_Vertex a_fnTexCoord, t_Vertex a_fnColour, t_Indices a_fnIndices, TUnk7F0A42D4 *a_pThis) __asm__("fn_7F0A4470");
    static TINT Unk7F0A465C(TUnk7F0A5AF0Item *a_pItem, TINT a_iCount, TUnk7F0A42D4 *a_pThis) __asm__("fn_7F0A465C");
};

#endif
