// The loading screen: loads a level.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/T2Locale.h"
#include "toshi/TFile.h"
#include "toshi/TMath.h"
#include "toshi/TMatrix44.h"
#include "toshi/TMemory.h"
#include "toshi/TModelAnimInterface.h"
#include "toshi/TObject.h"
#include "toshi/TParticleSystem.h"
#include "toshi/TSkeleton.h"
#include "toshi/TStringManager.h"
#include "toshi/TTRB.h"
#include "toshi/TModelSceneObject.h"
#include "string.h"
#include "game/AAINetwork.h"
#include "game/AApplication.h"
#include "game/AAssetStreaming.h"
#include "game/AFXCompositionManager.h"
#include "game/AGameCamera.h"
#include "game/AInGameState.h"
#include "game/ALoadLevelState.h"
#include "game/AMainThreadJob.h"
#include "game/AModelFactory.h"
#include "game/AModelInstance.h"
#include "game/AProjectileManager.h"
#include "game/ARandom.h"
#include "game/ARenderer.h"
#include "game/AScriptedCamera.h"
#include "game/PoolBlocks.h"
#include "game/SoundFunctions.h"
#include "game/ADebrisSoundData.h"
#include "game/AWorldLight.h"
#include "game/AGameEventManager.h"
#include "game/ACharacterEffects.h"
#include "game/ABonusGame.h"
#include "game/AEntityLoader.h"
#include "game/ACharacterLoader.h"
#include "game/ACharacterStreamer.h"
#include "game/ACameraManager.h"
#include "game/AGUIManager.h"
#include "game/AMenuVortex.h"
#include "game/AMusicManager.h"
#include "game/ATerrainInterface.h"
#include "game/AWaypointData.h"
#include "toshi/T2GUI.h"
#include "toshi/TResetMonitor.h"
#include "game/AGameStateController.h"
#include "game/AEntityFramework.h"
#include "toshi/TMathConstants.h"

extern TINT g_iNumLosses;

void LoadModelSounds() __asm__("LoadModelSounds__Fv");

// The one that is loading, or TNULL.
ALoadLevelState *g_pLoadLevelState = TNULL;

TDEFINE_CLASS(ALoadLevelState, AGameState, 0x10000, 16);

// The levels without characters of their own.
static const TCHAR *s_aszLevelsWithoutCharacters[] = {
    "A01L01_sandbar",
    "A01L02_cliffship",
    "A01L04_crabtown",
    "A02L01_ruinforest",
};

// The models that turn on the loading screen: the first that there is.
static const TCHAR *s_aszModels[] = { "patrick.trb", "bob.trb" };

TINT g_iUnusedLoadLevel = 0; // no code uses it
static TFLOAT s_fModelDistance = 6.0f;

ALoadLevelState::ALoadLevelState(const TCHAR *a_szLevel)
    : m_bNoCharacters(TFALSE), m_pModels(TNULL), m_pCharacters(TNULL), m_eState(STATE_CreatePicture), m_pEntities(TNULL), m_strLevel(a_szLevel),
      m_pJob(TNULL), m_pTRB(TNULL), m_pTexturesJob(TNULL), m_pTexturesTRB(TNULL), m_pModel(TNULL), m_fFade(0.0f),
      m_vAngles(TVector4::VEC_ZERO), m_vSpeeds(TVector4::VEC_ZERO)
{
    g_pLoadLevelState = this;
    AMusicManager::ms_pSingleton->StopAll();
    m_oName.SetAlpha(0.0f);
    m_oHint.SetAlpha(0.0f);
}

ALoadLevelState::~ALoadLevelState()
{
    g_pLoadLevelState = TNULL;
}

void ALoadLevelState::GetPath(const TCHAR *a_szName, TString8 &a_rOut)
{
    a_rOut.Format("data/%s/%s", m_strLevel.m_pBuffer, a_szName);
}

static inline TFLOAT GetAlpha(const T2GUIElement &a_rcElement)
{
    return (a_rcElement.m_uiColour & 0xFF) * (1.0f / 255.0f);
}

