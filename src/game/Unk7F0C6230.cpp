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
#include "game/TUnk7F013714.h"
#include "game/TUnk7F077878.h"
#include "game/ATriggerUtil.h"
#include "game/ABuildPathJobQueue.h"
#include "game/AAnimationPoseFactory.h"
#include "game/TUnk80135250.h"
#include "game/TUnk80135254.h"
#include "game/AEntityHash.h"
#include "game/AGndMotorManager.h"
#include "game/ATRBResourceFactory.h"
#include "game/AWaypointData.h"
#include "game/APlatformManager.h"
#include "game/APickupData.h"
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

extern TINT lbl_80135310 __asm__("lbl_80135310");
extern TINT lbl_80135314 __asm__("lbl_80135314");

void Unk7F0C6230() __asm__("fn_7F0C6230");
void Unk7F0C647C() __asm__("fn_7F0C647C");
void Unk7F0C66E0() __asm__("fn_7F0C66E0");

void Unk7F0C6230()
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
    lbl_80135530->Unk7F0C69C8(pSystem, fMin, fMin, fMax, fMax, iCellsX, iCellsZ);
    Unk7F0BEBB0();
    APickupableComponent::LoadData();
    AShakerComponent::LoadData();
    ACharEntity::InitialiseStatic();
    Unk7F0FF248();
    new AProjectileManager();
    new AEnemyManager();
    AAIMoveProbe::Init();
    AAIJumpTrajectory::Init();
    fn_7F0CB9B4();
    Unk7F11FED8();
    Unk7F12D188();
    Unk7F136094();
    new TUnk7F090230();
    new APickupData();
    new TUnk7F144F04();
    new AGndMotorManager();
    new APlatformManager();
    lbl_801355B0->LoadCounts();
    lbl_801355B0->Unk7F13B9BC();
    new TUnk7F077878();
    new TUnk7F013714();
    new TUnk80135250();
    new TUnk80135254();
}

void Unk7F0C647C()
{
    delete lbl_80135254;
    delete lbl_80135250;
    delete TUnk7F013714::ms_pSingleton;
    delete lbl_8013524C;
    lbl_801355B0->SaveCounts(TNULL);
    lbl_801355B0->Unk7F13B9EC(TNULL);
    delete AProjectileManager::ms_pSingleton;
    AAIJumpTrajectory::Destroy();
    AAIMoveProbe::Destroy();
    AAIWaypoint::sm_FreeList.DeleteAll();
    delete AEnemyManager::ms_pSingleton;
    fn_7F0CBA3C();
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
    delete lbl_8013552C;
    delete AAnimationPoseFactory::ms_pSingleton;
    delete lbl_80135530;
    delete ATRBResourceFactory::ms_pSingleton;
    delete lbl_801355B4;
    delete lbl_8013530C;
    delete lbl_801355BC;
    delete lbl_80135554;
    delete lbl_8013559C;
}

void Unk7F0C66E0()
{
    lbl_8013559C->Update();
    lbl_80135310 = 0;
    lbl_80135314 = 0;
}

// Left out by the original linker; only its constant is left.
static TFLOAT UnkStripped() TSTRIPPED;
static TFLOAT UnkStripped()
{
    return -1.0f;
}
