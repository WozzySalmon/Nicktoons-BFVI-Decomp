// Registers class AAppInitState.
// Partly decompiled: some class layouts may still be placeholders of the right size.
#include <new>
#include "game/AButtonPromptManager.h"
#include "game/AGameStateController.h"
#include "game/AApplication.h"
#include "game/ASaveFile.h"
#include "game/AVibrationManager.h"
#include "game/ACutSceneBrowserState.h"
#include "game/AFrontEndMovieState.h"
#include "game/APickupManager.h"
#include "game/AAutosaveManager.h"
#include "toshi/TTextureNames.h"
#include "toshi/TObject.h"
#include "game/AFXCompositionManager.h"
#include "game/ASubtitleManager.h"
#include "game/ABonusGame.h"
#include "game/ACostumeManager.h"
#include "game/AMaterialLibraryManagerList.h"
#include "game/APlayerManager.h"
#include "toshi/TParticleSystem.h"
#include "game/ASoundManager.h"
#include "game/AMoviePlayer.h"
#include "game/ALocaleManager.h"
#include "game/AAppInitState.h"
#include "game/ARenderer.h"
#include "game/ATextureLibraryManager.h"
#include "game/AAssetStreaming.h"
#include "game/PoolBlocks.h"
#include "game/TResetMonitor.h"
#include "game/T2GUIFontManager.h"
#include "game/T2GUITextureSectionManager.h"
#include "game/TLoadingCallback.h"
#include "game/AModelViewerState.h"
#include "game/ACheatManager.h"
#include "game/ATerrainInterface.h"
#include "game/AGameCamera.h"
#include "game/ACameraManager.h"
#include "game/AGameEventManager.h"
#include "game/AMenuBackground.h"
#include "game/AFontManager.h"
#include "game/ACollisionModelSet.h"

class ASaveLoadStartAppState : public AGameState {
public:
    ASaveLoadStartAppState(void *a_pData, TBOOL a_bFlag) __asm__("__22ASaveLoadStartAppStateP9ASaveFilei");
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
    void Unk7F067318() __asm__("LoadTRB__11AGUIManager");
};

class TUnk7F011A28 {
public:
    TUnk7F011A28() __asm__("__13AMusicManager");

    TUINT8 m_aUnk[0x54];
};

class TUnk7F012FF8 {
public:
    TUnk7F012FF8() __asm__("__16ASimpleVOManager");

    TUINT8 m_aUnk[0x20];
};

class ARandom {
public:
    ARandom() __asm__("__7ARandom");

    TUINT8 m_aUnk[0x9c];
};


class TUnk7F07BFFC {
public:
    TUnk7F07BFFC() __asm__("__18ACollisionManager2");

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
extern AMenuBackground *lbl_801351E8;
extern AMoviePlayer *lbl_801350A8 __asm__("_t10TSingleton1Z12AMoviePlayer.ms_pSingleton");

void fn_7F0110B0() __asm__("fn_7F0110B0");
void fn_7F011128() __asm__("RegisterStaticCVars__12AStaticCVars");
void StartLevelSoundLoad(TINT a_iUnk) __asm__("StartLevelSoundLoad__Fi");
void UpdateLevelSoundLoad() __asm__("UpdateLevelSoundLoad__Fv");
TINT IsLevelSoundLoading() __asm__("IsLevelSoundLoading__Fv");
void SetMasterVolume(TINT a_iUnk) __asm__("SetMasterVolume__Fi");
void SetMusicVolume(TFLOAT a_fUnk) __asm__("SetMusicVolume__Ff");
void SetEffectsVolume(TFLOAT a_fUnk) __asm__("SetEffectsVolume__Ff");
void SetSpeechVolume(TFLOAT a_fUnk) __asm__("SetSpeechVolume__Ff");
void SetSpeakerMode(TINT a_iUnk) __asm__("SetSpeakerMode__Fi");
void fn_7F00FF48() __asm__("Create__16ABINKMoviePlayer");

void fn_7F067474(void *a_pManager, TINT a_iValue) __asm__("LoadLibrary__11AGUIManageri");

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

void OnParticleTexturesLoaded(AMaterialLibrary *a_pArg);
void OnParticleTexturesLoaded(AMaterialLibrary *a_pArg)
{
    lbl_80135190 = ATextureLibraryManager::ms_pSingleton->AddLibrary(a_pArg);
}

void OnParticleTexturesDestroyed(AMaterialLibrary *a_pArg);
void OnParticleTexturesDestroyed(AMaterialLibrary *a_pArg)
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
        static_cast<AGameCamera *>(lbl_80135134->m_apCameras[ACameraManager::CAMERA_Game])->LoadSettings();

