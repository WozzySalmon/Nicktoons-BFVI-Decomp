// Registers class AAppInitState.
// Partly decompiled: some class layouts may still be placeholders of the right size.
#include <new>
#include "game/TUnkStateMgr.h"
#include "game/AApplication.h"
#include "game/TUnk7F0A7C60.h"
#include "game/TUnk7F00C870.h"
#include "game/ACutSceneBrowserState.h"
#include "game/AFrontEndMovieState.h"
#include "game/APickupManager.h"
#include "game/AAutosaveManager.h"
#include "toshi/TTextureNames.h"
#include "toshi/TObject.h"
#include "game/AFXCompositionManager.h"
#include "game/TUnk7F0AF39C.h"
#include "game/TUnk7F086D6C.h"
#include "toshi/TParticleSystem.h"
#include "game/ASoundManager.h"
#include "game/AMoviePlayer.h"
#include "game/ALocaleManager.h"
#include "game/AAppInitState.h"
#include "game/ARenderer.h"
#include "game/ATextureLibraryManager.h"
#include "game/AAssetStreaming.h"
#include "game/PoolBlocks.h"
#include "game/TUnk80196104.h"
#include "game/T2GUIFontManager.h"
#include "game/T2GUITextureSectionManager.h"
#include "game/TUnk7F28E5DC.h"
#include "game/TUnk7F05023C.h"

class TUnk7F04229C : public AGameState {
public:
    TUnk7F04229C() __asm__("fn_7F04229C");

    TUINT8 m_aUnk[0x20];
};

class ASaveLoadStartAppState : public AGameState {
public:
    ASaveLoadStartAppState(void *a_pData, TBOOL a_bFlag) __asm__("__22ASaveLoadStartAppStateP12TUnk7F0A7C60i");
    virtual void Unk27();

    TUINT8 m_aUnk[0x2a8];
};

class AHealthMenuState : public AGameState {
public:
    AHealthMenuState() __asm__("__16AHealthMenuState");

    TUINT8 m_aUnk[0x8];
};

class TUnk7F067140 {
public:
    void Unk7F067318() __asm__("LoadTRB__12TUnk80135224");
};

class TUnk7F02AAD8Target {
public:
    void Unk7F02AAD8() __asm__("fn_7F02AAD8");
};

struct TUnk80135134 {
    TUINT8 m_aUnk[8];
    TUnk7F02AAD8Target *m_pUnk8;
};

class TUnk7F0697A0 {
public:
    TUnk7F0697A0() __asm__("fn_7F0697A0");

    TUINT8 m_aUnk[0x10];
};

class TUnk7F087C0C {
public:
    TUnk7F087C0C() __asm__("fn_7F087C0C");

    TUINT8 m_aUnk[0x498];
};

class TUnk7F0B070C {
public:
    TUnk7F0B070C() __asm__("__12TUnk7F0B070C");

    TUINT8 m_aUnk[0xb0];
};

class TUnk7F0214AC {
public:
    TUnk7F0214AC() __asm__("fn_7F0214AC");

    TUINT8 m_aUnk[0x13c];
};

class TUnk7F10D2DC {
public:
    TUnk7F10D2DC() __asm__("__12TUnk8013558C");

    TUINT8 m_aUnk[0x54];
};

class TUnk7F011A28 {
public:
    TUnk7F011A28() __asm__("fn_7F011A28");

    TUINT8 m_aUnk[0x54];
};

class TUnk7F012FF8 {
public:
    TUnk7F012FF8() __asm__("fn_7F012FF8");

    TUINT8 m_aUnk[0x20];
};

class TUnk7F0AED7C {
public:
    TUnk7F0AED7C() __asm__("fn_7F0AED7C");
    void Unk7F0AF00C(TINT a_iUnk) __asm__("fn_7F0AF00C");

    TUINT8 m_aUnk[0x160];
};

class ARandom {
public:
    ARandom() __asm__("__7ARandom");

    TUINT8 m_aUnk[0x9c];
};


class TUnk7F08C6A0 {
public:
    TUnk7F08C6A0(TINT a_iUnk) __asm__("fn_7F08C6A0");

