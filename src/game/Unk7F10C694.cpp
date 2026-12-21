// Unit game/Unk7F10C694.cpp.

#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/Defines.h"
#include "toshi/TMemory.h"
#include "toshi/TVector4.h"

extern const TFLOAT lbl_80136CAC;
extern const TFLOAT lbl_80062310[6];
extern const TFLOAT lbl_80062290;
extern const TFLOAT lbl_800622A0;
extern const TFLOAT lbl_800622A4;
extern const TFLOAT lbl_800622A8;
extern const TFLOAT lbl_800622AC;
extern const TFLOAT lbl_800622B0;
extern const TFLOAT lbl_800622B4;
extern TFLOAT lbl_801362B8;

class TUnk7F10C694;
class TUnk7F10C694Target;
class TUnk7F10C694Info;
class TUnk7F10C694Filter;
class TUnk7F10C694Owner;
class TUnk7F0C1964;

class TUnk80135580 {
public:
    TUINT8 m_aUnk00[0x10C];
    TFLOAT m_fUnk10C;
    TFLOAT m_fUnk110;
    TUINT8 m_aUnk114[0x04];
    TFLOAT m_fUnk118;
};

class TUnk7F07DB04 {
public:
    TUnk7F0C1964 *Unk7F07D228(const TVector4 &a_rcPos, const TVector4 &a_rcDir,
                              TFLOAT *a_pfRange, TUnk7F10C694Info *a_pInfo,
                              TUnk7F10C694Filter *a_pFilter, TINT a_iUnk,
                              TINT a_iUnk2, TINT a_iUnk3) __asm__("fn_7F07D228");
};

extern TUnk80135580 *lbl_80135580;
extern TUnk7F07DB04 *lbl_80135258;

class TUnk7F10C694Info {
public:
    TUINT8 m_aUnk00[0x10];
    TVector4 m_vUnk10;
};

class TUnk7F10C694Target {
public:
    virtual void Vfn0() = 0;
    virtual void Vfn1() = 0;
    virtual void Vfn2() = 0;
    virtual void Vfn3() = 0;
    virtual void Vfn4() = 0;
    virtual void Vfn5() = 0;
    virtual void Vfn6() = 0;
    virtual void Vfn7() = 0;
    virtual void Vfn8() = 0;
    virtual void Vfn9() = 0;
    virtual void Vfn10() = 0;
    virtual void Vfn11() = 0;
    virtual void Vfn12() = 0;
    virtual void Vfn13() = 0;
    virtual void Vfn14() = 0;
    virtual void Vfn15() = 0;
    virtual void Vfn16() = 0;
    virtual void Vfn17() = 0;
    virtual void Vfn18() = 0;
    virtual void Vfn19() = 0;
    virtual void Vfn20() = 0;
    virtual void Vfn21() = 0;
    virtual void Vfn22() = 0;
    virtual TUnk7F10C694Info *Vfn23() = 0;

    TVector4 Unk7F0C4204() __asm__("fn_7F0C4204");

    TUINT8 m_aUnk04[0x2C];  // 0x04
    TVector4 m_vUnk30;      // 0x30
    TVector4 m_vUnk40;      // 0x40
    TUINT8 m_aUnk50[0x10];  // 0x50
    TINT m_iUnk60;          // 0x60
    TINT m_iUnk64;          // 0x64
    TFLOAT m_fUnk68;        // 0x68
};

class TUnk7F10C694Owner {
public:
    TUINT8 m_aUnk00[0x10];
    TUnk7F10C694Target *m_pUnk10;
};

class TUnk7F0C1964 {
public:
    TBOOL Unk7F0C1964(const TVector4 &a_rcVec) __asm__("fn_7F0C1964");
};

class TUnk7F10C694Entry {
public:
    TUnk7F10C694Entry() __asm__("fn_7F10D290");

    void *m_pUnk0;          // 0x00
    TUINT8 m_aUnk04[0x0C];  // 0x04
    TVector4 m_vUnk10;      // 0x10
};

class TUnk7F10C694Iterator {
public:
    TUnk7F10C694Iterator(TUnk7F10C694 *a_pContainer, TINT a_iIndex) __asm__("fn_7F10D044");