TBOOL ALoadLevelState::OnUpdate(TFLOAT a_fDeltaTime)
{
    Unk7F04116C();
    AMenuVortex::ms_pSingleton->m_bShown = TTRUE;
    if (m_eState <= STATE_CreateEntities) {
        AMenuVortex::ms_pSingleton->m_fAlpha = 1.0f;
        TFLOAT fAlpha = GetAlpha(m_oPicture);
        if (fAlpha > 0.0f) {
            fAlpha = TMath::Max(fAlpha - a_fDeltaTime * 6.0f, 0.0f);
            m_oPicture.SetAlpha(fAlpha);
            m_oName.SetAlpha(1.0f - fAlpha);
            m_oHint.SetAlpha(1.0f - fAlpha);
        }
    } else {
        AMenuVortex::ms_pSingleton->m_fAlpha = GetAlpha(m_oName);
    }

    switch (m_eState) {
    case STATE_CreatePicture:
        if (!AAssetStreaming::ms_pSingleton->HasActiveJobs())
            CreatePicture();
        else
            ARenderer::ms_pSingleton->m_bSkipFrame = TTRUE;
        break;
    case STATE_CreateTexts:
        CreateTexts();
        break;
    case STATE_LoadPlayers:
        LoadPlayers();
        break;
    case STATE_WaitForModel:
        WaitForModel(a_fDeltaTime);
        break;
    case STATE_CreateModel:
        CreateModel();
        break;
    case STATE_LoadModels:
        m_pModels->Load();
        SetState(STATE_WaitForModels);
        break;
    case STATE_WaitForModels:
    case STATE_LoadCharacters:
        UpdateModels(a_fDeltaTime);
        break;
    case STATE_LoadCameras:
        LoadCameras(a_fDeltaTime);
        break;
    case STATE_FindCollision:
        SetState(STATE_LoadTerrain);
        break;
    case STATE_LoadCollision:
        if (m_pJob) {
            if (m_pJob->m_bIsFinished) {
                AAssetStreaming::ms_pSingleton->FreeJob(m_pJob);
                m_pJob = TNULL;
                ATerrainInterface::ms_pSingleton->LoadCollision();
                SetState(STATE_WaitForCollision);
            }
        } else {
            SetState(STATE_WaitForTerrainTextures);
        }
        break;
    case STATE_WaitForCollision:
        ATerrainInterface::ms_pSingleton->Update(0.0f);
        if (!AAssetStreaming::ms_pSingleton->HasActiveJobs())
            SetState(STATE_WaitForTerrainTextures);
        break;
    case STATE_LoadTerrain:
        LoadTerrain(a_fDeltaTime);
        break;
    case STATE_WaitForTerrain:
        ATerrainInterface::ms_pSingleton->Update(0.0f);
        if (!AAssetStreaming::ms_pSingleton->HasActiveJobs())
            SetState(STATE_LoadCollision);
        break;
    case STATE_WaitForTerrainTextures:
        if (!AAssetStreaming::ms_pSingleton->HasActiveJobs() && !ATerrainInterface::ms_pSingleton->HasAnyLODsLoading() && !ATerrainInterface::ms_pSingleton->HasAnyLODsQueued())
            SetState(STATE_LoadParticles);
        break;
    case STATE_LoadParticles:
        if (m_pJob->m_bIsFinished && m_pTexturesJob->m_bIsFinished) {
            TString8 strPath("data/");
            strPath += m_strLevel;
            strPath += "/FXParticles";
            TParticleSystem::s_pSingleton->LoadTRB(m_pTRB, m_pTexturesTRB, strPath.GetBuffer());
            m_pTRB = TNULL;
            m_pTexturesTRB = TNULL;
            AAssetStreaming::ms_pSingleton->FreeJob(m_pJob);
            AAssetStreaming::ms_pSingleton->FreeJob(m_pTexturesJob);
            m_pJob = TNULL;
            m_pTexturesJob = TNULL;
            ABonusGame::ms_pSingleton->Load("data/BonusLevelData.trb");
            SetState(STATE_WaitForBonusData);
        }
        break;
    case STATE_WaitForBonusData:
        if (ABonusGame::ms_pSingleton->IsLoaded() == TTRUE)
            SetState(STATE_LoadNetwork);
        break;
    case STATE_LoadNetwork:
    case STATE_CreateNetwork:
        UpdateNetwork(a_fDeltaTime);
        break;
    case STATE_WaitForPaths:
        if (g_pWaypointData->Update()) {
            TString8 strPath("data/");
            strPath += m_strLevel;
            strPath += "/fxdata.trb";
            TSingleton<AFXCompositionManager>::ms_pSingleton->Load(strPath.GetBuffer());
            SetState(STATE_WaitForEffects);
        }
        break;
    case STATE_WaitForEffects:
        if (TSingleton<AFXCompositionManager>::ms_pSingleton->IsDoneLoading()) {
            TSingleton<AProjectileManager>::ms_pSingleton->StartLoading("data/FXProjectiles.trb");
            ACharacterEffects::ms_pSingleton->Initialise();
            SetState(STATE_WaitForProjectiles);
        }
        break;
    case STATE_WaitForProjectiles:
        if (TSingleton<AProjectileManager>::ms_pSingleton->UpdateLoading()) {
            TINT iLevel = AGameEventManager::ms_pSingleton->GetCurrentLevelNumber();
            if (iLevel == -1)
                iLevel = 1;
            StartLevelSoundLoad(iLevel);
            SetState(STATE_LoadSounds);
        }
        break;
    case STATE_LoadSounds:
        if (!IsLevelSoundLoading()) {
            ADebrisSoundData::ms_pSingleton->Load();
            SetState(STATE_WaitForSounds);
        } else {
            UpdateLevelSoundLoad();
        }
        break;
    case STATE_WaitForSounds:
        if (ADebrisSoundData::ms_pSingleton->IsLoaded() == TTRUE) {
            AGUIManager::ms_pSingleton->LoadLibrary(2);
            AGUIManager::ms_pSingleton->LoadLibrary(3);
            AGUIManager::ms_pSingleton->LoadLibrary(4);
            if (AGameEventManager::ms_pSingleton->IsInBaseCamp())
                AGUIManager::ms_pSingleton->LoadLibrary(5);
            SetState(STATE_WaitForLibraries);
        }
        break;
    case STATE_WaitForLibraries:
        if (!AAssetStreaming::ms_pSingleton->HasActiveJobs())
            SetState(STATE_StartEntities);
        break;
    case STATE_StartEntities: {
        TString8 strLighting;
        GetPath("Lighting.trb", strLighting);
        AWorldLight *pLight = new AWorldLight();
        pLight->Load(strLighting);
        g_iNumLosses = 0;
        TString8 strFolder("data/");
        strFolder += m_strLevel;
        strFolder += "/";
        m_pEntities = new AEntityLoader(strFolder.GetBuffer());
        SetState(STATE_CreateEntities);
        break;
    }
    case STATE_CreateEntities:
        if (!m_pEntities->Update(a_fDeltaTime)) {
            TSingleton<TResetMonitor>::ms_pSingleton->ExitOnReset(1);
            LoadModelSounds();
            delete m_pEntities;
            m_pEntities = TNULL;
            SetState(STATE_FadeOutModel);
        }
        break;
    case STATE_FadeOutModel:
        FadeOutModel(a_fDeltaTime);
        break;
    case STATE_FadeOut:
        if (FadeOut(a_fDeltaTime) == TTRUE) {
            RemoveAll();
            return TTRUE;
        }
        break;
    }

    if (m_pModel) {
        m_pModel->Update(a_fDeltaTime);
        m_pModel->SetAmbientColour(0xD68EE2FF);
        m_pModel->SetUseOwnAmbient(TTRUE);
        TMatrix44 oMatrix = TSingleton<ACameraManager>::ms_pSingleton->GetCurrentCamera()->GetMatrix();
        oMatrix.GetTranslation() += oMatrix.AsBasisVector4(BASISVECTOR_FORWARD) * s_fModelDistance;
        m_pModel->SetMatrix(oMatrix);
        if (m_eState <= STATE_CreateEntities) {
            TFLOAT fOpacity = m_pModel->m_pSceneObject->m_fOpacity;
            if (fOpacity < 1.0f) {
                fOpacity = TMath::Min(fOpacity + a_fDeltaTime * 6.0f, 1.0f);
                m_pModel->m_pSceneObject->SetOpacity(fOpacity);
            }
        }
    }
    return TFALSE;
}

