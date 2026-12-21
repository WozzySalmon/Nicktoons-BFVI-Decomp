// Stub written by tools/gen_class_stubs.py: only the registration of
// class ATerrainSection: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"
#include "toshi/T2Vector.h"
#include "toshi/T2DList.h"
#include "toshi/TString8.h"

extern TUINT8 lbl_8007C404[];

extern TINT lbl_801352FC;
extern TINT lbl_801352E8;

class TUnk7F086FC8List {
public:
    void Unk7F086FC8() __asm__("fn_7F086FC8");
    T2GenericDList::Node *Unk7F086F94();

    T2GenericDList::Node m_oRoot;
};

class TUnk7F086D6C {
public:
    TUINT8 m_aUnk00[4];
    TUnk7F086FC8List m_oUnk04;

    void Unk7F086DB0();
};

class TUnk7F087060 {
public:
    ~TUnk7F087060();
};

class TUnk7F18EC00 {
public:
    TUINT8 m_aUnk00[0x14c];
    TINT m_iUnk14C;

    const TCHAR *Unk7F0879DC();
    TINT Unk7F087A40();
    const TCHAR *Unk7F087960(TINT a_iValue) __asm__("fn_7F087960");
    TINT Unk7F087A00(TINT a_iValue) __asm__("fn_7F087A00");
};

class TUnk7F0A79E0 {
public:
    TINT m_iUnk00;
    TINT m_iUnk04;
    TINT m_iUnk08;
    TINT m_iUnk0C;
    TINT m_iUnk10;
    TINT m_iUnk14;
    TINT m_iUnk18;

    void Unk7F0A7A10() __asm__("Unk7F0A7A10__12TUnk7F0A79E0");
};

class TUnk7F086C1CDataEntry {
public:
    TUINT8 m_aUnk00[0xc];
    const TCHAR *m_pName;
    TUINT8 m_aUnk10[8];
};

class TUnk7F086C1CData {
public:
    TUINT8 m_aUnk00[8];
    TUnk7F086C1CDataEntry *m_pEntries;
};

class TUnk7F087BD0Entry {
public:
    TINT m_iUnk00;
    TINT m_iUnk04;
    TUINT8 m_aUnk08[0x14];
};

class TUnk7F087BD0 {
public:
    void Unk7F087BD0();

    TINT m_iUnk00;
    TUINT8 m_aUnk04[8];
    TUnk7F087BD0Entry *m_pEntries;
};

class TUnk7F08B6C0Entry {
public:
    TINT m_iUnk00;
    TINT m_iUnk04;
    const TCHAR *m_pUnk08;
    const TCHAR *m_pUnk0C;
    const TCHAR *m_pUnk10;
    const TCHAR *m_pUnk14;
    TINT m_iUnk18;
    TINT m_iUnk1C;
    TINT m_iUnk20;
    TINT m_iUnk24;
};

class TUnk7F08B6C0Data {
public:
    TINT m_iUnk00;
    TUnk7F08B6C0Entry m_aEntries[8];
};

class TUnk7F089C1CDataEntry {
public:
    TUINT8 m_aUnk00[0x1c];
};

class TUnk7F089C1CData {
public:
    TINT m_iUnk00;
    TINT m_iUnk04;
    TUnk7F089C1CDataEntry *m_pEntries;
};

class TUnk7F07A97C {
public:
    virtual TINT Unk0() __asm__("Unk0__12TUnk7F07A97C");
    virtual TINT Unk1() __asm__("Unk1__12TUnk7F07A97C");
    virtual TINT Unk2() __asm__("Unk2__12TUnk7F07A97C");
    virtual TINT Unk3(void *a_pUnk) __asm__("Unk3__12TUnk7F07A97C");
    virtual TINT Unk4() __asm__("fn_7F07A99C");
    virtual void Unk5() __asm__("Unk5__12TUnk7F07A97C");
    virtual TBOOL Unk6() = 0;
    virtual void Unk7() __asm__("Unk7__12TUnk7F07A97C");
};

class TUnk7F089F70 {
public:
    void Unk7F089F70(TINT a_iValue);
    TINT Unk7F089FD4();
    void Unk7F08A040() __asm__("fn_7F08A040");

    TUINT8 m_aUnk000[0x144];
    TUnk7F086C1CData *m_pUnk144;
    TUINT8 m_aUnk148[0x288 - 0x148];
    TUnk7F089C1CData *m_pUnk288;
    TUINT8 m_aUnk28C[0x3d4 - 0x28c];
    TUnk7F08B6C0Data *m_pUnk3D4;
    TINT m_iUnk3D8;
    TUINT8 m_aUnk3DC[8];
    TUnk7F0A79E0 m_oUnk3E4;
    TString8 m_oUnk400;
    TString8 m_oUnk40C;
    TString8 m_oUnk418;
    TINT m_iUnk424;
    TINT m_iUnk428;
};

class TUnk7F086C1C : public TUnk7F089F70 {
public:
    void Unk7F0882F0();
    const TCHAR *Unk7F088DDC();
    void Unk7F089C1C(TINT a_iValue);
    void Unk7F08A230();
    void Unk7F08A2F8();
    void Unk7F08AAC8() __asm__("fn_7F08AAC8");
    TINT Unk7F08B6C0(TINT a_iValue);
    void Unk7F08BAE8();

