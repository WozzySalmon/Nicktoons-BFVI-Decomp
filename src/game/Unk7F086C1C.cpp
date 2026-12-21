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
#include "toshi/T2SList.h"
#include "toshi/TString8.h"
#include "toshi/TManagedModel.h"
#include "toshi/TTRB.h"

extern TUINT8 lbl_8007C404[];

extern const TCHAR lbl_8005416C[];
extern const TCHAR lbl_8005429C[];
extern const TCHAR lbl_8005446C[];

extern TINT lbl_801352FC;
extern TINT lbl_801352E8;

extern TMemory::MemBlock *lbl_801361A0;

class TUnk7F087668;
extern TUnk7F087668 *lbl_801352C0;

class TUnk7F087270;

class TUnk7F086FC8List {
public:
    void Unk7F086FC8() __asm__("fn_7F086FC8");
    T2GenericDList::Node *Unk7F086F94();
    void Unk7F08701C(T2GenericDList::Node *a_pNode);

    T2GenericDList::Node m_oRoot;
};

class TUnk7F086D6C {
public:
    TUINT8 m_aUnk00[4];
    TUnk7F086FC8List m_oUnk04;

    void Unk7F086DB0();
    TUnk7F087270 *Unk7F086DD4(TTRB *a_pTRB, const TCHAR *a_szName);
};

class TUnk7F087060 {
public:
    ~TUnk7F087060();
};

class TUnk7F087270 : public T2GenericDList::Node {
public:
    TUnk7F087270() __asm__("fn_7F087270");
    ~TUnk7F087270();
    TBOOL Unk7F0873FC(TTRB *a_pTRB) __asm__("fn_7F0873FC");

    TString8 m_oStr08;
    TINT m_iUnk14;
    TUINT8 m_aUnk18[8];
    TTRB m_oUnk20;
};

class TUnk7F087668 {
public:
    TUnk7F087668(const TCHAR *a_szPath);

    void *m_pUnk00;
    void *m_pLocaleStrings;
    TTRB *m_pTRB;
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

class AInGameState {
public:
    static TClass ms_oClass;
};

class TUnk7F08BDB0Arg {
public:
    TUINT8 m_aUnk00[0x10];
    const TCHAR *m_pUnk10;
};

class TUnk7F04640CManager {
public:
    TObject *fn_7F04640C() __asm__("fn_7F04640C");
    void fn_7F0460C0(void *a_pState) __asm__("fn_7F0460C0");
};

extern TUnk7F04640CManager *lbl_801351C8;

class ALoadLevelState {
public:
    ALoadLevelState(const TCHAR *a_szName) __asm__("fn_7F040300");
    TUINT8 m_aUnk00[0x4f0];
};

class AEndLevelWaitState {
public:
    AEndLevelWaitState() __asm__("fn_7F03DC5C");
    void Unk7F03DEC4(TINT a_iUnk) __asm__("Unk7F03DEC4__18AEndLevelWaitStatei");
    void Unk7F03DED4(const TCHAR *a_szName, TINT a_iFlag) __asm__("Unk7F03DED4__18AEndLevelWaitStatePCci");
    TUINT8 m_aUnk00[0x400];
};

class TUnk7F08CDD8Host {
public:
    TINT Unk7F08CDD8() __asm__("fn_7F08CDD8");
};

extern TUnk7F08CDD8Host *lbl_801352EC;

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
    void Unk7F08BDB0(TUnk7F08BDB0Arg *a_pArg, TINT a_iValue);
    void Unk7F088770(TString8 &a_rString, TINT a_iValue);
    void Unk7F087DE8();
    void Unk7F0894AC(TString8 &a_rString, TINT a_iValue) __asm__("fn_7F0894AC");
    void Unk7F0897B8() __asm__("fn_7F0897B8");
    void Unk7F08BC3C(const TCHAR *a_szName, TINT a_iValue) __asm__("fn_7F08BC3C");
    void Unk7F08BF9C(TString8 &a_rString) __asm__("fn_7F08BF9C");
    void Unk7F08C1B0() __asm__("fn_7F08C1B0");

    TINT m_iUnk42C;
    TUINT8 m_aUnk430[0x494 - 0x430];
    TINT m_iUnk494;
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

class TUnk7F18239C {
public:
    TUnk7F18239C() __asm__("fn_7F18239C");