void ALoadLevelState::SetState(STATE a_eState)
{
    m_eState = a_eState;
    switch (a_eState) {
    case STATE_LoadNetwork: {
        TString8 strPath("data/");
        strPath += m_strLevel;
        strPath += "/Network.trb";
        m_pTRB = new TTRB();
        m_pJob = (ATRBLoaderJob *)AAssetStreaming::ms_pSingleton->GetJob(AMainThreadJob::TYPE_TRB);
        m_pJob->InitJob(m_pTRB, strPath.GetBuffer());
        AAssetStreaming::ms_pSingleton->AddMainThreadJob(m_pJob);
        break;
    }
    case STATE_LoadParticles: {
        TString8 strPath("data/");
        strPath += m_strLevel;
        strPath += "/FXParticles.trb";
        m_pTRB = new TTRB();
        m_pJob = (ATRBLoaderJob *)AAssetStreaming::ms_pSingleton->GetJob(AMainThreadJob::TYPE_TRB);
        m_pJob->InitJob(m_pTRB, strPath.GetBuffer());
        AAssetStreaming::ms_pSingleton->AddMainThreadJob(m_pJob);
        strPath = "data/";
        strPath += m_strLevel;
        strPath += "/FXParticles.ttl";
        m_pTexturesTRB = new TTRB();
        m_pTexturesJob = (ATRBLoaderJob *)AAssetStreaming::ms_pSingleton->GetJob(AMainThreadJob::TYPE_TRB);
        m_pTexturesJob->InitJob(m_pTexturesTRB, strPath.GetBuffer());
        AAssetStreaming::ms_pSingleton->AddMainThreadJob(m_pTexturesJob);
        break;
    }
    case STATE_LoadCharacters: {
        m_pCharacters = new ACharacterStreamer(TFALSE);
        TString8 strFolder("data/");
        strFolder += m_strLevel;
        TString8 strList(strFolder);
        strList += "/FileList.txt";
        TFile *pFile = TFile::Create(TString8(strList.GetBuffer()), TFILEMODE_READ);
        pFile->Destroy();
        TSingleton<TResetMonitor>::ms_pSingleton->ExitOnReset(1);
        m_pCharacters->ReadFileList(strFolder.GetBuffer());
        m_pCharacters->StartLoading();
        break;
    }
    case STATE_FindCollision: {
        TCHAR szPath[0x100];
        TStringManager::String8Format(szPath, sizeof(szPath), "Data/Terrain/%s/Models/Collision.trb", m_strLevel.GetBuffer());
        TFile *pFile = TFile::Create(szPath, TFILEMODE_READ);
        if (pFile) {
            m_bCollision = TTRUE;
            pFile->Destroy();
        } else {
            m_bCollision = TFALSE;
        }
        break;
    }
    case STATE_LoadCollision:
        if (m_bCollision) {
            TCHAR szPath[0x100];
            TStringManager::String8Format(szPath, sizeof(szPath), "Data/Terrain/%s/Models/Collision.trb", m_strLevel.GetBuffer());
            m_pJob = (ATRBLoaderJob *)AAssetStreaming::ms_pSingleton->GetJob(AMainThreadJob::TYPE_TRB);
            m_pJob->InitJob(m_pTerrainTRB, szPath);
            AAssetStreaming::ms_pSingleton->AddMainThreadJob(m_pJob);
        }
        break;
    }
}