    TUINT8 m_aUnk[0xc480];
};

class TUnk7F07BFFC {
public:
    TUnk7F07BFFC() __asm__("__12TUnk7F07DB04");

    TUINT8 m_aUnk[0x10];
};

class TUnk7F032684 {
public:
    TUnk7F032684() __asm__("__16AMaterialManager");

    TUINT8 m_aUnk[0x15c];
};

class AModelLoader {
public:
    AModelLoader() __asm__("__12AModelLoader");

    TUINT8 m_aUnk[0x148];
};

class TUnk7F025AD4 {
public:
    TUnk7F025AD4() __asm__("__13AModelFactory");

    TUINT8 m_aUnk[0x10];
};

extern TUnk7F067140 *lbl_80135224;
extern ATextureLibrary *lbl_80135190;
extern TUnk80135134 *lbl_80135134;
extern TUnk7F0AED7C *lbl_801354F8;
extern TUnk7F05023C *lbl_801351E8;
extern AMoviePlayer *lbl_801350A8 __asm__("_t10TSingleton1Z12AMoviePlayer.ms_pSingleton");

void fn_7F0110B0() __asm__("fn_7F0110B0");
void fn_7F011128() __asm__("RegisterStaticCVars__12AStaticCVars");
void fn_7F015CA8(TINT a_iUnk) __asm__("fn_7F015CA8");
void fn_7F016090() __asm__("fn_7F016090");
TINT fn_7F016074() __asm__("fn_7F016074");
void fn_7F015B5C(TINT a_iUnk) __asm__("fn_7F015B5C");
void fn_7F015B84(TFLOAT a_fUnk) __asm__("fn_7F015B84");
void fn_7F015BD8(TFLOAT a_fUnk) __asm__("fn_7F015BD8");
void fn_7F015C48(TFLOAT a_fUnk) __asm__("fn_7F015C48");
void fn_7F015F7C(TINT a_iUnk) __asm__("fn_7F015F7C");
void fn_7F00FF48() __asm__("Create__16ABINKMoviePlayer");
void fn_7F0664BC() __asm__("Unk7F0664BC__Fv");
void fn_7F07E308() __asm__("fn_7F07E308");

void fn_7F067474(void *a_pManager, TINT a_iValue) __asm__("LoadLibrary__12TUnk80135224i");

TClass *AAppInitState::GetClass() const { return &ms_oClass; }
TObject *AAppInitState::CreateTObject() { return (TObject *)new AAppInitState(); }
TObject *AAppInitState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AAppInitState(); }
void AAppInitState::InitialiseClass() {}
void AAppInitState::DeinitialiseClass() {}
TClass AAppInitState::ms_oClass("AAppInitState", &AGameState::ms_oClass, AAppInitState::CreateTObject, AAppInitState::CreateTObjectInPlace,
                       AAppInitState::InitialiseClass, AAppInitState::DeinitialiseClass, 0x10000,
                       sizeof(AAppInitState), 4);

AAppInitState::AAppInitState() {}
AAppInitState::~AAppInitState() {}

void fn_7F03C464(TUnk7F087270 *a_pArg) __asm__("fn_7F03C464");
void fn_7F03C464(TUnk7F087270 *a_pArg)
{
    lbl_80135190 = ATextureLibraryManager::ms_pSingleton->AddLibrary(a_pArg);
}

void fn_7F03C490(TUnk7F087270 *a_pArg) __asm__("fn_7F03C490");
void fn_7F03C490(TUnk7F087270 *a_pArg)
{
    ATextureLibraryManager::ms_pSingleton->DestroyLibrary(lbl_80135190);
    lbl_80135190 = TNULL;
}

void AAppInitState::OnInsertion()
{
    fn_7F067474(lbl_80135224, 0);
    fn_7F067474(lbl_80135224, 1);
    AGameState::OnInsertion();
}