    TUINT8 m_aUnk00[0x3c];
};

class TUnk7F081F48 {
public:
    TUnk7F081F48() __asm__("fn_7F081F48");

    TUINT8 m_aUnk00[0x50];
};

class TUnk7F082750 {
public:
    TUnk7F082750(TObject *a_pOwner, TINT a_iUnk, TINT a_iFlags) __asm__("fn_7F082750");

    TUINT8 m_aUnk00[0xd0];
};

class ATerrainSection : public TObject, public T2SList<ATerrainSection>::Node {
    TDECLARE_CLASS();

public:
    ATerrainSection();
    virtual ~ATerrainSection();
    void Unk7F08EA48(TINT a_iValue);

    TManagedModel m_oUnk08;
    TINT m_iUnk0C;
    TUnk7F18239C m_oUnk10;
    TINT m_iUnk4C;
    TUnk7F081F48 m_oUnk50;
    TUnk7F082750 m_oUnkA0;
    TUINT8 m_uiUnk170;
    TINT m_iUnk174;
    TUINT8 m_aUnk178[8];
};

inline ATerrainSection::ATerrainSection()
    : m_iUnk0C(0), m_iUnk4C(0), m_oUnkA0(this, 0, -1), m_uiUnk170(0), m_iUnk174(0)
{
}

TDEFINE_CLASS_EXTERN(ATerrainSection, TObject, 0x0, 16);

TObject *ATerrainSection::CreateTObject() { return (TObject *)new ATerrainSection(); }
TObject *ATerrainSection::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ATerrainSection(); }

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

TUnk7F087668::TUnk7F087668(const TCHAR *a_szPath)
{
    lbl_801352C0 = this;
    m_pTRB = new TTRB();
    if (m_pTRB->Load(a_szPath, 0) != 0)
        delete m_pTRB;
    m_pLocaleStrings = m_pTRB->GetSymbolAddress(lbl_8005416C);
}

void TUnk7F086FC8List::Unk7F08701C(T2GenericDList::Node *a_pNode)
{
    a_pNode->InsertBefore(&m_oRoot);
}

TUnk7F087270 *TUnk7F086D6C::Unk7F086DD4(TTRB *a_pTRB, const TCHAR *a_szName)
{
    TUnk7F087270 *pEntry = new TUnk7F087270();
    pEntry->m_oStr08 = a_szName;
    if (!pEntry->Unk7F0873FC(a_pTRB)) {
        delete pEntry;
        pEntry = TNULL;
    }
    m_oUnk04.Unk7F08701C(pEntry);
    return pEntry;
}

void TUnk7F086C1C::Unk7F08BDB0(TUnk7F08BDB0Arg *a_pArg, TINT a_iValue)
{
    if (a_iValue == 1) {
        if (lbl_801351C8->fn_7F04640C()->IsA(&AInGameState::ms_oClass)) {
            Unk7F0897B8();
            return;
        }
    }
    ALoadLevelState *pState = new (lbl_801361A0) ALoadLevelState(a_pArg->m_pUnk10);
    lbl_801351C8->fn_7F0460C0(pState);
}

void TUnk7F086C1C::Unk7F088770(TString8 &a_rString, TINT a_iValue)
{
    Unk7F08BF9C(a_rString);
    if (lbl_801352EC->Unk7F08CDD8() == 0) {
        AEndLevelWaitState *pState = new (lbl_801361A0) AEndLevelWaitState();
        pState->Unk7F03DEC4(2);
        pState->Unk7F03DED4(a_rString.m_pBuffer, a_iValue);
        lbl_801351C8->fn_7F0460C0(pState);
    } else {
        Unk7F08BC3C(a_rString.m_pBuffer, a_iValue);
    }
}

void TUnk7F086C1C::Unk7F087DE8()
{
    if (m_iUnk494 != 0)
        return;
    Unk7F08C1B0();
    if (m_oUnk418.Length() <= 0)
        return;
    if (lbl_801351C8->fn_7F04640C()->IsA(&AInGameState::ms_oClass)) {
        Unk7F0894AC(m_oUnk418, 0);
        m_oUnk418 = lbl_8005429C;
    }
}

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
