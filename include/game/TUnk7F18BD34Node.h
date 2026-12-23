#ifndef GAME_TUNK7F18BD34NODE_H
#define GAME_TUNK7F18BD34NODE_H

#include "toshi/T2DList.h"

class TUnk7F18BD34Node : public T2GenericDList::Node {
public:
    virtual ~TUnk7F18BD34Node();
    virtual void Unk7F18BED0(TFLOAT a_fDeltaTime) __asm__("fn_7F18BED0");
    virtual void Unk7F18BF44() __asm__("fn_7F18BF44");
    virtual void Unk7F18C320() __asm__("fn_7F18C320");
    virtual void Unk7F18C3F0() __asm__("fn_7F18C3F0");
    virtual void Unk7F18C4A8(TFLOAT *a_pfWidth, TFLOAT *a_pfHeight) __asm__("fn_7F18C4A8");
    virtual void Unk7F18C750() __asm__("fn_7F18C750");
    virtual void Unk7F18C758() __asm__("fn_7F18C758");
    virtual void Unk7F18C740() __asm__("fn_7F18C740");
    virtual void Unk7F18C748() __asm__("fn_7F18C748");
    virtual void Unk7F18C4BC(TFLOAT a_fWidth, TFLOAT a_fHeight) __asm__("fn_7F18C4BC");
    virtual void Unk7F18C4C8() __asm__("fn_7F18C4C8");
    virtual void Unk7F18C534() __asm__("fn_7F18C534");
    virtual void Unk7F18C710() __asm__("fn_7F18C710");
    virtual void Unk7F18C67C(TFLOAT a_fUnk) __asm__("fn_7F18C67C");
    virtual void SetVisible(TBOOL a_bVisible) __asm__("fn_7F18C718");
    virtual void SetFocus(TBOOL a_bFocused) __asm__("fn_7F18C654");
    virtual void Unk7F18C5A0() __asm__("fn_7F18C5A0");
};

#endif
