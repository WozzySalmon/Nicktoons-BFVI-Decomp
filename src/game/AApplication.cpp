// The game (Nicktoons Unite!'s AApplication).
#include <new>
#include "dolphin/dvd.h"
#include "dolphin/gxenum.h"
#include "toshi/TTextureNames.h"
#include "game/AApplication.h"
#include "game/AAssetStreaming.h"
#include "game/AAutosaveManager.h"
#include "game/ACutSceneBrowserState.h"
#include "game/AEntityData.h"
#include "game/AFXCompositionManager.h"
#include "game/AGameState.h"
#include "game/ALocaleManager.h"
#include "game/AMaterialManager.h"
#include "game/AModelLoader.h"
#include "game/AMoviePlayer.h"
#include "game/APickupManager.h"
#include "game/ARandom.h"
#include "game/ARenderer.h"
#include "game/ASimpleVOManager.h"
#include "game/ASoundManager.h"
#include "game/AStaticCVars.h"
#include "game/ATextureLibraryManager.h"
#include "game/SaveLoad.h"
#include "game/SaveLoadSKU.h"
#include "game/SoundFunctions.h"
#include "toshi/T2GUIFontManager.h"
#include "toshi/T2GUITextureSectionManager.h"
#include "game/AVibrationManager.h"
#include "game/ADiscErrorScreen.h"
#include "game/ACheatManager.h"
#include "game/AMenuBackground.h"
#include "toshi/T2GUIElement.h"
#include "toshi/T2Vector.h"
#include "game/ACollisionManager2.h"
#include "game/ACollisionModelSet.h"
#include "game/AGameEventManager.h"
#include "game/AMaterialLibraryManagerList.h"
#include "game/ASaveFile.h"
#include "game/ASubtitleManager.h"
#include "game/ABonusGame.h"
#include "game/ACostumeManager.h"
#include "game/AEntityFactory.h"
#include "game/AFollowPositions.h"
#include "toshi/TLoadingCallback.h"
#include "game/ACharacterStreamer.h"
#include "game/AInputManager2.h"
#include "game/AAnimationPoseFactory.h"
#include "game/ACameraManager.h"
#include "game/AGUIManager.h"
#include "game/AButtonPromptManager.h"
#include "game/AMusicManager.h"
#include "game/ATerrainInterface.h"
#include "game/APlayerManager.h"
#include "toshi/T2GUI.h"
#include "toshi/TResetMonitor.h"
#include "game/AGameStateController.h"
#include "toshi/TKernelInterface.h"
#include "toshi/TMath.h"
#include "toshi/TMemory.h"
#include "toshi/TModel.h"
#include "game/AModelFactory.h"
#include "toshi/TParticleSystem.h"
#include "toshi/TRenderInterface.h"
#include "toshi/TScheduler.h"
#include "toshi/TStringManager.h"
#include "toshi/T2GenericDynamicStack.h"
#include "game/AFontManager.h"


// The console's library.
void GXAbortFrame() __asm__("GXAbortFrame");
void VISetBlack(TINT a_iArg) __asm__("VISetBlack");
void VIFlush() __asm__("VIFlush");
void VIWaitForRetrace() __asm__("VIWaitForRetrace");
TINT DVDGetDriveStatus() __asm__("DVDGetDriveStatus");
void FMOD_StopAux() __asm__("fn_7F1B1310");
void FSOUND_Close() __asm__("FSOUND_Close");
void AXQuit() __asm__("AXQuit");
void OSResetSystem(TINT a_iReset, TINT a_iResetCode, TINT a_iForceMenu) __asm__("OSResetSystem");
void GXSetCopyClear(TUINT32 *a_puiColour, TUINT32 a_uiDepth) __asm__("GXSetCopyClear");
void GXDrawDone() __asm__("GXDrawDone");

void fn_7F18D384() __asm__("fn_7F18D384");
void fn_7F0110B4() __asm__("fn_7F0110B4");

