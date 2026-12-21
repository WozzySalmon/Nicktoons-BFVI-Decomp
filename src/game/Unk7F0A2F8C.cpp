// Unit game/Unk7F0A2F8C.cpp: keyframe/value evaluator callback classes and
// the simple virtual class constructed at 0x7F0A42D4.

#include <new>
#include "toshi/Defines.h"

// Evaluator selected for type 9 (constructor fn_7F0A2F8C).
class TUnk7F0A2F8C {
public:
    void Unk7F0A2FB4(TUINT32 a_uiVal);
    void Unk7F0A2FB8(TFLOAT a_fA, TFLOAT a_fB, void *a_pData);

    TUINT8 m_aUnk00[8];
};

// Evaluator selected for type 8 (constructor fn_7F0A31DC).
class TUnk7F0A31DC {
public:
    void Unk7F0A3204(TUINT32 a_uiVal);
    void Unk7F0A3208(TFLOAT a_fA, TFLOAT a_fB, void *a_pData);

    TUINT8 m_aUnk00[8];
};

// Evaluator selected for type 2 (constructor fn_7F0A3258).
class TUnk7F0A3258 {
public:
    void Unk7F0A3280(TUINT32 a_uiVal);
    void Unk7F0A334C(TFLOAT a_fA, TFLOAT a_fB, void *a_pData);

    TUINT8 m_aUnk00[8];
};

// Evaluator selected for types 4/5 (constructor fn_7F0A3350).
class TUnk7F0A3350 {
public:
    void Unk7F0A3378(TUINT32 a_uiVal) __asm__("fn_7F0A3378");
    void Unk7F0A3480(TFLOAT a_fA, TFLOAT a_fB, void *a_pData);

    TUINT32 m_uiUnk00;
    TUINT32 m_uiUnk04;
};

// Evaluator selected for type 7 (constructor fn_7F0A3A90).
class TUnk7F0A3A90 {
public:
    void Unk7F0A3AB8(TUINT32 a_uiVal);
    void Unk7F0A3ABC(TFLOAT a_fA, TFLOAT a_fB, void *a_pData);

    TUINT8 m_aUnk00[8];
};

// Class whose vtable is lbl_800553B8 (constructor fn_7F0A42D4): slot 4 maps
// the element index to its byte offset.
class TUnk7F0A42D4 {
public:
    TINT Unk7F0A48C8(TINT a_iIndex);
};

void TUnk7F0A2F8C::Unk7F0A2FB4(TUINT32) {}
void TUnk7F0A2F8C::Unk7F0A2FB8(TFLOAT, TFLOAT, void *) {}

void TUnk7F0A31DC::Unk7F0A3204(TUINT32) {}
void TUnk7F0A31DC::Unk7F0A3208(TFLOAT, TFLOAT, void *) {}

void TUnk7F0A3258::Unk7F0A3280(TUINT32) {}
void TUnk7F0A3258::Unk7F0A334C(TFLOAT, TFLOAT, void *) {}

void TUnk7F0A3350::Unk7F0A3480(TFLOAT, TFLOAT, void *) {}

void TUnk7F0A3A90::Unk7F0A3AB8(TUINT32) {}
void TUnk7F0A3A90::Unk7F0A3ABC(TFLOAT, TFLOAT, void *) {}

TINT TUnk7F0A42D4::Unk7F0A48C8(TINT a_iIndex) { return a_iIndex << 2; }

void TUnk7F0A3350::Unk7F0A3378(TUINT32 a_uiVal) { m_uiUnk04 = a_uiVal; }