void ALoadLevelState::Unk7F04116C() {}

void ALoadLevelState::OnInsertion()
{
    AMenuVortex::ms_pSingleton->m_bShown = TTRUE;
    AMenuVortex::ms_pSingleton->m_fAlpha = 1.0f;
    g_oTheApp.m_pRenderer->Update(0.0f);
    g_oTheApp.SetRenderWorld(TFALSE);
    ARenderer::ms_pSingleton->m_bIsLoadingScreen = TTRUE;
    AEntityFramework::Startup();
    for (TINT i = 0; i < 3; i++) {
        m_vSpeeds.m_af[i] = TSingleton<ARandom>::ms_pSingleton->m_oRandom.GetFloatMinMax(1.0f, 2.0f);
        m_vAngles.m_af[i] = TSingleton<ARandom>::ms_pSingleton->m_oRandom.GetFloatMinMax(-g_fPi, g_fPi);
    }
}

void ALoadLevelState::OnRemoval()
{
    AMenuVortex::ms_pSingleton->m_bShown = TFALSE;
    TSingleton<ACameraManager>::ms_pSingleton->GetCurrentCamera()->Lock(TFALSE);
    TSingleton<ACameraManager>::ms_pSingleton->SetCurrentCamera(ACameraManager::CAMERA_Game);
    if (IsTestLevel(m_strLevel) == TTRUE) {
        AGameState *pState = (AGameState *)new (g_apPoolBlocks[0]) AInGameState();
        AGameStateController::ms_pSingleton->PushState(pState);
    } else if (AGameEventManager::ms_pSingleton->m_iContinuing == 1) {
        AGameState *pState = (AGameState *)new (g_apPoolBlocks[0]) AInGameState();
        AGameStateController::ms_pSingleton->PushState(pState);
        AGameEventManager::ms_pSingleton->RestoreAfterLoad();
    } else {
        AGameEventManager::ms_pSingleton->StartLevel();
    }
}

