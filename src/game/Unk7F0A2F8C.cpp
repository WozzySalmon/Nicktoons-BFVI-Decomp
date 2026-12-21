// Unit game/Unk7F0A2F8C.cpp: keyframe/value evaluator callback classes and
// the simple virtual class constructed at 0x7F0A42D4.

#include <new>
#include "toshi/Defines.h"

class TParticleKeyframe {
public:
    typedef void (*t_Callback)();

    void *m_pData;                  // 0x0
    TParticleKeyframe *m_pPrev;     // 0x4
    t_Callback m_fnStart;           // 0x8
    t_Callback m_fnUpdate;          // 0xC
    t_Callback m_fnUpdateParticle;  // 0x10
};

// Evaluator selected for type 9 (link fn_7F0A2F8C).
class TUnk7F0A2F8C {
public:
    static void Link(TParticleKeyframe *a_pKey) __asm__("fn_7F0A2F8C");
    static void Unk7F0A2FB4(TUINT32 a_uiVal);
    static void Unk7F0A2FB8(TFLOAT a_fA, TFLOAT a_fB, void *a_pData);
    static void Unk7F0A2FBC(TFLOAT a_fA, void *a_pData, TINT a_iIndex)
        __asm__("fn_7F0A2FBC");
};

// Evaluator selected for type 8 (link fn_7F0A31DC).
class TUnk7F0A31DC {
public:
    static void Link(TParticleKeyframe *a_pKey) __asm__("fn_7F0A31DC");
    static void Unk7F0A3204(TUINT32 a_uiVal);
    static void Unk7F0A3208(TFLOAT a_fA, TFLOAT a_fB, void *a_pData);
    static void Unk7F0A320C(TFLOAT a_fA, void *a_pData, TINT a_iIndex)
        __asm__("fn_7F0A320C");
};

// Evaluator selected for type 2 (link fn_7F0A3258).
class TUnk7F0A3258 {
public:
    static void Link(TParticleKeyframe *a_pKey) __asm__("fn_7F0A3258");
    static void Unk7F0A3280(TUINT32 a_uiVal);
    static void Unk7F0A334C(TFLOAT a_fA, TFLOAT a_fB, void *a_pData);
    static void Unk7F0A3284(TFLOAT a_fA, void *a_pData, TINT a_iIndex)
        __asm__("fn_7F0A3284");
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

void TUnk7F0A2F8C::Link(TParticleKeyframe *a_pKey)
{
    a_pKey->m_fnStart = (TParticleKeyframe::t_Callback)TUnk7F0A2F8C::Unk7F0A2FB4;
    a_pKey->m_fnUpdate = (TParticleKeyframe::t_Callback)TUnk7F0A2F8C::Unk7F0A2FB8;
    a_pKey->m_fnUpdateParticle = (TParticleKeyframe::t_Callback)TUnk7F0A2F8C::Unk7F0A2FBC;
}

void TUnk7F0A2F8C::Unk7F0A2FB4(TUINT32) {}
void TUnk7F0A2F8C::Unk7F0A2FB8(TFLOAT, TFLOAT, void *) {}

void TUnk7F0A31DC::Link(TParticleKeyframe *a_pKey)
{
    a_pKey->m_fnStart = (TParticleKeyframe::t_Callback)TUnk7F0A31DC::Unk7F0A3204;
    a_pKey->m_fnUpdate = (TParticleKeyframe::t_Callback)TUnk7F0A31DC::Unk7F0A3208;
    a_pKey->m_fnUpdateParticle = (TParticleKeyframe::t_Callback)TUnk7F0A31DC::Unk7F0A320C;
}

void TUnk7F0A31DC::Unk7F0A3204(TUINT32) {}
void TUnk7F0A31DC::Unk7F0A3208(TFLOAT, TFLOAT, void *) {}

void TUnk7F0A3258::Link(TParticleKeyframe *a_pKey)
{
    a_pKey->m_fnStart = (TParticleKeyframe::t_Callback)TUnk7F0A3258::Unk7F0A3280;
    a_pKey->m_fnUpdate = (TParticleKeyframe::t_Callback)TUnk7F0A3258::Unk7F0A334C;
    a_pKey->m_fnUpdateParticle = (TParticleKeyframe::t_Callback)TUnk7F0A3258::Unk7F0A3284;
}

void TUnk7F0A3258::Unk7F0A3280(TUINT32) {}
void TUnk7F0A3258::Unk7F0A334C(TFLOAT, TFLOAT, void *) {}

void TUnk7F0A3350::Unk7F0A3480(TFLOAT, TFLOAT, void *) {}

void TUnk7F0A3A90::Unk7F0A3AB8(TUINT32) {}
void TUnk7F0A3A90::Unk7F0A3ABC(TFLOAT, TFLOAT, void *) {}

TINT TUnk7F0A42D4::Unk7F0A48C8(TINT a_iIndex) { return a_iIndex << 2; }

void TUnk7F0A3350::Unk7F0A3378(TUINT32 a_uiVal) { m_uiUnk04 = a_uiVal; }
