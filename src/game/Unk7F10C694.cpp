// Unit game/Unk7F10C694.cpp.

#include <new>
#include "toshi/Defines.h"
#include "toshi/TMemory.h"
#include "toshi/TVector4.h"

extern const TFLOAT lbl_80136CAC;
extern const TFLOAT lbl_80062310[6];
extern TFLOAT lbl_801362B8;

class TUnk7F10C694;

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
    void Unk7F10C860();
    void Unk7F10C924() __asm__("fn_7F10C924");
    void Unk7F10D19C() __asm__("fn_7F10D19C");
    void Unk7F10D020() __asm__("fn_7F10D020");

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
    virtual TBOOL Unk7F10D29C(void *a_pUnk);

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

void TUnk7F10C694::Unk7F10C860()
{
    for (TINT i = 0; i < GetCount(); i++)
        m_aEntries[i].m_pUnk0 = TNULL;
    Unk7F10D19C();
}

void TUnk7F10C694::Unk7F10D020()
{
}

TBOOL TUnk7F10C694Filter::Unk7F10D29C(void *a_pUnk)
{
    return m_pUnk4 == a_pUnk;
}