TBOOL ALoadLevelState::IsTestLevel(const TString8 &a_rcLevel)
{
    if (a_rcLevel.CompareNoCase("Level1") == 0 || a_rcLevel.CompareNoCase("TestLevel01") == 0 || a_rcLevel.CompareNoCase("TestLevel02") == 0
        || a_rcLevel.CompareNoCase("TestLevel03") == 0 || a_rcLevel.CompareNoCase("TestLevel04") == 0 || a_rcLevel.CompareNoCase("TestLevel05") == 0
        || a_rcLevel.CompareNoCase("AlsTestLevel") == 0)
        return TTRUE;
    return TFALSE;
}

TBOOL ALoadLevelState::IsBonusLevel(const TString8 &a_rcLevel)
{
    TString8 strLevel(a_rcLevel);
    strLevel.Truncate(5);
    return strLevel.CompareNoCase("Bonus") == 0;
}

void ALoadLevelState::UpdateModels(TFLOAT a_fDeltaTime)
{
    if (m_eState == STATE_WaitForModels) {
        if (!m_pModels->IsLoading(a_fDeltaTime)) {
            if (m_bNoCharacters)
                SetState(STATE_LoadCharacters);
            else
                SetState(STATE_LoadCameras);
        }
    } else {
        if (!m_pCharacters->UpdateLoading(a_fDeltaTime))
            SetState(STATE_LoadCameras);
    }
}

void ALoadLevelState::LoadTerrain(TFLOAT a_fDeltaTime)
{
    TCHAR szPath[0x80];
    TString8 strLevel(m_strLevel);
    TStringManager::String8Format(szPath, sizeof(szPath), "Data/Terrain/%s/%s.trb", strLevel.GetBuffer(), strLevel.GetBuffer());
    TFile *pFile = TFile::Create(szPath, TFILEMODE_READ);
    if (!pFile)
        strLevel = "TestWorld_02";
    pFile->Destroy();
    TStringManager::String8Format(szPath, sizeof(szPath), "Data/Terrain/%s/%s.trb", strLevel.GetBuffer(), strLevel.GetBuffer());
    m_pTerrainTRB = ATerrainInterface::ms_pSingleton->LoadFromFile(szPath, m_bCollision);
    m_pTRB = TNULL;
    SetState(STATE_WaitForTerrain);
}

