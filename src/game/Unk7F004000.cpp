// Seeded unit game/Unk7F004000.cpp (remaining functions are still original bytes).

#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TApplication.h"
#include "toshi/TStringManager.h"
#include "toshi/TObject.h"
#include "toshi/TClass.h"
#include "game/TUnk801350BC.h"
#include "game/SaveLoad.h"
#include "game/TUnk7F081788.h"

class TUnk7F004000;

class TUnk80135148 {
public:
    TUINT8 m_aUnk00[0x14c];
    TINT m_iUnk14C;
};

class TUnk801350C0 {
public:
    void Unk7F013520(TINT a_iArg) __asm__("fn_7F013520");
};

extern TUnk80135148 *lbl_80135148 __asm__("lbl_80135148");
extern TINT lbl_80135764 __asm__("lbl_80135764");
extern TUnk801350BC *lbl_801350BC __asm__("lbl_801350BC");
extern TUnk801350C0 *lbl_801350C0 __asm__("lbl_801350C0");

class TUnk7F0ADD3C {
public:
    void Unk7F0ADFA8() __asm__("fn_7F0ADFA8");
    TUINT8 m_aUnk00[4];
    TINT m_iUnk4; // 0x4
};

class TUnk7F046B4D4StateMgr {
public:
    TObject *Unk7F04640C() __asm__("fn_7F04640C");
};

class TUnk801350D0 {
public:
    void Unk7F01B6A0() __asm__("fn_7F01B6A0");
};

extern TUnk7F046B4D4StateMgr *lbl_801351C8 __asm__("lbl_801351C8");
extern TUnk7F0ADD3C *lbl_801354F0 __asm__("lbl_801354F0");
extern TUnk801350D0 *lbl_801350D0 __asm__("_t10TSingleton1Z13ASoundManager.ms_pSingleton");

void fn_7F18C6E4(TINT a_iValue) __asm__("fn_7F18C6E4");
void fn_7F015B2C(TINT a_iArg1, TINT a_iArg2) __asm__("fn_7F015B2C");
void fn_7F0A86C8(TObject *a_pState) __asm__("CancelJob__11SaveLoadSKU");
void fn_8003B2E4() __asm__("fn_8003B2E4");
void fn_800259D8(TINT a_iArg) __asm__("fn_800259D8");
void fn_8002583C() __asm__("fn_8002583C");
void fn_800247D8() __asm__("fn_800247D8");
TINT fn_80022160() __asm__("fn_80022160");
void fn_7F1B1310() __asm__("fn_7F1B1310");
void fn_7F1ADBA4() __asm__("fn_7F1ADBA4");
void fn_8002A3C0() __asm__("fn_8002A3C0");
void fn_80018700(TINT a_iArg1, TINT a_iArg2, TINT a_iArg3) __asm__("fn_80018700");

// The game's application class.
class TUnk7F004000 : public TApplication {
public:
    void Unk7F004CA0(TINT a_iArg) __asm__("fn_7F004CA0");
    void Unk7F004D68(TINT a_iArgc, TCHAR **a_pszArgv) __asm__("fn_7F004D68");
    void Unk7F00412C(TBOOL a_bArg) __asm__("fn_7F00412C");

    TINT m_iUnk1C;      // 0x1c
    TUnk7F004000 *m_pUnk20; // 0x20
    TUINT8 *m_pUnk24;   // 0x24
    TUINT8 *m_pUnk28;   // 0x28
    TUINT8 *m_pUnk2C;   // 0x2c
    TUINT8 *m_pUnk30;   // 0x30
    TINT m_iUnk34;      // 0x34
    TINT m_iUnk38;      // 0x38
    TINT m_iUnk3C;      // 0x3c
    TFLOAT m_fUnk40;    // 0x40
    TFLOAT m_fUnk44;    // 0x44
    TINT m_iUnk48;      // 0x48
    TINT m_iUnk4C;      // 0x4c
    TINT m_iUnk50;      // 0x50
    TINT m_iUnk54;      // 0x54
    TINT m_iUnk58;      // 0x58
    TINT m_iUnk5C;      // 0x5c
    TINT m_iUnk60;      // 0x60
};