        new AVibrationManager();
        new AMenuBackground();
        new AButtonPromptManager();
        new AGameEventManager();
        new APickupManager();
        new ACostumeManager();
        new ACheatManager();
        new APlayerManager();
        ALocaleManager::Create();
        fn_7F011128();
        new ASoundManager();
        ASoundManager *pUnkD0 = ASoundManager::GetSingleton();
        pUnkD0->OnCreate();
        TResetMonitor::GetSingleton()->ExitOnReset(1);
        pUnkD0->LoadData();
        TResetMonitor::GetSingleton()->ExitOnReset(1);
        new TUnk7F011A28();
        new TUnk7F012FF8();
        TResetMonitor::GetSingleton()->ExitOnReset(1);
        StartLevelSoundLoad(0);
        do {
            UpdateLevelSoundLoad();
            TLoadingCallback::ms_pInstance->InvokeCallback();
            TResetMonitor::GetSingleton()->ExitOnReset(1);
        } while (IsLevelSoundLoading() == 1);
        SetMasterVolume(0xff);
        AGameSettings &rObj = g_oTheApp.m_pUnk28->m_pUnkC->m_oUnk420;
        SetMusicVolume(rObj.m_fUnk8);
        SetEffectsVolume(rObj.m_fUnk0);
        SetSpeechVolume(rObj.m_fUnk4);
        SetSpeakerMode(rObj.GetSpeakerMode());
        fn_7F00FF48();
        lbl_801350A8->OnCreate();
        new ASubtitleManager();
        ASubtitleManager::ms_pSingleton->Load(T2Locale::ms_pSingleton->m_iLangId);
        T2GUITextureSectionManager::Open("data/gui/texsec.trb");
        new ARandom();
        new AMaterialLibraryManagerList();
        TParticleSystem::ACreateData oConfig;
        TParticleSystem *pParticleSystem = new TParticleSystem(oConfig);
        pParticleSystem->m_fnTexturesLoaded = OnParticleTexturesLoaded;
        pParticleSystem->m_fnTexturesDestroyed = OnParticleTexturesDestroyed;
        new AFXCompositionManager();
        T2GUIFontManager::Open("data/gui/fonts.trb");
        AFontManager::Create();
        new AAutosaveManager();
        new ATerrainInterface(0);
        new TUnk7F07BFFC();
        ACollisionModel::CreateStaticCache();
        new TUnk7F032684();
        new AModelLoader();
        new TUnk7F025AD4();
        ACutSceneBrowserState::LoadData();
        TResetMonitor::GetSingleton()->ExitOnReset(1);
        lbl_801351E8->Create();
        TResetMonitor::GetSingleton()->ExitOnReset(1);
        new ABonusGame();
        return TTRUE;
    }

    ARenderer::ms_pSingleton->SetBackgroundColour(0, 0, 0);
    return AGameState::OnUpdate(a_fDeltaTime);
}

void AAppInitState::OnRemoval()
{
    AGameState::OnRemoval();

    if (g_oTheApp.m_bModelView != 0)
        AGameStateController::ms_pSingleton->PushState(new (g_apPoolBlocks[0]) AModelViewerState());
    else
        AGameStateController::ms_pSingleton->PushState(new (g_apPoolBlocks[0]) AFrontEndMovieState());

    ASaveLoadStartAppState *pState = new (g_apPoolBlocks[0]) ASaveLoadStartAppState(g_oTheApp.m_pUnk28, 1);
    pState->Unk27();
    AGameStateController::ms_pSingleton->PushState(pState);

    AGameStateController::ms_pSingleton->PushState(new (g_apPoolBlocks[0]) AHealthMenuState());
}

TFLOAT AAppInitState::UnkStripped() { return -1.0f; }
