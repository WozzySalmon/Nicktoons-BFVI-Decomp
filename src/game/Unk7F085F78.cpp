// Stub written by tools/gen_class_stubs.py: only the registration of
// class AOBBTests: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

void RemoveNode(void *a_pNode) __asm__("Remove__Q214T2GenericDList4Node");

class TUnk7F082750 {
public:
    virtual ~TUnk7F082750();

    TUINT8 m_aUnk[0xC0];
};

class TUnk7F07A97C {
public:
    virtual TINT Unk0() __asm__("fn_7F07A97C");
    virtual TINT Unk1() __asm__("fn_7F07A984");
    virtual TINT Unk2() __asm__("fn_7F07A98C");
    virtual TINT Unk3() __asm__("fn_7F07A994");
    virtual TINT Unk4() __asm__("fn_7F07A99C");
    virtual void Unk5() __asm__("fn_7F07A9A4");
    virtual TBOOL Unk6(void *a_pUnk) = 0;
    virtual void Unk7() __asm__("fn_7F07A9A8");
};

class TUnk7F086BAC : public TUnk7F07A97C {
public:
    virtual TBOOL Unk6(void *a_pUnk);

    void *m_pUnk4;
};

class AOBBTests : public TObject {
    TDECLARE_CLASS();

public:
    AOBBTests() __asm__("fn_7F085FE8");
    virtual ~AOBBTests();

    TUnk7F082750 *m_pUnk;
};

TClass *AOBBTests::GetClass() const { return &ms_oClass; }
TObject *AOBBTests::CreateTObject() { return (TObject *)new AOBBTests(); }
TObject *AOBBTests::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AOBBTests(); }
void AOBBTests::InitialiseClass() {}
void AOBBTests::DeinitialiseClass() {}
AOBBTests::~AOBBTests()
{
    RemoveNode(m_pUnk);
    delete m_pUnk;
}
TClass AOBBTests::ms_oClass("AOBBTests", &TObject::ms_oClass, AOBBTests::CreateTObject, AOBBTests::CreateTObjectInPlace,
                       AOBBTests::InitialiseClass, AOBBTests::DeinitialiseClass, 0x0,
                       sizeof(AOBBTests), 4);

TBOOL TUnk7F086BAC::Unk6(void *a_pUnk)
{
    return a_pUnk != m_pUnk4;
}