void ALoadLevelState::LoadCameras(TFLOAT a_fDeltaTime)
{
    TCHAR szPath[0x80];
    AGameCamera *pCamera = (AGameCamera *)TSingleton<ACameraManager>::ms_pSingleton->m_apCameras[ACameraManager::CAMERA_Game];
    TStringManager::String8Format(szPath, sizeof(szPath), "Data/%s/Camera.trb", m_strLevel.GetBuffer());
    pCamera->Load(szPath);
    AScriptedCamera *pScripted = (AScriptedCamera *)TSingleton<ACameraManager>::ms_pSingleton->m_apCameras[ACameraManager::CAMERA_Scripted];
    TStringManager::String8Format(szPath, sizeof(szPath), "%s_cam.trb", m_strLevel.GetBuffer());
    pScripted->InitialiseActor(szPath);
    SetState(STATE_FindCollision);
}

void ALoadLevelState::UpdateNetwork(TFLOAT a_fDeltaTime)
{
    switch (m_eState) {
    case STATE_CreateNetwork:
        if (TSingleton<AAINetwork>::ms_pSingleton->Load(m_pTRB)) {
            m_pTRB->Close();
            delete m_pTRB;
            m_pTRB = TNULL;
            AAssetStreaming::ms_pSingleton->FreeJob(m_pJob);
            m_pJob = TNULL;
            TString8 strPath("data/");
            strPath += m_strLevel;
            strPath += "/Waypoints.trb";
            new AWaypointData(strPath.GetBuffer());
            SetState(STATE_WaitForPaths);
        }
        break;
    case STATE_LoadNetwork:
        if (m_pJob->m_bIsFinished) {
            SetState(STATE_CreateNetwork);
            TSingleton<AAINetwork>::ms_pSingleton->InitLoad();
        }
        break;
    }
}

void ALoadLevelState::CreatePicture()
{
    TFLOAT fWidth, fHeight;
    g_pGUI->GetRootElement()->GetDimensions(fWidth, fHeight);
    fWidth += 1.0f;
    fHeight += 1.0f;
    m_oPicture.Create(fWidth, fHeight);
    TFLOAT fTextAlpha = 0.0f;
    m_oPicture.SetColour(0xFF);
    m_oPicture.SetAlpha(1.0f);
    m_oName.SetAlpha(fTextAlpha);
    m_oHint.SetAlpha(fTextAlpha);
    TCHAR szPicture[0x100];
    GetPictureName(szPicture);
    SetState(STATE_CreateTexts);
}

void ALoadLevelState::GetPictureName(TCHAR *a_szOut)
{
    TString8 strName("bkg_Load_DP_");
    strName += "NTSC_";
    strName += "ENG";
    TStringManager::String8Copy(a_szOut, strName.GetBuffer());
}

void ALoadLevelState::CreateTexts()
{
    AGUIManagerData *pData = AGUIManager::ms_pSingleton->m_pData;
    T2GUIElement *pRoot = AGUIManager::ms_pSingleton->GetSafeArea();
    TINT iName, iHint;
    GetTexts(iName, iHint);
    m_oName.SetAnchors(T2GUIATTACHMENT_BOTTOMCENTER, T2GUIATTACHMENT_BOTTOMCENTER);
    m_oName.SetStyle(&AGUIManager::ms_pSingleton->m_pData->m_oLevelNameText);
    m_oName.ResetColour();
    m_oName.SetAlpha(0.0f);
    if (iName != -1)
        m_oName.ShowText(T2Locale::ms_pSingleton->GetString(iName), TTRUE);
    m_oName.SetTransform(0.0f, -pData->m_fLoadingNameBottom, 0.0f);
    pRoot->AddChildTail(&m_oName);
    m_oHint.SetAnchors(T2GUIATTACHMENT_BOTTOMCENTER, T2GUIATTACHMENT_TOPCENTER);
    m_oHint.SetStyle(&AGUIManager::ms_pSingleton->m_pData->m_oHintText);
    m_oHint.ResetColour();
    m_oHint.SetAlpha(0.0f);
    if (iHint != -1)
        m_oHint.ShowText(T2Locale::ms_pSingleton->GetString(iHint), TTRUE);
    m_oHint.SetTransform(0.0f, -pData->m_fLoadingHintBottom, 0.0f);
    pRoot->AddChildTail(&m_oHint);
    SetState(STATE_LoadPlayers);
}

