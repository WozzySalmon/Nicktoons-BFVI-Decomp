// Seeded unit game/Unk7F0D2C6C.cpp (remaining functions are still original bytes).

#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/Defines.h"
#include "toshi/TObject.h"

struct TUnk80135560Inner {
    TUINT8 m_aUnk00[0x48];
    TFLOAT m_fUnk48;
    TFLOAT m_fUnk4C;
    TFLOAT m_fUnk50;
};

struct TUnk80135560 {
    TUINT8 m_aUnk00[0x350];
    TUnk80135560Inner *m_pUnk350;
};

extern TUnk80135560 *lbl_80135560 __asm__("lbl_80135560");
struct TUnk7F0D2C6CAd908 {
    void *m_pUnk00;
    TINT m_iUnk04;
    TUINT8 m_aUnk08[0x38];
};
extern TUnk7F0D2C6CAd908 lbl_800AD908 __asm__("lbl_800AD908");

struct TScheduleTask {
    TINT m_iTask;
    TFLOAT m_fTime;
};

struct TScheduleEntry {
    const TScheduleTask *m_pTasks;
    TINT m_iNumTasks;
    TINT m_iUnk8;
    const TCHAR *m_pName;

    void Set(TINT a_iId, const TScheduleTask *a_pTasks, TINT a_iNumTasks, TINT a_iUnk8, const TCHAR *a_pName) __asm__("fn_7F161D44");
};

class TScheduleTable {
public:
    TINT m_iBase;
    TScheduleEntry m_aEntries[10];

    TScheduleTable() : m_iBase(-1) {}

    TScheduleEntry *Get(TINT a_iId) { return &m_aEntries[a_iId - m_iBase]; }
};

TScheduleTable lbl_800CD530 __asm__("lbl_800CD530");

class ACharEntity : public TObject {
public:
    virtual ~ACharEntity();
    virtual void UnkSlot4() = 0;
    virtual void UnkSlot5() = 0;
    virtual void UnkSlot6() = 0;
    virtual void UnkSlot7() = 0;
    virtual void UnkSlot8() = 0;
    virtual void UnkSlot9() = 0;
    virtual void UnkSlot10() = 0;
    virtual void UnkSlot11() = 0;
    virtual void UnkSlot12() = 0;
    virtual void UnkSlot13() = 0;
    virtual void UnkSlot14() = 0;
    virtual void UnkSlot15() = 0;
    virtual void UnkSlot16() = 0;
    virtual void UnkSlot17() = 0;
    virtual void UnkSlot18() = 0;
    virtual void UnkSlot19() = 0;
    virtual void UnkSlot20() = 0;
    virtual void UnkSlot21() = 0;
    virtual void UnkSlot22() = 0;
    virtual void UnkSlot23() = 0;
    virtual void UnkSlot24() = 0;
    virtual void UnkSlot25() = 0;
    virtual void UnkSlot26() = 0;
    virtual void UnkSlot27() = 0;
    virtual void UnkSlot28() = 0;
    virtual void UnkSlot29() = 0;
    virtual void UnkSlot30() = 0;
    virtual void UnkSlot31() = 0;
    virtual void UnkSlot32() = 0;
    virtual void UnkSlot33() = 0;
    virtual void UnkSlot34() = 0;
    virtual void UnkSlot35() = 0;
    virtual void UnkSlot36() = 0;
    virtual void UnkSlot37() = 0;
    virtual void UnkSlot38() = 0;
    virtual void UnkSlot39() = 0;
    virtual void *UnkSlot40() = 0;
};

class TUnkRootData {
public:
    ACharEntity *m_pOwner;
    TINT m_uiUnk04;
};

class TUnk7F0C4B38 : public TUnkRootData {
public:
    virtual ~TUnk7F0C4B38();
    virtual void UnkSlot1() __asm__("Unk7F0C4B8C__12TUnk7F0C4B38");
    virtual void UnkSlot2() __asm__("Unk7F0C4B90__12TUnk7F0C4B38");
    virtual TBOOL UnkSlot3() __asm__("fn_7F0C4B94");
    virtual void UnkSlot4() __asm__("Unk7F0C4B9C__12TUnk7F0C4B38");
};

