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
#include "game/AMusicManager.h"
#include "game/ASimpleVOManager.h"
#include "game/ACollisionManager2.h"
#include "game/AMaterialManager.h"
#include "game/AModelFactory.h"
#include "game/AModelLoader.h"
#include "game/ARandom.h"
#include "game/AGUIManager.h"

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

ATextureLibrary *g_pParticleTextures = TNULL;
extern AMoviePlayer *g_pMoviePlayer __asm__("_t10TSingleton1Z12AMoviePlayer.ms_pSingleton");

void fn_7F0110B0() __asm__("fn_7F0110B0");
void AStaticCVars_RegisterStaticCVars() __asm__("RegisterStaticCVars__12AStaticCVars");
void StartLevelSoundLoad(TINT a_iLevel) __asm__("StartLevelSoundLoad__Fi");
void UpdateLevelSoundLoad() __asm__("UpdateLevelSoundLoad__Fv");
TINT IsLevelSoundLoading() __asm__("IsLevelSoundLoading__Fv");
void SetMasterVolume(TINT a_iVolume) __asm__("SetMasterVolume__Fi");
void SetMusicVolume(TFLOAT a_fVolume) __asm__("SetMusicVolume__Ff");
void SetEffectsVolume(TFLOAT a_fVolume) __asm__("SetEffectsVolume__Ff");
void SetSpeechVolume(TFLOAT a_fVolume) __asm__("SetSpeechVolume__Ff");
void SetSpeakerMode(TINT a_iMode) __asm__("SetSpeakerMode__Fi");
void ABINKMoviePlayer_Create() __asm__("Create__16ABINKMoviePlayer");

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
    g_pParticleTextures = ATextureLibraryManager::ms_pSingleton->AddLibrary(a_pArg);
}

void OnParticleTexturesDestroyed(AMaterialLibrary *a_pArg);
void OnParticleTexturesDestroyed(AMaterialLibrary *a_pArg)
{
    ATextureLibraryManager::ms_pSingleton->DestroyLibrary(g_pParticleTextures);
    g_pParticleTextures = TNULL;
}

void AAppInitState::OnInsertion()
{
    AGUIManager::ms_pSingleton->LoadLibrary(0);
    AGUIManager::ms_pSingleton->LoadLibrary(1);
    AGameState::OnInsertion();
}

TBOOL AAppInitState::OnUpdate(TFLOAT a_fDeltaTime)
{
    if (AAssetStreaming::ms_pSingleton->HasActiveJobs() == 0) {
        fn_7F0110B0();
        g_oTheApp.CreateSaveData();
        AGUIManager::ms_pSingleton->LoadTRB();
        static_cast<AGameCamera *>(TSingleton<ACameraManager>::ms_pSingleton->m_apCameras[ACameraManager::CAMERA_Game])->LoadSettings();

        new AVibrationManager();
        new AMenuBackground();
        new AButtonPromptManager();
        new AGameEventManager();
        new APickupManager();
        new ACostumeManager();
        new ACheatManager();
        new APlayerManager();
        ALocaleManager::Create();
        AStaticCVars_RegisterStaticCVars();
        new ASoundManager();
        ASoundManager *pSoundManager = ASoundManager::GetSingleton();
        pSoundManager->OnCreate();
        TResetMonitor::GetSingleton()->ExitOnReset(1);
        pSoundManager->LoadData();
        TResetMonitor::GetSingleton()->ExitOnReset(1);
        new AMusicManager();
        new ASimpleVOManager();
        TResetMonitor::GetSingleton()->ExitOnReset(1);
        StartLevelSoundLoad(0);
        do {
            UpdateLevelSoundLoad();
            TLoadingCallback::ms_pInstance->InvokeCallback();
            TResetMonitor::GetSingleton()->ExitOnReset(1);
        } while (IsLevelSoundLoading() == 1);
        SetMasterVolume(0xff);
        AGameSettings &rObj = g_oTheApp.m_pSaveFile->m_pData->m_oSettings;
        SetMusicVolume(rObj.m_fMusicVolume);
        SetEffectsVolume(rObj.m_fEffectsVolume);
        SetSpeechVolume(rObj.m_fSpeechVolume);
        SetSpeakerMode(rObj.GetSpeakerMode());
        ABINKMoviePlayer_Create();
        g_pMoviePlayer->OnCreate();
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
        new ACollisionManager2();
        ACollisionModel::CreateStaticCache();
        new AMaterialManager();
        new AModelLoader();
        new AModelFactory();
        ACutSceneBrowserState::LoadData();
        TResetMonitor::GetSingleton()->ExitOnReset(1);
        TSingleton<AMenuBackground>::ms_pSingleton->Create();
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

    ASaveLoadStartAppState *pState = new (g_apPoolBlocks[0]) ASaveLoadStartAppState(g_oTheApp.m_pSaveFile, 1);
    pState->Unk27();
    AGameStateController::ms_pSingleton->PushState(pState);

    AGameStateController::ms_pSingleton->PushState(new (g_apPoolBlocks[0]) AHealthMenuState());
}

TFLOAT AAppInitState::UnkStripped() { return -1.0f; }