TBOOL AAppInitState::OnUpdate(TFLOAT a_fDeltaTime)
{
    if (AAssetStreaming::ms_pSingleton->HasActiveJobs() == 0) {
        fn_7F0110B0();
        g_oTheApp.CreateSaveData();
        lbl_80135224->Unk7F067318();
        lbl_80135134->m_pUnk8->Unk7F02AAD8();

        new TUnk7F00C870();
        new TUnk7F05023C();
        new TUnk7F0697A0();
        new TUnk7F087C0C();
        new APickupManager();
        new TUnk7F0B070C();
        new TUnk7F0214AC();
        new TUnk7F10D2DC();
        ALocaleManager::Create();
        fn_7F011128();
        new ASoundManager();
        ASoundManager *pUnkD0 = ASoundManager::GetSingleton();
        pUnkD0->Unk7F016854();
        TUnk80196104::GetSingleton()->Unk7F1794D0(1);
        pUnkD0->Unk7F016814();
        TUnk80196104::GetSingleton()->Unk7F1794D0(1);
        new TUnk7F011A28();
        new TUnk7F012FF8();
        TUnk80196104::GetSingleton()->Unk7F1794D0(1);
        fn_7F015CA8(0);
        do {
            fn_7F016090();
            TUnk7F28E5DC::ms_pInstance->Unk7F18EDCC();
            TUnk80196104::GetSingleton()->Unk7F1794D0(1);
        } while (fn_7F016074() == 1);
        fn_7F015B5C(0xff);
        TUnk7F0A7F4C &rObj = g_oTheApp.m_pUnk28->m_pUnkC->m_oUnk420;
        fn_7F015B84(rObj.m_fUnk8);
        fn_7F015BD8(rObj.m_fUnk0);
        fn_7F015C48(rObj.m_fUnk4);
        fn_7F015F7C(rObj.Unk7F0A816C());
        fn_7F00FF48();
        lbl_801350A8->OnCreate();
        new TUnk7F0AED7C();
        lbl_801354F8->Unk7F0AF00C(T2Locale::ms_pSingleton->m_iLangId);
        T2GUITextureSectionManager::Open("data/gui/texsec.trb");
        new ARandom();
        new TUnk7F086D6C();
        TParticleSystem::ACreateData oConfig;
        TParticleSystem *pParticleSystem = new TParticleSystem(oConfig);
        pParticleSystem->m_fnTexturesLoaded = fn_7F03C464;
        pParticleSystem->m_fnTexturesDestroyed = fn_7F03C490;
        new AFXCompositionManager();
        T2GUIFontManager::Open("data/gui/fonts.trb");
        fn_7F0664BC();
        new AAutosaveManager();
        new TUnk7F08C6A0(0);
        new TUnk7F07BFFC();
        fn_7F07E308();
        new TUnk7F032684();
        new AModelLoader();
        new TUnk7F025AD4();
        ACutSceneBrowserState::LoadData();
        TUnk80196104::GetSingleton()->Unk7F1794D0(1);
        lbl_801351E8->Unk7F050F04();
        TUnk80196104::GetSingleton()->Unk7F1794D0(1);
        new TUnk7F0AF39C();
        return TTRUE;
    }

    ARenderer::ms_pSingleton->SetBackgroundColour(0, 0, 0);
    return AGameState::OnUpdate(a_fDeltaTime);
}

void AAppInitState::OnRemoval()
{
    AGameState::OnRemoval();

    if (g_oTheApp.m_bModelView != 0)
        TUnkStateMgr::ms_pSingleton->PushState(new (g_apPoolBlocks[0]) TUnk7F04229C());
    else
        TUnkStateMgr::ms_pSingleton->PushState(new (g_apPoolBlocks[0]) AFrontEndMovieState());

    ASaveLoadStartAppState *pState = new (g_apPoolBlocks[0]) ASaveLoadStartAppState(g_oTheApp.m_pUnk28, 1);
    pState->Unk27();
    TUnkStateMgr::ms_pSingleton->PushState(pState);

    TUnkStateMgr::ms_pSingleton->PushState(new (g_apPoolBlocks[0]) AHealthMenuState());
}

TFLOAT AAppInitState::UnkStripped() { return -1.0f; }
