// Unit game/Unk7F0A2F8C.cpp: keyframe/value evaluator callback classes and
// the simple virtual class constructed at 0x7F0A42D4.

#include <new>
#include "toshi/Defines.h"
#include "toshi/TVector4.h"
#include "toshi/TMemory.h"

extern const TVector4 lbl_800CFFF0 __asm__("_8TVector4.VEC_ZERO");
extern const TFLOAT lbl_800553B0[] __asm__("lbl_800553B0");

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

// Evaluator selected for types 4/5 (link fn_7F0A3350).
class TUnk7F0A3350 {
public:
    static void Link(TParticleKeyframe *a_pKey) __asm__("fn_7F0A3350");
    static void Unk7F0A3378(TUnk7F0A3350 *a_pEvaluator, TUINT32 a_uiVal) __asm__("fn_7F0A3378");
    static void Unk7F0A3480(TFLOAT a_fA, TFLOAT a_fB, void *a_pData);
    static void Unk7F0A3380(TParticleKeyframe *a_pKey, void *a_pData, TINT a_iIndex)
        __asm__("fn_7F0A3380");

    TUINT32 m_uiUnk00;
    TUINT32 m_uiUnk04;
};

// Evaluator selected for type 7 (link fn_7F0A3A90).
class TUnk7F0A3A90 {
public:
    static void Link(TParticleKeyframe *a_pKey) __asm__("fn_7F0A3A90");
    static void Unk7F0A3AB8(TUINT32 a_uiVal);
    static void Unk7F0A3ABC(TFLOAT a_fA, TFLOAT a_fB, void *a_pData);
    static void Unk7F0A3AC0(TParticleKeyframe *a_pKey, void *a_pData, TINT a_iIndex)
        __asm__("fn_7F0A3AC0");

    TUINT8 m_aUnk00[8];
};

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
    virtual void Unk1() = 0;
    virtual void Unk2() __asm__("fn_7F0A4380");
    virtual TINT Unk7F0A48C8(TINT a_iIndex);
    virtual TINT Unk4() __asm__("fn_7F0A48D0");
    virtual void Unk5(TINT a_iVal) __asm__("fn_7F0A48D8");
    virtual void Unk6(TINT a_iVal) __asm__("fn_7F0A4368");
    virtual void Unk7() __asm__("fn_7F0A43B8");
    virtual void Unk8() = 0;
    virtual void Unk9() = 0;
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

void TUnk7F0A3350::Link(TParticleKeyframe *a_pKey)
{
    a_pKey->m_fnStart = (TParticleKeyframe::t_Callback)TUnk7F0A3350::Unk7F0A3378;
    a_pKey->m_fnUpdate = (TParticleKeyframe::t_Callback)TUnk7F0A3350::Unk7F0A3480;
    a_pKey->m_fnUpdateParticle = (TParticleKeyframe::t_Callback)TUnk7F0A3350::Unk7F0A3380;
}

void TUnk7F0A3350::Unk7F0A3480(TFLOAT, TFLOAT, void *) {}

void TUnk7F0A3A90::Link(TParticleKeyframe *a_pKey)
{
    a_pKey->m_fnStart = (TParticleKeyframe::t_Callback)TUnk7F0A3A90::Unk7F0A3AB8;
    a_pKey->m_fnUpdate = (TParticleKeyframe::t_Callback)TUnk7F0A3A90::Unk7F0A3ABC;
    a_pKey->m_fnUpdateParticle = (TParticleKeyframe::t_Callback)TUnk7F0A3A90::Unk7F0A3AC0;
}

void TUnk7F0A3A90::Unk7F0A3AB8(TUINT32) {}
void TUnk7F0A3A90::Unk7F0A3ABC(TFLOAT, TFLOAT, void *) {}

TUnk7F0A42D4::TUnk7F0A42D4()
{
    m_vUnk00 = lbl_800CFFF0;
    m_iUnk10 = 0;
    m_iUnk14 = 0;
    m_iUnk18 = -1;
    m_fUnk1C = lbl_800553B0[0];
    m_iUnk20 = 0;
}

TUnk7F0A42D4::~TUnk7F0A42D4() {}

TINT TUnk7F0A42D4::Unk7F0A48C8(TINT a_iIndex) { return a_iIndex << 2; }

void TUnk7F0A3350::Unk7F0A3378(TUnk7F0A3350 *a_pEvaluator, TUINT32 a_uiVal) { a_pEvaluator->m_uiUnk04 = a_uiVal; }