void ALoadLevelState::CreateModel()
{
    m_pModel = AModelFactory::ms_pSingleton->CreateInstance(m_szModel, TTRUE);
    m_pModel->SetVisible(TTRUE);
    m_pModel->m_uiFlags |= AModelInstance::FLAG_RenderOnLoadingScreen;
    m_pModel->SetUseOwnLight(TTRUE);
    m_pModel->SetUseOwnAmbient(TTRUE);
    m_pModel->SetMatrix(TMatrix44::IDENTITY);
    m_pModel->m_pSceneObject->SetOpacity(0.0f);
    m_pModel->m_uiFlags |= 0xC00;
    PlayAnimation("load");
    ACameraManager *pCameras = TSingleton<ACameraManager>::ms_pSingleton;
    pCameras->SetCurrentCamera(ACameraManager::CAMERA_Free);
    pCameras->GetCurrentCamera()->Lock(TTRUE);
    pCameras->GetCurrentCamera()->LookAt(TVector4(-3.5f, -1.5f, -4.0f, 1.0f), TVector4(-2.0f, -1.5f, 0.0f, 1.0f));
    SetState(STATE_LoadModels);
}

TBOOL ALoadLevelState::IsLevelWithoutCharacters(const TCHAR *a_szLevel)
{
    for (TINT i = 0; i < 4; i++) {
        if (stricmp(a_szLevel, s_aszLevelsWithoutCharacters[i]) == 0)
            return TTRUE;
    }
    return TFALSE;
}

void ALoadLevelState::LoadPlayers()
{
    m_pModels = new ACharacterLoader(TFALSE);
    m_pModels->LoadFileList("Data/CAvatars");
    TSingleton<TResetMonitor>::ms_pSingleton->ExitOnReset(1);
    m_bNoCharacters = IsLevelWithoutCharacters(m_strLevel.GetBuffer());
    if (!m_bNoCharacters) {
        TString8 strFolder("data/");
        strFolder += m_strLevel;
        TString8 strList(strFolder);
        strList += "/FileList.txt";
        TFile *pFile = TFile::Create(TString8(strList.GetBuffer()), TFILEMODE_READ);
        pFile->Destroy();
        TSingleton<TResetMonitor>::ms_pSingleton->ExitOnReset(1);
        m_pModels->LoadFileList(strFolder.GetBuffer());
    }
    for (TINT i = 0; i < 2; i++) {
        if (m_pModels->LoadModel(s_aszModels[i])) {
            TStringManager::String8Copy(m_szModel, s_aszModels[i]);
            break;
        }
    }
    SetState(STATE_WaitForModel);
}

void ALoadLevelState::WaitForModel(TFLOAT a_fDeltaTime)
{
    if (!m_pModels->IsLoading(a_fDeltaTime))
        SetState(STATE_CreateModel);
}

void ALoadLevelState::FadeOutModel(TFLOAT a_fDeltaTime)
{
    TFLOAT fOpacity = m_pModel->m_pSceneObject->m_fOpacity;
    fOpacity -= a_fDeltaTime * 4.0f;
    if (fOpacity <= 0.0f) {
        m_pModel->m_pSceneObject->SetOpacity(0.0f);
        SetState(STATE_FadeOut);
    } else {
        m_pModel->m_pSceneObject->SetOpacity(fOpacity);
    }
}