template <>
TINT T2Vector<TUnk7F07E208 *, 32>::Size() const
{
    return m_iNumElements;
}

template <>
TUnk7F081930Item *T2Vector<TUnk7F081930Item, 256>::PushBack()
{
    return &m_aItems[m_iNumElements++];
}

void TUnk7F004000::Unk7F004CA0(TINT a_iArg)
{
    m_iUnk38 = a_iArg;
    TBOOL bCreated = lbl_80135148 != TNULL;
    if (bCreated)
        lbl_80135148->m_iUnk14C = a_iArg;
    TINT iFlags = lbl_80135764;
    if (a_iArg == 0)
        iFlags |= 1;
    else
        iFlags &= ~1;
    if (a_iArg == 0)
        iFlags |= 8;
    else
        iFlags &= ~8;
    if (a_iArg == 0)
        iFlags |= 0x10;
    else
        iFlags &= ~0x10;
    fn_7F18C6E4(iFlags);
    lbl_801350BC->Unk7F0121C8(a_iArg, 0, 1.0f);
    lbl_801350C0->Unk7F013520(a_iArg);
    fn_7F015B2C(4, a_iArg);
    fn_7F015B2C(3, a_iArg);
}

void TUnk7F004000::Unk7F004D68(TINT a_iArgc, TCHAR **a_pszArgv)
{
    for (TINT i = 0; i < a_iArgc; i++) {
        if (!TStringManager::String8CompareNoCase(a_pszArgv[i], "-width") && i + 1 < a_iArgc) {
            m_iUnk4C = TStringManager::String8ToInt(a_pszArgv[i + 1]);
        } else if (!TStringManager::String8CompareNoCase(a_pszArgv[i], "-height") && i + 1 < a_iArgc) {
            m_iUnk50 = TStringManager::String8ToInt(a_pszArgv[i + 1]);
        } else if (!TStringManager::String8CompareNoCase(a_pszArgv[i], "-fullscreen")) {
            m_iUnk54 = 1;
        } else if (!TStringManager::String8CompareNoCase(a_pszArgv[i], "-leveleditor")) {
            m_iUnk58 = 1;
        } else if (!TStringManager::String8CompareNoCase(a_pszArgv[i], "-modelview")) {
            m_iUnk5C = 1;
        } else if (!TStringManager::String8CompareNoCase(a_pszArgv[i], "-fxview")) {
            m_iUnk60 = 1;
        }
    }
}

void TUnk7F004000::Unk7F00412C(TBOOL a_bArg)
{
    TBOOL bStateMgr = lbl_801351C8 != TNULL;
    if (bStateMgr && lbl_801351C8->Unk7F04640C()->IsA(&SaveLoad::ms_oClass) == TTRUE) {
        fn_7F0A86C8(lbl_801351C8->Unk7F04640C());
    } else {
        TBOOL bUnk = lbl_801354F0 != TNULL;
        if (bUnk) {
            TINT iState = lbl_801354F0->m_iUnk4;
            TBOOL bRun = (iState != 0 && iState != 5) ? TTRUE : TFALSE;
            if (bRun)
                lbl_801354F0->Unk7F0ADFA8();
        }
    }
    fn_8003B2E4();
    fn_800259D8(1);
    fn_8002583C();
    fn_800247D8();
    TBOOL bD0 = lbl_801350D0 != TNULL;
    if (bD0)
        lbl_801350D0->Unk7F01B6A0();
    TINT iResult = fn_80022160();
    switch (iResult) {
    case -1:
    case 4:
    case 5:
    case 6:
    case 11:
        break;
    default:
        fn_7F1B1310();
        fn_7F1ADBA4();
        break;
    }
    fn_8002A3C0();
    if (a_bArg)
        fn_80018700(1, 0, 1);
    else
        fn_80018700(0, 0, 0);
}