template <> TINT T2Vector<ACollisionModel *, 32>::Size() const;
template <> TINT T2Vector<ACollisionRayHit, 256>::Size() const;
template <> ACollisionRayHit *T2Vector<ACollisionRayHit, 256>::PushBack();
template <> TBOOL T2DList<AModelInstance>::IsEmpty() const;
template <> TBOOL T2DList<AModel>::IsEmpty() const;
template <> void T2DynamicStack<AT2TextureNode *>::PopBack();
template <> void T2DynamicStack<AT2TextureNode *>::Clear();
template <> TINT T2DynamicVector<APlayer *>::Size() const;
template <> TINT T2DynamicVector<APlayerEntity *>::Size() const;
template <> void T2DynamicVector<TUINT>::Clear();

AApplication g_oTheApp;

template <class T>
static inline TBOOL IsCreated(T *a_pSingleton)
{
    return a_pSingleton != TNULL;
}

AApplication::AApplication()
    : m_iUnused1C(0), m_pRenderer(TNULL), m_pStates(TNULL), m_pSaveFile(TNULL), m_pCurrentGame(TNULL), m_iIndex(0), m_bRenderWorld(TFALSE),
      m_bPaused(TFALSE), m_bCreated(TFALSE), m_fMaxDeltaTime(0.25f), m_iUnused48(0), m_iWidth(-1), m_iHeight(-1), m_bFullScreen(TFALSE),
      m_bLevelEditor(TFALSE), m_bModelView(TFALSE), m_bFXView(TFALSE)
{
}

AApplication::~AApplication()
{
    delete ADiscErrorScreen::ms_pSingleton;
    delete TResetMonitor::GetSingleton();
}

void ExitApplication();
void ExitApplication()
{
    g_oTheApp.Exit(TFALSE);
}

void AApplication::Exit(TBOOL a_bToMenu)
{
    if (IsCreated(AGameStateController::ms_pSingleton) && AGameStateController::ms_pSingleton->GetCurrentState()->IsA(&SaveLoad::ms_oClass) == TTRUE) {
        ((SaveLoadSKU *)AGameStateController::ms_pSingleton->GetCurrentState())->CancelJob();
    } else {
        if (IsCreated(AAutosaveManager::GetSingleton())) {
            TINT iState = AAutosaveManager::GetSingleton()->m_eState;
            TBOOL bSaving = iState != 0 && iState != 5 ? TTRUE : TFALSE;
            if (bSaving)
                AAutosaveManager::GetSingleton()->CancelSave();
        }
    }
    GXAbortFrame();
    VISetBlack(1);
    VIFlush();
    VIWaitForRetrace();
    if (IsCreated(ASoundManager::GetSingleton()))
        ASoundManager::GetSingleton()->DisableFileAccess();
    TINT iResult = DVDGetDriveStatus();
    switch (iResult) {
    case DVD_STATE_FATAL_ERROR:
    case DVD_STATE_NO_DISK:
    case DVD_STATE_COVER_OPEN:
    case DVD_STATE_WRONG_DISK:
    case DVD_STATE_RETRY:
        break;
    default:
        FMOD_StopAux();
        FSOUND_Close();
        break;
    }
    AXQuit();
    if (a_bToMenu)
        OSResetSystem(1, 0, 1);
    else
        OSResetSystem(0, 0, 0);
}

