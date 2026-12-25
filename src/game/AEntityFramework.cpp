// Unit 0x7F0C6230-0x7F0C6820: makes and deletes the systems that a level
// needs.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TMemory.h"
#include "game/APickupableComponent.h"
#include "game/AShakerComponent.h"
#include "game/AAIJumpTrajectory.h"
#include "game/AAIMoveProbe.h"
#include "game/AAINetwork.h"
#include "game/AAIWaypoint.h"
#include "game/ACharEntity.h"
#include "game/GameWorld.h"
#include "game/ADebrisSoundData.h"
#include "game/APlayerHud.h"
#include "game/ATriggerUtil.h"
#include "game/ABuildPathJobQueue.h"
#include "game/AAnimationPoseFactory.h"
#include "game/AUsePromptManager.h"
#include "game/AEntityIconManager.h"
#include "game/AEntityHash.h"
#include "game/AGndMotorManager.h"
#include "game/ATRBResourceFactory.h"
#include "game/AWaypointData.h"
#include "game/APlatformManager.h"
#include "game/APickupData.h"
#include "game/AEntityFramework.h"
#include "toshi/TMath.h"

void Unk7F07B40C();
void Unk7F07B410();
// Make the pools that the components, the characters and the props use, and
// delete them.
void Unk7F0BEBB0() __asm__("InitialiseData__18AGndMotorComponent");
void Unk7F0BEC6C() __asm__("DeinitialiseData__18AGndMotorComponent");
void Unk7F0FF248() __asm__("InitialiseStatic__13APlayerEntity");
void Unk7F0FF398() __asm__("DeinitialiseStatic__13APlayerEntity");
void Unk7F11FED8() __asm__("CreateVictims__14APropDeathZone");
void Unk7F11FF30() __asm__("DeleteVictims__14APropDeathZone");
void Unk7F12D188() __asm__("InitialiseStatic__13APropWindZone");
void Unk7F12D1E0() __asm__("DeinitialiseStatic__13APropWindZone");
void Unk7F136094() __asm__("InitialiseStatic__14APropFXSurface");
void Unk7F1360FC() __asm__("DeinitialiseStatic__14APropFXSurface");

extern TINT g_iNumShadows;
extern TINT g_iNumShadowRays;


void AEntityFramework::Startup()
{
    // The level, in 16 m cells.
    const TFLOAT fMin = -1200.0f, fMax = 1200.0f;
    new ATRBResourceFactory();
    new AEntityHash();
    new AAnimationPoseFactory();
    new AAINetwork();
    new ABuildPathJobQueue();
    Unk7F07B40C();
    AEntityFactory *pSystem = new AEntityFactory();
    TINT iCellsX = TMath::Round((fMax - fMin) / 16.0f);
    TINT iCellsZ = TMath::Round((fMax - fMin) / 16.0f);
    AEntityHash::ms_pSingleton->Init(pSystem, fMin, fMin, fMax, fMax, iCellsX, iCellsZ);
    Unk7F0BEBB0();
    APickupableComponent::LoadData();
    AShakerComponent::LoadData();
    ACharEntity::InitialiseStatic();
    Unk7F0FF248();
    new AProjectileManager();
    new AEnemyManager();
    AAIMoveProbe::Init();
    AAIJumpTrajectory::Init();
    InitialiseTriggerNodes();
    Unk7F11FED8();
    Unk7F12D188();
    Unk7F136094();
    new ALevelEffects();
    new APickupData();
    new ALightManager();
    new AGndMotorManager();
    new APlatformManager();
    APickupManager::ms_pSingleton->LoadCounts();
    APickupManager::ms_pSingleton->LoadDemolitionCounts();
    new APlayerHud();
    new ADebrisSoundData();
    new AUsePromptManager();
    new AEntityIconManager();
}

void AEntityFramework::Shutdown()
{
    delete AEntityIconManager::ms_pSingleton;
    delete AUsePromptManager::ms_pSingleton;
    delete ADebrisSoundData::ms_pSingleton;
    delete APlayerHud::ms_pSingleton;
    APickupManager::ms_pSingleton->SaveCounts(TNULL);
    APickupManager::ms_pSingleton->SaveDemolitionCounts(TNULL);
    delete AProjectileManager::ms_pSingleton;
    AAIJumpTrajectory::Destroy();
    AAIMoveProbe::Destroy();
    AAIWaypoint::sm_FreeList.DeleteAll();
    delete AEnemyManager::ms_pSingleton;
    DestroyTriggerNodes();
    Unk7F11FF30();
    Unk7F12D1E0();
    Unk7F1360FC();
    Unk7F0BEC6C();
    APickupableComponent::UnloadData();
    AShakerComponent::UnloadData();
    ACharEntity::DeinitialiseStatic();
    Unk7F0FF398();
    delete AAINetwork::ms_pSingleton;
    delete AJobQueue::ms_Instance;
    Unk7F07B410();
    delete AEntityFactory::ms_pSingleton;
    delete AAnimationPoseFactory::ms_pSingleton;
    delete AEntityHash::ms_pSingleton;
    delete ATRBResourceFactory::ms_pSingleton;
    delete APickupData::ms_pSingleton;
    delete g_pLevelEffects;
    delete g_pLightManager;
    delete g_pWaypointData;
    delete g_pPlatformManager;
}

void AEntityFramework::PreTick()
{
    g_pPlatformManager->Update();
    g_iNumShadows = 0;
    g_iNumShadowRays = 0;
}

// Left out by the original linker; only its constant is left.
static TFLOAT UnkStripped() TSTRIPPED;
static TFLOAT UnkStripped()
{
    return -1.0f;
}