    TINT m_iIndex;                  // 0x00
    TUnk7F10C694 *m_pContainer;     // 0x04
};

class TUnk7F10C694 {
public:
    TUnk7F10C694(void *a_pOwner);
    ~TUnk7F10C694();

    TINT GetCount() __asm__("fn_7F0050A0");
    TUnk7F10C694Entry *Unk7F10D024() __asm__("fn_7F10D024");
    void Unk7F10C718(void *a_pUnk);
    const TVector4 *Unk7F10C754(void *a_pUnk);
    void Unk7F10C860();
    TBOOL Unk7F10C8BC(void *a_pUnk);
    void Unk7F10C924() __asm__("fn_7F10C924");
    void Unk7F10D020() __asm__("fn_7F10D020");
    void Unk7F10D19C() __asm__("fn_7F10D19C");

    TINT m_iCount;                      // 0x00
    TUINT8 m_aUnk04[0x0C];              // 0x04
    TUnk7F10C694Entry m_aEntries[3];    // 0x10
    void *m_pOwner;                     // 0x70
};

class TUnk7F07A97C {
public:
    virtual TINT Unk0() __asm__("Unk0__12TUnk7F07A97C");
    virtual TINT Unk1() __asm__("Unk1__12TUnk7F07A97C");
    virtual TINT Unk2() __asm__("Unk2__12TUnk7F07A97C");
    virtual TINT Unk3() __asm__("Unk3__12TUnk7F07A97C");
    virtual TINT Unk4() __asm__("fn_7F07A99C");
    virtual void Unk5() __asm__("Unk5__12TUnk7F07A97C");
    virtual TBOOL Unk6(void *a_pUnk) = 0;
    virtual void Unk7() __asm__("Unk7__12TUnk7F07A97C");
};

class TUnk7F10C694Filter : public TUnk7F07A97C {
public:
    virtual TBOOL Unk6(void *a_pUnk) __asm__("fn_7F10D29C");

    void *m_pUnk4;  // 0x04
};

class TUnk7F10D260Init {
public:
    TUnk7F10D260Init()
    {
        lbl_801362B8 = lbl_80136CAC * lbl_80062310[0];
    }
};

static TUnk7F10D260Init s_oUnk7F10D260Init;

TUnk7F10C694Entry::TUnk7F10C694Entry()
{
    m_pUnk0 = TNULL;
}

TUnk7F10C694Iterator::TUnk7F10C694Iterator(TUnk7F10C694 *a_pContainer, TINT a_iIndex)
    : m_iIndex(a_iIndex), m_pContainer(a_pContainer)
{
}

TUnk7F10C694::TUnk7F10C694(void *a_pOwner)
    : m_iCount(0), m_pOwner(a_pOwner)
{
}

TUnk7F10C694::~TUnk7F10C694()
{
}

TUnk7F10C694Entry *TUnk7F10C694::Unk7F10D024()
{
    return &m_aEntries[m_iCount++];
}

void TUnk7F10C694::Unk7F10C718(void *a_pUnk)
{
    Unk7F10D024()->m_pUnk0 = a_pUnk;
    Unk7F10C924();
}

const TVector4 *TUnk7F10C694::Unk7F10C754(void *a_pUnk)
{
    for (TINT i = 0; i < GetCount(); i++) {
        if (m_aEntries[i].m_pUnk0 == a_pUnk)
            return &m_aEntries[i].m_vUnk10;
    }
    return &TVector4::VEC_ZERO;
}

void TUnk7F10C694::Unk7F10C860()
{
    for (TINT i = 0; i < GetCount(); i++)
        m_aEntries[i].m_pUnk0 = TNULL;
    Unk7F10D19C();
}

TBOOL TUnk7F10C694::Unk7F10C8BC(void *a_pUnk)
{
    for (TINT i = 0; i < GetCount(); i++) {
        if (m_aEntries[i].m_pUnk0 == a_pUnk)
            return TTRUE;
    }
    return TFALSE;
}

void TUnk7F10C694::Unk7F10D020()
{
}

TBOOL TUnk7F10C694Filter::Unk6(void *a_pUnk)
{
    return m_pUnk4 == a_pUnk;
}