    TINT m_iUnk42C;
    TUINT8 m_aUnk430[0x498 - 0x430];
};

class TUnk7F086D28 {
public:
    TBOOL Unk7F086CEC();
};

class TUnk80074360 {
public:
    virtual void Unk0();
    virtual void Unk1();
    virtual void Unk2();
};

extern TUINT8 lbl_800ADA48[] __asm__("lbl_800ADA48");

class TUnk7F08C688Flag {
public:
    TUINT8 m_aUnk00[0x1c];
    TUINT8 m_uiUnk1C;
};

class TUnk7F08C688Holder {
public:
    TUnk7F08C688Flag *m_pFlag;
};

class TUnk7F08C688 {
public:
    TUINT8 m_aUnk00[0x10];
    TUnk7F08C688Holder *m_pHolder;

    void Unk7F08C688();
};




class TUnk7F086EB4 {
public:
    void Unk7F087058(void *a_pPtr);
    void *m_pUnk00;
};

class TUnk7F08C21C {
public:
    void Unk7F08C310();
};

class TUnk7F08C450 {
public:
    void Unk7F08C44C();
};

class TUnk7F08DBB0 {
public:
    TINT Unk7F08DBB0();
    TINT Unk7F08DBB8();
};

class ATerrainSection {
    TDECLARE_CLASS();

public:
    void Unk7F08EA48(TINT a_iValue);

    TUINT8 m_aUnk[0x174];
    TINT m_iUnk174;
    TUINT8 m_aUnk178[4];
};

TDEFINE_CLASS_EXTERN(ATerrainSection, TObject, 0x0, 16);

void *Unk7F086C60() { return lbl_8007C404; }

void ATerrainSection::Unk7F08EA48(TINT a_iValue)
{
    m_iUnk174 = a_iValue;
}

TBOOL TUnk7F086D28::Unk7F086CEC() { return TFALSE; }

void TUnk7F086EB4::Unk7F087058(void *a_pPtr) { m_pUnk00 = a_pPtr; }

void TUnk7F089F70::Unk7F089F70(TINT a_iValue) { m_iUnk428 = a_iValue; }
TINT TUnk7F089F70::Unk7F089FD4() { return m_iUnk428; }

T2GenericDList::Node *TUnk7F086FC8List::Unk7F086F94()
{
    T2GenericDList::Node *pNode = m_oRoot.m_pNext;
    pNode->Remove();
    return pNode;
}

void TUnk7F087BD0::Unk7F087BD0()
{
    for (TINT i = 0; i < m_iUnk00; i++)
        m_pEntries[i].m_iUnk04 = 0;
}

void Unk7F08802C()
{
    reinterpret_cast<TUnk80074360 *>(lbl_800ADA48)->Unk1();
}

void Unk7F088068()
{
    reinterpret_cast<TUnk80074360 *>(lbl_800ADA48)->Unk2();
}

void TUnk7F08C21C::Unk7F08C310() {}

void TUnk7F08C450::Unk7F08C44C() {}

TINT TUnk7F08DBB0::Unk7F08DBB0() { return -1; }
TINT TUnk7F08DBB0::Unk7F08DBB8() { return lbl_801352FC; }

void TUnk7F086D6C::Unk7F086DB0()
{
    m_oUnk04.Unk7F086FC8();
}

TUnk7F087060::~TUnk7F087060() {}

const TCHAR *TUnk7F18EC00::Unk7F0879DC()
{
    return Unk7F087960(m_iUnk14C);
}

TINT TUnk7F18EC00::Unk7F087A40()
{
    return Unk7F087A00(m_iUnk14C);
}

void TUnk7F086C1C::Unk7F0882F0()
{
    m_oUnk3E4.Unk7F0A7A10();
}

const TCHAR *TUnk7F086C1C::Unk7F088DDC()
{
    return m_pUnk144->m_pEntries[m_iUnk3D8].m_pName;
}

void TUnk7F086C1C::Unk7F08A230()
{
    Unk7F08AAC8();
}

void TUnk7F086C1C::Unk7F089C1C(TINT a_iValue)
{
    Unk7F08A040();
    m_pUnk288->m_iUnk04 = a_iValue;
}


void TUnk7F086C1C::Unk7F08A2F8()
{
    Unk7F08AAC8();
    m_iUnk424 = 0;
}

TINT TUnk7F086C1C::Unk7F08B6C0(TINT a_iValue)
{
    for (TINT i = 0; i < 8; i++)
    {
        if (m_pUnk3D4->m_aEntries[i].m_iUnk04 == a_iValue)
            return m_pUnk3D4->m_aEntries[i].m_iUnk00;
    }
    return -1;
}

void TUnk7F086C1C::Unk7F08BAE8()
{
    static_cast<TUnk7F089F70 *>(this)->Unk7F089F70(0);
    m_iUnk42C = 0;
}

void Unk7F08C204()
{
    if (lbl_801352E8 <= 3)
        lbl_801352E8++;
}

void TUnk7F08C688::Unk7F08C688()
{
    m_pHolder->m_pFlag->m_uiUnk1C |= 8;
}

template <>
void T2Vector<void *, 4>::PushBack(void *const &a_rItem)
{
    m_aItems[m_iNumElements] = a_rItem;
    m_iNumElements++;
}