TBOOL ALoadLevelState::FadeOut(TFLOAT a_fDeltaTime)
{
    m_fFade += a_fDeltaTime * 4.0f;
    if (m_fFade >= 1.0f) {
        m_oPicture.SetAlpha(1.0f);
        m_oName.SetAlpha(0.0f);
        m_oHint.SetAlpha(0.0f);
        return TTRUE;
    }
        m_oPicture.SetAlpha(m_fFade);
        m_oName.SetAlpha(1.0f - m_fFade);
        m_oHint.SetAlpha(1.0f - m_fFade);
    return TFALSE;
}

void ALoadLevelState::GetTexts(TINT &a_riName, TINT &a_riHint)
{
    struct LevelTexts {
        TINT m_iName;
        TINT m_iHint;
        const TCHAR *m_szLevel;
    };
    static const LevelTexts s_aLevels[22] = {
        { 0xBB, 0x15B, "A01L01_sandbar" },
        { 0xBC, 0x15C, "A01L02_cliffship" },
        { 0xBD, 0x15D, "A01L03_shoresurvivor" },
        { 0xBE, 0x15E, "A01L04_crabtown" },
        { 0xBF, 0x15F, "A01L05_bosscarapace" },
        { 0xC0, 0x160, "A02L01_ruinforest" },
        { 0xC1, 0x161, "A02L02_vegtown" },
        { 0xC2, 0x162, "A02L04_bosscabbage" },
        { 0xC3, 0x163, "A03L02_volcanicascent" },
        { 0xC4, 0x164, "A03L03_bossvortex1" },
        { 0xC7, -1, "A01H01_hub" },
        { 0xC7, -1, "A02H01_hub" },
        { 0xC7, -1, "A03H01_hub" },
        { 0xC8, -1, "Bonus01" },
        { 0xC9, -1, "Bonus02" },
        { 0xCA, -1, "Bonus03" },
        { 0xCB, -1, "Bonus04" },
        { 0xCC, -1, "Bonus05" },
        { 0xCD, -1, "Bonus06" },
        { 0xCE, -1, "Bonus07" },
        { 0xCF, -1, "Bonus08" },
        { 0xD0, -1, "Bonus09" },
    };
    // In the base camps, by how far the game is.
    static const TINT s_aiBaseCampHints[8] = { 0x165, 0x166, 0x167, 0x168, 0x169, 0x16A, 0x16B, 0x16C };

    TINT iNumLevels = sizeof(s_aLevels) / sizeof(s_aLevels[0]);
    for (TINT i = 0; i < iNumLevels; i++) {
        if (m_strLevel.CompareNoCase(s_aLevels[i].m_szLevel) == 0) {
            a_riName = s_aLevels[i].m_iName;
            if (a_riName == 0xC7) {
                TINT iHint = AGameEventManager::ms_pSingleton->GetLastDoneLevel() - 1;
                if (iHint >= 0 && iHint < 8)
                    a_riHint = s_aiBaseCampHints[iHint];
                else
                    a_riHint = -1;
            } else {
                a_riHint = s_aLevels[i].m_iHint;
            }
            return;
        }
    }
    a_riName = -1;
    a_riHint = -1;
}

void ALoadLevelState::RemoveAll()
{
    m_oName.RemoveSelf();
    m_oHint.RemoveSelf();
    ARenderer::ms_pSingleton->m_bIsLoadingScreen = TFALSE;
    m_pModel->m_pAnimInterface->StopAllAnims(0.15f);
    m_pModel->SetUseOwnAmbient(TFALSE);
    AModelFactory::ms_pSingleton->DestroyInstance(m_pModel);
}

void ALoadLevelState::PlayAnimation(const TCHAR *a_szName)
{
    TModelAnimInterface *pAnimations = m_pModel->m_pAnimInterface;
    TINT iSequence = pAnimations->GetAnimID(a_szName);
    pAnimations->StopAllAnims(0.15f);
    TAnimation *pAnimation = pAnimations->AddAnim(iSequence, 0.15f, 1.0f, 1.0f);
    pAnimation->SetTime(0.0f);
    pAnimation->m_eState = 0;
}

void ALoadLevelState::OnRender() {}

// A removed function; only its number is left.
static TSTRIPPED TFLOAT ALoadLevelState_Stripped() { return -1.0f; }