TBOOL AApplication::OnUpdate(TFLOAT a_fDeltaTime)
{
    if (a_fDeltaTime > m_fMaxDeltaTime)
        a_fDeltaTime = m_fMaxDeltaTime;
    TLoadingCallback::ms_pInstance->InvokeCallback();
    TResetMonitor::GetSingleton()->ExitOnReset(1);

    TKernelInterface *pKernel = TKernelInterface::GetSingleton();
    m_fTime = pKernel->m_pScheduler->m_TotalTime;
    a_fDeltaTime *= AStaticCVars::cvSlowTime.GetFloat();
    if (pKernel->m_iSkipUpdate)
        return TTRUE;
    if (TApplication::OnUpdate(a_fDeltaTime)) {
        if (g_pGUI != TNULL)
            g_pGUI->Tick(a_fDeltaTime);
        if (IsCreated(AAssetStreaming::ms_pSingleton))
            AAssetStreaming::ms_pSingleton->Update(a_fDeltaTime);
        AModelFactory *pModels = AModelFactory::ms_pSingleton;
        if (IsCreated(pModels) && !pModels->m_lModels.IsEmpty())
            pModels->Update();
        if (IsCreated(AAnimationPoseFactory::ms_pSingleton))
            AAnimationPoseFactory::ms_pSingleton->Update();
        if (IsCreated(AInputManager2::ms_pSingleton))
            AInputManager2::ms_pSingleton->Update(a_fDeltaTime);
        if (IsCreated(AVibrationManager::ms_pSingleton))
            AVibrationManager::ms_pSingleton->Update(a_fDeltaTime);
        if (IsCreated(AGameEventManager::ms_pSingleton))
            AGameEventManager::ms_pSingleton->Update(a_fDeltaTime);
        if (IsCreated(TSingleton<ACameraManager>::ms_pSingleton))
            TSingleton<ACameraManager>::ms_pSingleton->Update(a_fDeltaTime);
        if (IsCreated(AGUIManager::ms_pSingleton))
            AGUIManager::ms_pSingleton->Update(a_fDeltaTime);
        if (IsCreated(AMenuBackground::ms_pSingleton))
            AMenuBackground::ms_pSingleton->Update(a_fDeltaTime);
        if (IsCreated(AFXCompositionManager::ms_pSingleton))
            AFXCompositionManager::ms_pSingleton->Update(a_fDeltaTime);
        if (IsCreated(ATerrainInterface::ms_pSingleton))
            ATerrainInterface::ms_pSingleton->Update(a_fDeltaTime);
        if (IsCreated(AMoviePlayer::ms_pSingleton))
            AMoviePlayer::ms_pSingleton->OnUpdate(a_fDeltaTime);
        if (IsCreated(ASubtitleManager::ms_pSingleton))
            ASubtitleManager::ms_pSingleton->Update(a_fDeltaTime);
        if (IsCreated(AAutosaveManager::GetSingleton()))
            AAutosaveManager::GetSingleton()->Update(a_fDeltaTime);
        if (IsCreated(ABonusGame::ms_pSingleton))
            ABonusGame::ms_pSingleton->Update(a_fDeltaTime);

        if (!m_bPaused && m_bCreated) {
            if (IsCreated(TParticleSystem::GetSingleton()))
                TParticleSystem::GetSingleton()->Update(a_fDeltaTime);
            if (m_pStates != TNULL)
                m_pStates->Update(a_fDeltaTime);
            UpdateSound(a_fDeltaTime);
        } else {
            AGameState *pState = m_pStates->GetCurrentState();
            // Some states go on while the game is paused.
            if (pState != TNULL && pState->WasControllerRemoved()) {
                m_pStates->Update(a_fDeltaTime);
                UpdateSound(a_fDeltaTime);
                if (IsCreated(AEntityFactory::ms_pSingleton) && m_bRenderWorld == TTRUE)
                    AEntityFactory::ms_pSingleton->Tick(a_fDeltaTime, 1);
            }
        }
        m_pRenderer->Update(a_fDeltaTime);
        return TTRUE;
    }
    return TFALSE;
}