class TUnk7F1603B0 : public TUnk7F0C4B38 {
public:
    TUnk7F1603B0() __asm__("fn_7F1603B0");
    virtual ~TUnk7F1603B0();
    virtual void UnkSlot1() __asm__("fn_7F160544");
    virtual void UnkSlot2() __asm__("fn_7F1604B0");
    virtual TScheduleEntry *UnkSlot5(TINT a_iId) __asm__("fn_7F16157C");
    virtual void UnkSlot6(void *a_pUnk) __asm__("fn_7F161234");
    virtual void UnkSlot7() __asm__("fn_7F161390");
    virtual TBOOL UnkSlot8(TINT a_iState) __asm__("fn_7F160608");
    virtual void UnkSlot9() __asm__("fn_7F160AF8");
    virtual void UnkSlot10(TINT a_i) __asm__("fn_7F160F58");
    virtual void UnkSlot11(TINT a_i) __asm__("fn_7F16100C");
    virtual TFLOAT UnkSlot12() = 0;
    virtual TFLOAT UnkSlot13() = 0;
    virtual TFLOAT UnkSlot14() = 0;
    virtual void UnkSlot15(TINT a_i) = 0;

    TUINT8 m_aUnk0C[0x40 - 0x0C];
};

class TUnk7F0DDC88Base : public TUnk7F1603B0 {
public:
    TUnk7F0DDC88Base();
    virtual ~TUnk7F0DDC88Base();
    virtual TBOOL UnkSlot3() __asm__("fn_7F0D4328");
    virtual TScheduleEntry *UnkSlot5(TINT a_iId) __asm__("fn_7F0D429C");
    virtual void UnkSlot6(void *a_pUnk) __asm__("fn_7F0D41F4");
    virtual TBOOL UnkSlot8(TINT a_iState) __asm__("fn_7F0D2F14");
    virtual void UnkSlot9() __asm__("fn_7F0D3638");
    virtual void UnkSlot10(TINT a_i) __asm__("fn_7F0D3E94");
    virtual void UnkSlot11(TINT a_i) __asm__("fn_7F0D3F6C");
    virtual TFLOAT UnkSlot12() __asm__("fn_7F0D41C4");
    virtual TFLOAT UnkSlot13() __asm__("fn_7F0D41D4");
    virtual TFLOAT UnkSlot14() __asm__("fn_7F0D41E4");
    virtual void UnkSlot15(TINT a_i) __asm__("fn_7F0D4188");

    ACharEntity *Unk7F0D41BC() const __asm__("fn_7F0D41BC");

    void *m_pUnk40;
    TINT m_iUnk44;
    TINT m_iUnk48;
};

TUnk7F0DDC88Base::TUnk7F0DDC88Base()
    : TUnk7F1603B0()
{
    m_pUnk40 = TNULL;
    m_iUnk48 = 0;
    m_pUnk40 = Unk7F0D41BC()->UnkSlot40();
}

TUnk7F0DDC88Base::~TUnk7F0DDC88Base() {}

ACharEntity *TUnk7F0DDC88Base::Unk7F0D41BC() const { return m_pOwner; }

TBOOL TUnk7F0DDC88Base::UnkSlot3()
{
    return lbl_800AD908.m_pUnk00 == TNULL && m_uiUnk04 != 0;
}

TScheduleEntry *TUnk7F0DDC88Base::UnkSlot5(TINT a_iId)
{
    TBOOL bInRange = TFALSE;
    if (a_iId >= lbl_800CD530.m_iBase)
        bInRange = a_iId < lbl_800CD530.m_iBase + 10;
    if (bInRange)
        return &lbl_800CD530.m_aEntries[a_iId - lbl_800CD530.m_iBase];
    return TUnk7F1603B0::UnkSlot5(a_iId);
}

TFLOAT TUnk7F0DDC88Base::UnkSlot12()
{
    return lbl_80135560->m_pUnk350->m_fUnk48;
}

TFLOAT TUnk7F0DDC88Base::UnkSlot13()
{
    return lbl_80135560->m_pUnk350->m_fUnk4C;
}

TFLOAT TUnk7F0DDC88Base::UnkSlot14()
{
    return lbl_80135560->m_pUnk350->m_fUnk50;
}

void TUnk7F0DDC88Base::UnkSlot15(TINT a_i)
{
    UnkSlot10(a_i);
}
