// Stub written by tools/gen_class_stubs.py: only the registration of
// class ATrophyViewerState: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"
#include "toshi/T2DList.h"

class AGameState {
public:
    static TClass ms_oClass;
    virtual void OnRemoval() __asm__("fn_7F0455CC");

    TUINT8 m_aUnk[0x28];
};

class TUnk7F18BD34Node : public T2GenericDList::Node {
public:
    virtual ~TUnk7F18BD34Node();
};

class TUnk7F18BD34 : public TUnk7F18BD34Node {
public:
    void Unk7F18BD10() __asm__("fn_7F18BD10");

    TUINT32 m_uiUnk0C;
    TUINT8 m_aUnk10[0x44];
};

class TUnk7F008A70 {
public:
    TUINT8 m_aUnk[0x20];
};

struct TUnk7F0526ECEntry {
    TINT m_iUnk0;
    TINT m_iUnk4;
    TUnk7F18BD34 *m_pUnk8;
};

class TUnk801350BC {
public:
    void Unk7F0128C0() __asm__("fn_7F0128C0");
    void Unk7F01276C(TFLOAT a_fValue) __asm__("fn_7F01276C");
};

class TUnk800AD55C {
public:
    void fn_7F004CA0(TINT a_iValue) __asm__("fn_7F004CA0");

    TUINT8 m_aUnk[0x40];
};

struct TUnk8 {
    TUnk8(TINT a_iUnk0, TINT a_iUnk4)
        : m_iUnk0(a_iUnk0), m_iUnk4(a_iUnk4) {}

    TINT m_iUnk0;
    TINT m_iUnk4;
};

struct TUnk7F005200 {
    TUINT8 m_aUnk[0x138];
    TUnk8 m_oUnk138;
};

class ATrophyViewerState : public AGameState {
    TDECLARE_CLASS();

public:
    ATrophyViewerState() __asm__("fn_7F05275C");
    virtual void OnRemoval();

    TUINT8 m_aUnk2C[8];
    TUnk7F18BD34 *m_pUnk34;
    TUnk7F18BD34 *m_pUnk38;
    TUnk7F18BD34 m_oUnk3C;
    TUnk7F18BD34 *m_pUnk90;
    TUnk7F18BD34 *m_pUnk94;
    TUnk7F18BD34 *m_pUnk98;
    TUnk7F18BD34 *m_pUnk9C;
    TUnk7F18BD34 *m_pUnkA0;
    TUnk7F18BD34 *m_pUnkA4;
    TUnk7F18BD34 *m_pUnkA8;
    TUnk7F18BD34 *m_pUnkAC;
    TUnk7F0526ECEntry m_aUnkB0[4];
    TINT m_iUnkE0;
    TINT m_iUnkE4;
    TUnk7F008A70 m_oUnkE8;
    TFLOAT m_fUnk108;
};

extern TUnk801350BC *lbl_801350BC __asm__("lbl_801350BC");
extern TUnk800AD55C lbl_800AD55C __asm__("lbl_800AD55C");
extern TUnk7F005200 *lbl_80135098 __asm__("lbl_80135098");
extern TINT lbl_80135764 __asm__("lbl_80135764");

void Unk7F18C6E4(TINT a_iValue) __asm__("fn_7F18C6E4");

TClass *ATrophyViewerState::GetClass() const { return &ms_oClass; }
TObject *ATrophyViewerState::CreateTObject() { return (TObject *)new ATrophyViewerState(); }
TObject *ATrophyViewerState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ATrophyViewerState(); }
void ATrophyViewerState::InitialiseClass() {}
void ATrophyViewerState::DeinitialiseClass() {}
TClass ATrophyViewerState::ms_oClass("ATrophyViewerState", &AGameState::ms_oClass, ATrophyViewerState::CreateTObject, ATrophyViewerState::CreateTObjectInPlace,
                       ATrophyViewerState::InitialiseClass, ATrophyViewerState::DeinitialiseClass, 0x10000,
                       sizeof(ATrophyViewerState), 4);

void ATrophyViewerState::OnRemoval()
{
    lbl_801350BC->Unk7F0128C0();
    lbl_801350BC->Unk7F01276C(5.0f);

    for (TINT i = 0; i < 4; i++) {
        TUnk7F18BD34 *p = m_aUnkB0[i].m_pUnk8;
        p->Unk7F18BD10();
        p->m_uiUnk0C = 0;
    }

    {
        TUnk7F18BD34 *p = m_pUnk38;
        p->Unk7F18BD10();
        p->m_uiUnk0C = 0;
        delete m_pUnk38;
        m_pUnk38 = TNULL;
    }

    {
        TUnk7F18BD34 *p = m_pUnk34;
        p->Unk7F18BD10();
        p->m_uiUnk0C = 0;
        delete m_pUnk34;
        m_pUnk34 = TNULL;
    }

    {
        TUnk7F18BD34 *p = m_pUnk98;
        p->Unk7F18BD10();
        p->m_uiUnk0C = 0;
        delete m_pUnk98;
    }

    {
        TUnk7F18BD34 *p = m_pUnk9C;
        p->Unk7F18BD10();
        p->m_uiUnk0C = 0;
        delete m_pUnk9C;
    }

    {
        TUnk7F18BD34 *p = m_pUnk94;
        p->Unk7F18BD10();
        p->m_uiUnk0C = 0;
        delete m_pUnk94;
    }

    {
        TUnk7F18BD34 *p = m_pUnk90;
        p->Unk7F18BD10();
        p->m_uiUnk0C = 0;
        delete m_pUnk90;
    }

    {
        TUnk7F18BD34 *p = m_pUnkA4;
        p->Unk7F18BD10();
        p->m_uiUnk0C = 0;
        delete m_pUnkA4;
    }

    {
        TUnk7F18BD34 *p = m_pUnkA0;
        p->Unk7F18BD10();
        p->m_uiUnk0C = 0;
        delete m_pUnkA0;
    }

    {
        TUnk7F18BD34 *p = m_pUnkAC;
        p->Unk7F18BD10();
        p->m_uiUnk0C = 0;
        delete m_pUnkAC;
    }

    {
        TUnk7F18BD34 *p = m_pUnkA0;
        p->Unk7F18BD10();
        p->m_uiUnk0C = 0;
        delete m_pUnkA8;
    }

    lbl_800AD55C.fn_7F004CA0(0);
    Unk7F18C6E4(lbl_80135764 | 9);
    lbl_80135098->m_oUnk138 = TUnk8(0, 0);
    AGameState::OnRemoval();
}