TBOOL AApplication::OnDestroy()
{
    m_bCreated = TFALSE;
    if (TApplication::OnDestroy()) {
        delete AAutosaveManager::GetSingleton();
        if (TRenderInterface::ms_pSingleton != TNULL)
            TRenderInterface::ms_pSingleton->FlushDyingResources();
        delete ATerrainInterface::ms_pSingleton;
        UnloadLevelSounds(0);
        delete APlayerManager::ms_pSingleton;
        AMusicManager::ms_pSingleton->StopAll();
        delete ASimpleVOManager::ms_pSingleton;
        delete AMusicManager::ms_pSingleton;
        delete ASubtitleManager::ms_pSingleton;
        AMoviePlayer::ms_pSingleton->OnDestroy();
        delete AMoviePlayer::ms_pSingleton;
        if (IsCreated(ASoundManager::GetSingleton()))
            delete ASoundManager::GetSingleton();

        delete m_pSaveFile;
        m_pSaveFile = TNULL;
        delete m_pCurrentGame;
        m_pCurrentGame = TNULL;
        SaveLoadSKU::FreeIcons();
        AMenuBackground::ms_pSingleton->Destroy();
        ACollisionModel::DestroyStaticCache();
        g_pCommonStreamer->Unload();
        delete g_pCommonStreamer;
        delete ACollisionManager2::ms_pSingleton;
        delete TSingleton<ACameraManager>::ms_pSingleton;
        delete AModelFactory::ms_pSingleton;
        delete AModelLoader::ms_pSingleton;
        delete AMaterialManager::ms_pSingleton;
        ACutSceneBrowserState::FreeData();
        AEntityData::ms_pSingleton->Unload();
        delete AEntityData::ms_pSingleton;
        AGameState::DestroyLoadIcon();
        T2GUITextureSectionManager::Close();
        AFontManager::Destroy();
        AGUIManager::ms_pSingleton->UnloadLibrary(0);
        AGUIManager::ms_pSingleton->UnloadLibrary(1);
        m_pStates->UnloadGUI();
        delete AButtonPromptManager::ms_pSingleton;
        delete AMenuBackground::ms_pSingleton;
        delete AGUIManager::ms_pSingleton;
        T2GUIFontManager::Close("data/gui/fonts.trb");
        fn_7F18D384();
        if (IsCreated(AFXCompositionManager::ms_pSingleton))
            delete AFXCompositionManager::ms_pSingleton;
        if (IsCreated(TParticleSystem::GetSingleton()))
            delete TParticleSystem::GetSingleton();
        if (IsCreated(AMaterialLibraryManagerList::ms_pSingleton)) {
            AMaterialLibraryManagerList::ms_pSingleton->DeleteFiles();
            delete AMaterialLibraryManagerList::ms_pSingleton;
        }
        if (m_pStates != TNULL) {
            m_pStates->ResetStack();
            m_pStates->Destroy();
            delete m_pStates;
            m_pStates = TNULL;
        }
        delete g_pGUI->GetRenderer();
        delete ARandom::GetSingleton();
        delete ACheatManager::ms_pSingleton;
        delete AInputManager2::ms_pSingleton;
        delete AVibrationManager::ms_pSingleton;
        delete AGameEventManager::ms_pSingleton;
        delete ACostumeManager::ms_pSingleton;
        delete APickupManager::ms_pSingleton;
        delete ABonusGame::ms_pSingleton;
        TKernelInterface::GetSingleton()->m_pScheduler->DestroyAllTasks();
        T2GUI::DestroySingleton();
        if (m_pRenderer != TNULL) {
            m_pRenderer->Destroy();
            delete m_pRenderer;
            m_pRenderer = TNULL;
        }
        fn_7F0110B4();
        ALocaleManager::Destroy();
        delete ATextureLibraryManager::ms_pSingleton;
        delete AAssetStreaming::ms_pSingleton;
        return TTRUE;
    }
    return TFALSE;
}

void AApplication::SetRenderWorld(TBOOL a_bRender)
{
    if (!a_bRender) {
        // The screen is black from the next frame on.
        TUINT32 uiColour = 0;
        GXSetCopyClear(&uiColour, GX_MAX_Z24);
        GXDrawDone();
    }
    m_bRenderWorld = a_bRender;
}

void AApplication::SetPaused(TBOOL a_bPaused)
{
    m_bPaused = a_bPaused;
    TBOOL bCreated = AMaterialManager::ms_pSingleton != TNULL;
    if (bCreated)
        AMaterialManager::ms_pSingleton->m_bPaused = a_bPaused;
    TINT iFlags = g_iRenderMask;
    if (a_bPaused == 0)
        iFlags |= 1;
    else
        iFlags &= ~1;
    if (a_bPaused == 0)
        iFlags |= 8;
    else
        iFlags &= ~8;
    if (a_bPaused == 0)
        iFlags |= 0x10;
    else
        iFlags &= ~0x10;
    SetRenderMask(iFlags);
    AMusicManager::ms_pSingleton->QueuePause(a_bPaused, 1.0f, 0);
    ASimpleVOManager::ms_pSingleton->SetPaused(a_bPaused);
    PauseSoundCategory(4, a_bPaused);
    PauseSoundCategory(3, a_bPaused);
}

void AApplication::Unk7F004D64() {}

