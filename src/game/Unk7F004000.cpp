// Seeded unit game/Unk7F004000.cpp (remaining functions are still original bytes).

#include <new>
#include "game/ASimpleVOManager.h"
#include "game/AAutosaveManager.h"
#include "toshi/TTextureNames.h"
#include "game/AApplication.h"
#include "toshi/TStringManager.h"
#include "toshi/TObject.h"
#include "toshi/TClass.h"
#include "game/TUnk801350BC.h"
#include "game/SaveLoad.h"
#include "game/AMaterialManager.h"
#include "game/TUnk7F081788.h"

extern TINT lbl_80135764 __asm__("lbl_80135764");

class TUnk7F046B4D4StateMgr {
public:
    TObject *Unk7F04640C() __asm__("fn_7F04640C");
};

class TUnk801350D0 {
public:
    void Unk7F01B6A0() __asm__("fn_7F01B6A0");
};

extern TUnk7F046B4D4StateMgr *lbl_801351C8 __asm__("lbl_801351C8");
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

template <>
TINT T2Vector<TUnk7F07E208 *, 32>::Size() const
{
    return m_iNumElements;
}

template <>
TINT T2Vector<TUnk7F081930Item, 256>::Size() const
{
    return m_iNumElements;
}

template <>
TUnk7F081930Item *T2Vector<TUnk7F081930Item, 256>::PushBack()
{
    return &m_aItems[m_iNumElements++];
}

void AApplication::SetPaused(TBOOL a_iArg)
{
    m_bPaused = a_iArg;
    TBOOL bCreated = AMaterialManager::ms_pSingleton != TNULL;
    if (bCreated)
        AMaterialManager::ms_pSingleton->m_bPaused = a_iArg;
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
    TUnk801350BC::ms_pSingleton->Unk7F0121C8(a_iArg, 1.0f, 0);
    ASimpleVOManager::ms_pSingleton->SetPaused(a_iArg);
    fn_7F015B2C(4, a_iArg);
    fn_7F015B2C(3, a_iArg);
}

void AApplication::ParseCommandLine(TINT a_iArgc, TCHAR **a_pszArgv)
{
    for (TINT i = 0; i < a_iArgc; i++) {
        if (!TStringManager::String8CompareNoCase(a_pszArgv[i], "-width") && i + 1 < a_iArgc) {
            m_iWidth = TStringManager::String8ToInt(a_pszArgv[i + 1]);
        } else if (!TStringManager::String8CompareNoCase(a_pszArgv[i], "-height") && i + 1 < a_iArgc) {
            m_iHeight = TStringManager::String8ToInt(a_pszArgv[i + 1]);
        } else if (!TStringManager::String8CompareNoCase(a_pszArgv[i], "-fullscreen")) {
            m_bFullScreen = 1;
        } else if (!TStringManager::String8CompareNoCase(a_pszArgv[i], "-leveleditor")) {
            m_bLevelEditor = 1;
        } else if (!TStringManager::String8CompareNoCase(a_pszArgv[i], "-modelview")) {
            m_bModelView = 1;
        } else if (!TStringManager::String8CompareNoCase(a_pszArgv[i], "-fxview")) {
            m_bFXView = 1;
        }
    }
}

void AApplication::Exit(TBOOL a_bArg)
{
    TBOOL bStateMgr = lbl_801351C8 != TNULL;
    if (bStateMgr && lbl_801351C8->Unk7F04640C()->IsA(&SaveLoad::ms_oClass) == TTRUE) {
        fn_7F0A86C8(lbl_801351C8->Unk7F04640C());
    } else {
        TBOOL bUnk = AAutosaveManager::GetSingleton() != TNULL;
        if (bUnk) {
            TINT iState = AAutosaveManager::GetSingleton()->m_eState;
            TBOOL bRun = (iState != 0 && iState != 5) ? TTRUE : TFALSE;
            if (bRun)
                AAutosaveManager::GetSingleton()->CancelSave();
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
