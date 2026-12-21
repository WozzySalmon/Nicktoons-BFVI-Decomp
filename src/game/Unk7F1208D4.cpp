// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropInteractable: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"
#include "toshi/T2DynamicVector.h"

class AProp {
public:
    static TClass ms_oClass;
};

class TUnk7F122E38 {
public:
    TUINT8 m_aUnk[0x22];
    TUINT8 m_ucUnk22;
};

struct TUnk7F1208D4Flags {
    TUINT32 m_uiFlags;

    TBOOL IsSet(TUINT32 a_uiMask) const
    {
        TBOOL bSet = TTRUE;
        if (!(m_uiFlags & a_uiMask))
            bSet = TFALSE;
        return bSet;
    }
};

class APropInteractable : public TObject {
    TDECLARE_CLASS();

public:
    APropInteractable() __asm__("fn_7F120944");

    virtual void Unk7F122E38(TBOOL a_bUnk);
    virtual TBOOL Unk7F123A90();
    virtual TFLOAT Unk7F1236F4();
    virtual TBOOL Unk7F123A98();
    virtual TBOOL Unk7F1238E4();
    virtual TBOOL Unk7F123AB8();
    void Unk7F12390C(TINT a_iUnk);

    TBOOL Unk7F123730() __asm__("fn_7F123730");
    void Unk7F1232C0() __asm__("fn_7F1232C0");

    TUINT8 m_aUnk04[0x64];
    TFLOAT m_fUnk68;
    TUINT8 m_aUnk6C[0xD8];
    TUnk7F1208D4Flags m_oFlags144;
    TUINT8 m_aUnk148[0x8];
    TINT m_iUnk150;
    TUINT8 m_aUnk154[0x10];
    TINT m_iUnk164;
    TINT m_iUnk168;
    TUINT8 m_aUnk16C[0x80];
    TFLOAT m_fUnk1EC;
    TUINT8 m_aUnk1F0[0x1CC];
    TINT m_iUnk3BC;
    TUINT8 m_aUnk3C0[0x8];
    TUnk7F122E38 *m_pUnk3C8;
    TUINT8 *m_pUnk3CC;
};

TClass *APropInteractable::GetClass() const { return &ms_oClass; }
TObject *APropInteractable::CreateTObject() { return (TObject *)new APropInteractable(); }
TObject *APropInteractable::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropInteractable(); }
void APropInteractable::InitialiseClass() {}
void APropInteractable::DeinitialiseClass() {}

void fn_7F0CC2B0(APropInteractable *a_pThis, TBOOL a_bUnk) __asm__("fn_7F0CC2B0");
TBOOL fn_7F0C22DC(APropInteractable *a_pThis) __asm__("fn_7F0C22DC");

void APropInteractable::Unk7F122E38(TBOOL a_bUnk)
{
    fn_7F0CC2B0(this, a_bUnk);
    if (m_pUnk3C8 != TNULL) {
        if (a_bUnk)
            m_pUnk3C8->m_ucUnk22 |= 0x2;
        else
            m_pUnk3C8->m_ucUnk22 &= ~0x2;
    }
}

TFLOAT APropInteractable::Unk7F1236F4()
{
    if (m_oFlags144.IsSet(0x1))
        return m_fUnk68 + 0.3f;
    return 2.5f;
}

TBOOL APropInteractable::Unk7F1238E4()
{
    m_iUnk3BC = 1;
    return fn_7F0C22DC(this);
}

void APropInteractable::Unk7F12390C(TINT a_iUnk)
{
    if (m_iUnk150 == -1) {
        Unk7F1232C0();
    } else {
        m_iUnk168 = 1;
        m_fUnk1EC = 0.0f;
        m_iUnk164 = a_iUnk;
    }
}

template void T2DynamicVector<const TClass *>::Clear();
template TBOOL T2DynamicVector<const TClass *>::IsEmpty() const;
template TINT T2DynamicVector<const TClass *>::Size() const;

TClass APropInteractable::ms_oClass("APropInteractable", &AProp::ms_oClass, APropInteractable::CreateTObject, APropInteractable::CreateTObjectInPlace,
                       APropInteractable::InitialiseClass, APropInteractable::DeinitialiseClass, 0x10000,
                       sizeof(APropInteractable), 16);

inline TBOOL APropInteractable::Unk7F123A90()
{
    return TTRUE;
}

inline TBOOL APropInteractable::Unk7F123A98()
{
    return Unk7F123730();
}

inline TBOOL APropInteractable::Unk7F123AB8()
{
    return Unk7F123730();
}