void AApplication::ParseCommandLine(TINT argc, TCHAR **argv)
{
    for (TINT i = 0; i < argc; i++) {
        if (!TStringManager::String8CompareNoCase(argv[i], "-width") && i + 1 < argc) {
            m_iWidth = TStringManager::String8ToInt(argv[i + 1]);
        } else if (!TStringManager::String8CompareNoCase(argv[i], "-height") && i + 1 < argc) {
            m_iHeight = TStringManager::String8ToInt(argv[i + 1]);
        } else if (!TStringManager::String8CompareNoCase(argv[i], "-fullscreen")) {
            m_bFullScreen = 1;
        } else if (!TStringManager::String8CompareNoCase(argv[i], "-leveleditor")) {
            m_bLevelEditor = 1;
        } else if (!TStringManager::String8CompareNoCase(argv[i], "-modelview")) {
            m_bModelView = 1;
        } else if (!TStringManager::String8CompareNoCase(argv[i], "-fxview")) {
            m_bFXView = 1;
        }
    }
}

TFLOAT AApplication::UnkStripped() { return -1.0f; }

void AApplication::UpdateSound(TFLOAT a_fDeltaTime)
{
    if (IsCreated(AMusicManager::ms_pSingleton))
        AMusicManager::ms_pSingleton->Update(a_fDeltaTime);
    if (IsCreated(ASoundManager::GetSingleton()))
        ASoundManager::GetSingleton()->OnUpdate(a_fDeltaTime);
    if (IsCreated(ASimpleVOManager::ms_pSingleton))
        ASimpleVOManager::ms_pSingleton->Update(a_fDeltaTime);
}

void AApplication::SetSlot(TINT a_iSlot)
{
    m_iIndex = a_iSlot;
}

void AApplication::CreateSaveData()
{
    SaveLoadSKU::LoadIcons();
    m_pCurrentGame = new ASavedGame();
    m_pSaveFile = new ASaveFile();
}

// Copies of the containers' functions, which the linker kept here.
void TPointerVector::Clear()
{
    for (TINT i = 0; i < m_iNumElements; i++) {
    }
    m_iNumElements = 0;
}

template <> TINT T2Vector<ACollisionModel *, 32>::Size() const
{
    return m_iNumElements;
}

template <> TINT T2Vector<ACollisionRayHit, 256>::Size() const
{
    return m_iNumElements;
}

template <> ACollisionRayHit *T2Vector<ACollisionRayHit, 256>::PushBack()
{
    return &m_aItems[m_iNumElements++];
}

template <> TBOOL T2DList<AModelInstance>::IsEmpty() const
{
    return m_oRoot.m_pNext == &m_oRoot;
}

template <> TBOOL T2DList<AModel>::IsEmpty() const
{
    return m_oRoot.m_pNext == &m_oRoot;
}

template <> void T2DynamicStack<AT2TextureNode *>::PopBack()
{
    Pop();
}

template <> void T2DynamicStack<AT2TextureNode *>::Clear()
{
    while (m_iCount != 0)
        PopBack();
}

template <> TBOOL AInputDeviceList::IsEmpty() const
{
    return m_iNumElements == 0;
}

template <> TINT AFollowPositions::Followers::Size() const
{
    return m_iNumElements;
}

template <> TINT T2DynamicVector<APlayer *>::Size() const
{
    return m_iNumElements;
}

template <> TINT T2DynamicVector<APlayerEntity *>::Size() const
{
    return m_iNumElements;
}

void TModelCollisionData::S1Vector::Clear()
{
    for (TINT i = 0; i < m_iNumElements; i++) {
    }
    m_iNumElements = 0;
}

TINT TModelCollisionData::CollGroupVector::Size() const
{
    return m_iNumElements;
}

template <> void T2DynamicVector<TUINT>::Clear()
{
    for (TINT i = 0; i < m_iNumElements; i++) {
    }
    m_iNumElements = 0;
}

template <> ASoundCommand *T2DList<ASoundCommand>::Front() const
{
    return static_cast<ASoundCommand *>(m_oRoot.m_pNext);
}

template <> TUINT T2DList<ASoundCommand>::Size() const
{
    return T2GenericDList::Size();
}

template <> TBOOL T2DList<ASoundCommand>::IsEmpty() const
{
    return m_oRoot.m_pNext == &m_oRoot;
}

template <> T2DList<ASoundCommand>::Iterator T2DList<ASoundCommand>::Begin() const
{
    return Iterator(m_oRoot.m_pNext);
}

template <> TINT T2Vector<T2GUIElement *, 10>::Size() const
{
    return m_iNumElements;
}
