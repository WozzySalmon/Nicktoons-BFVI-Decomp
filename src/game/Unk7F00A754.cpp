// Registers class ARandom.
// Partly decompiled: some class layouts may still be placeholders of the right size.
#include <new>
#include "toshi/TObject.h"
#include "game/AMoviePlayer.h"
#include "game/TUnk80135098.h"
#include "game/ABINKMoviePlayer.h"
#include "toshi/T2Map.h"
#include "toshi/T2Vector.h"
#include "toshi/TVector2.h"
#include "toshi/TInputGCDeviceController.h"

extern AMoviePlayer *lbl_801350A8 __asm__("_t10TSingleton1Z12AMoviePlayer.ms_pSingleton");
void BinkSetSoundOnOff(void *a_hBink, TINT a_iOnOff) __asm__("fn_7F1972D8");

class ARandom {
    TDECLARE_CLASS();

public:
    ARandom() __asm__("fn_7F010F44");

    TUINT8 m_aUnk[0x98];
};

TClass *ARandom::GetClass() const { return &ms_oClass; }
TObject *ARandom::CreateTObject() { return (TObject *)new ARandom(); }
TObject *ARandom::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ARandom(); }
void ARandom::InitialiseClass() {}
void ARandom::DeinitialiseClass() {}
TClass ARandom::ms_oClass("ARandom", &TObject::ms_oClass, ARandom::CreateTObject, ARandom::CreateTObjectInPlace,
                       ARandom::InitialiseClass, ARandom::DeinitialiseClass, 0x10000,
                       sizeof(ARandom), 4);

void AMoviePlayer::SetFullScreen(TBOOL a_bFullscreen) { m_bIsFullscreen = a_bFullscreen; }
void AMoviePlayer::OnCreate() { m_bCreated = TTRUE; }
void AMoviePlayer::OnDestroy() { m_bCreated = TFALSE; }
void AMoviePlayer::OnActivate() {}
void AMoviePlayer::OnDeactivate() {}
TBOOL AMoviePlayer::OnUpdate(TFLOAT a_fDeltaTime) { return TTRUE; }
void AMoviePlayer::Mute(TBOOL a_bMute) { m_bIsMuted = a_bMute; }
TBOOL AMoviePlayer::IsFullScreen() { return m_bIsFullscreen; }
TINT AMoviePlayer::Unk1() { return 0; }
TINT AMoviePlayer::Unk2() { return 0; }
TINT AMoviePlayer::Unk3() { return 0; }
void AMoviePlayer::SetHideMovie(TBOOL a_bHide) { m_bIsHidden = a_bHide; }
void AMoviePlayer::ThrowEvent(TBOOL a_bEvent) { m_SomeEmitter.Throw(a_bEvent); }

TBOOL TUnk80135098::Unk7F00A9E4() { return TFALSE; }

AMoviePlayer *ABINKMoviePlayer::Create()
{
    return new ABINKMoviePlayer();
}

void ABINKMoviePlayer::StopMovie()
{
    CloseMovie();
    ThrowEvent(2);
}

TBOOL ABINKMoviePlayer::IsMoviePlaying() { return m_bIsPlaying; }
TBOOL ABINKMoviePlayer::IsMoviePaused() { return m_bIsPaused; }
TBOOL ABINKMoviePlayer::IsLooping() { return m_bLoop; }

void ABINKMoviePlayer::SoundOff()
{
    if (m_hBink)
        BinkSetSoundOnOff(m_hBink, 0);
}

void ABINKMoviePlayer::SoundOn()
{
    if (m_hBink)
        BinkSetSoundOnOff(m_hBink, 1);
}

void TUnk80135098::Unk7F00A9EC(TINT *a_pOut1, TINT *a_pOut2)
{
    *a_pOut2 = 0;
    *a_pOut1 = 0;
}

TUnk80135098Slot *TUnk80135098::Unk7F00A9FC(TINT a_iIndex)
{
    return &m_aUnk4[a_iIndex];
}

void TUnk80135098::Unk7F00A854(TVector2 *a_pOut, TUnk80135098Slot *a_pSlot)
{
    a_pOut->x = 0.0f;
    a_pOut->y = 0.0f;
    if (a_pSlot->m_pUnk0) {
        TInputGCDeviceController *pController = (TInputGCDeviceController *)a_pSlot->m_pUnk0;
        a_pOut->x = pController->m_fSubStickX;
        a_pOut->y = pController->m_fSubStickY;
    }
}

void TUnk80135098::Unk7F00A884(TVector2 *a_pOut, TUnk80135098Slot *a_pSlot)
{
    a_pOut->x = 0.0f;
    a_pOut->y = 0.0f;
    if (a_pSlot->m_pUnk0) {
        TInputGCDeviceController *pController = (TInputGCDeviceController *)a_pSlot->m_pUnk0;
        a_pOut->x = pController->m_fStickX;
        a_pOut->y = -pController->m_fStickY;
    }
}

// The manager instance stored in lbl_8013509C; only this method's field is
// declared so far.
class TUnk7F00A754Entry {
public:
    TUINT32 m_uiFlags;
    TINT m_iUnk4;
    TUINT8 m_aUnk8[0x10];
};

struct TUnk7F00A754Key {
    TINT m_iUnk0;
    TINT m_iUnk4;
};

class TUnk7F00A754 {
public:
    void Unk7F00D81C();
    TINT Unk7F00D318(TUnk7F00A754Key *a_pKey);
    TUnk7F00A754Entry *Unk7F00D3F4(TINT a_iValue);
    TUnk7F00A754Entry *Unk7F00D430(TINT a_iIndex);
    TBOOL Unk7F00CF24(TINT a_iValue, TINT a_iLimit);

    TUINT8 m_aUnk0[4];
    TINT m_iUnk4;
    TUINT8 m_aUnk8[0x480];
    TUnk7F00A754Entry *m_pEntries;
    TINT m_iNumEntries;
};

void TUnk7F00A754::Unk7F00D81C()
{
    m_iUnk4 = 0;
}

TINT TUnk7F00A754::Unk7F00D318(TUnk7F00A754Key *a_pKey)
{
    for (TINT i = 0; i < 2; i++) {
        if (m_pEntries[i].m_iUnk4 == a_pKey->m_iUnk0)
            return i;
    }
    return -1;
}

TUnk7F00A754Entry *TUnk7F00A754::Unk7F00D3F4(TINT a_iValue)
{
    for (TINT i = 0; i < m_iNumEntries; i++) {
        if (a_iValue == m_pEntries[i].m_iUnk4)
            return &m_pEntries[i];
    }
    return TNULL;
}

TUnk7F00A754Entry *TUnk7F00A754::Unk7F00D430(TINT a_iIndex)
{
    return &m_pEntries[a_iIndex];
}

TBOOL TUnk7F00A754::Unk7F00CF24(TINT a_iValue, TINT a_iLimit)
{
    if (a_iLimit == 999)
        return TTRUE;
    return a_iLimit > a_iValue;
}

// Iterator End() of a T2Map used by the manager in this unit.
struct TUnkMapKey {
    TINT m_iKey;
};

struct TUnkMapValue {
    TINT m_iValue;
};

struct TUnkMapComparator {
    static TINT Compare(const TUnkMapKey &a, const TUnkMapKey &b) { return a.m_iKey - b.m_iKey; }
};

typedef T2Map<TUnkMapKey, TUnkMapValue, TUnkMapComparator> TUnkMap;
typedef TUnkMap::Tree TUnkMapTree;

struct TUnkMap2Key {
    TINT m_iKey;
};

struct TUnkMap2Value {
    TINT m_aiUnk[5];
};

struct TUnkMap2Comparator {
    static TINT Compare(const TUnkMap2Key &a, const TUnkMap2Key &b)
    {
        if (a.m_iKey != b.m_iKey)
            return a.m_iKey < b.m_iKey ? -1 : 1;
        return 0;
    }
};

typedef T2Map<TUnkMap2Key, TUnkMap2Value, TUnkMap2Comparator> TUnkMap2;
typedef TUnkMap2::Tree TUnkMap2Tree;

template <>
TUnkMapTree::T2RedBlackTree(T2Allocator *a_pAllocator);
template <>
TUnkMap::T2Map(T2Allocator *a_pAllocator);
template <>
TUnkMapTree::~T2RedBlackTree();
template <>
TUnkMap::~T2Map();
template <>
TUnkMap2Tree::T2RedBlackTree(T2Allocator *a_pAllocator);
template <>
TUnkMap2::T2Map(T2Allocator *a_pAllocator);
template <>
TUnkMap2Tree::~T2RedBlackTree();
template <>
TUnkMap2::~T2Map();
template <>
TUnkMapTree::Iterator TUnkMapTree::Insert(const TUnkMap::Pair &a_rValue);
template <>
TUnkMap2Tree::Iterator TUnkMap2Tree::Insert(const TUnkMap2::Pair &a_rValue);

template <>
TUnkMap::Iterator TUnkMap::Begin()
{
    return Tree::Begin();
}

template <>
TUnkMap::Iterator TUnkMap::End()
{
    return Tree::End();
}

template <>
TUnkMapTree::T2RedBlackTree(T2Allocator *a_pAllocator) : T2GenericRedBlackTree(a_pAllocator)
{
}

template <>
TUnkMap::T2Map(T2Allocator *a_pAllocator) : Tree(a_pAllocator)
{
}

template <>
TUnkMapTree::~T2RedBlackTree()
{
}

template <>
TUnkMap::~T2Map()
{
}

template <>
TUnkMap2Tree::T2RedBlackTree(T2Allocator *a_pAllocator) : T2GenericRedBlackTree(a_pAllocator)
{
}

template <>
TUnkMap2::T2Map(T2Allocator *a_pAllocator) : Tree(a_pAllocator)
{
}

template <>
TUnkMap2Tree::~T2RedBlackTree()
{
}

template <>
TUnkMap2::~T2Map()
{
}

template <>
TUnkMapTree::Iterator TUnkMapTree::Insert(const TUnkMap::Pair &a_rValue)
{
    Node *pNode = m_pAllocator->New<Node>(a_rValue);
    pNode->m_pRight = &ms_oNil;
    pNode->m_pLeft = &ms_oNil;

    Node *pCurrent = static_cast<Node *>(m_oRoot.m_pLeft);
    Node *pInsertTo = static_cast<Node *>(&m_oRoot);
    while (pCurrent != &ms_oNil) {
        pInsertTo = pCurrent;
        if (TUnkMap::Pair::Compare(pCurrent->m_Value, a_rValue) > 0)
            pCurrent = static_cast<Node *>(pCurrent->m_pLeft);
        else
            pCurrent = static_cast<Node *>(pCurrent->m_pRight);
    }
    pNode->m_pParent = pInsertTo;
    if (pInsertTo == &m_oRoot || TUnkMap::Pair::Compare(pInsertTo->m_Value, a_rValue) > 0)
        pInsertTo->m_pLeft = pNode;
    else
        pInsertTo->m_pRight = pNode;
    T2GenericRedBlackTree::Insert(pNode);
    return pNode;
}

template <>
TUnkMap2Tree::Iterator TUnkMap2Tree::Insert(const TUnkMap2::Pair &a_rValue)
{
    Node *pNode = m_pAllocator->New<Node>(a_rValue);
    pNode->m_pRight = &ms_oNil;
    pNode->m_pLeft = &ms_oNil;

    Node *pCurrent = static_cast<Node *>(m_oRoot.m_pLeft);
    Node *pInsertTo = static_cast<Node *>(&m_oRoot);
    while (pCurrent != &ms_oNil) {
        pInsertTo = pCurrent;
        if (TUnkMap2::Pair::Compare(pCurrent->m_Value, a_rValue) > 0)
            pCurrent = static_cast<Node *>(pCurrent->m_pLeft);
        else
            pCurrent = static_cast<Node *>(pCurrent->m_pRight);
    }
    pNode->m_pParent = pInsertTo;
    if (pInsertTo == &m_oRoot || TUnkMap2::Pair::Compare(pInsertTo->m_Value, a_rValue) > 0)
        pInsertTo->m_pLeft = pNode;
    else
        pInsertTo->m_pRight = pNode;
    T2GenericRedBlackTree::Insert(pNode);
    return pNode;
}

template <>
void T2Vector<TINT, 128>::Clear()
{
    for (TINT i = 0; i < m_iNumElements; i++)
        m_aItems[i] = TINT();
    m_iNumElements = 0;
}

template <>
void T2Vector<TINT, 128>::PushBack(const TINT &a_rItem)
{
    m_aItems[m_iNumElements] = a_rItem;
    m_iNumElements++;
}

void *fn_80028568(TUINT a_uiSize) __asm__("fn_80028568");
void *fn_800285D0(void *a_pMem) __asm__("fn_800285D0");

void *BinkAlloc(TUINT a_uiSize)
{
    return TMalloc(a_uiSize, static_cast<ABINKMoviePlayer *>(lbl_801350A8)->m_pMemBlock, TNULL, -1);
}

void Unk7F010E58(void *a_pMem)
{
    TFree(a_pMem);
}

void *Unk7F010E78(TUINT a_uiSize)
{
    return fn_80028568(a_uiSize);
}

void Unk7F010E98()
{
    fn_800285D0(TNULL);
}


// Makes sure the linker keeps the file of every class that a level can create
// by its name: it copies their TClass objects. Most of these classes are only
// declared in their own files, so the objects are named by their symbols.
#define KEEP_CLASS(SYMBOL)                    \
    {                                         \
        extern TClass g_oClass __asm__(SYMBOL); \
        TClass oCopy = g_oClass;              \
    }

void fn_7F00DAF8() __asm__("fn_7F00DAF8");
void fn_7F00DAF8()
{
    KEEP_CLASS("_11ABaseEntity.ms_oClass")
    KEEP_CLASS("_6ADanny.ms_oClass")
    KEEP_CLASS("_4ABob.ms_oClass")
    KEEP_CLASS("_8APatrick.ms_oClass")
    KEEP_CLASS("_6ATimmy.ms_oClass")
    KEEP_CLASS("_4ASam.ms_oClass")
    KEEP_CLASS("_14ASamPeelerSuit.ms_oClass")
    KEEP_CLASS("_6ASandy.ms_oClass")
    KEEP_CLASS("_10ASquidward.ms_oClass")
    KEEP_CLASS("_7ATucker.ms_oClass")
    KEEP_CLASS("_6ACosmo.ms_oClass")
    KEEP_CLASS("_6AWanda.ms_oClass")
    KEEP_CLASS("_10ATurretBob.ms_oClass")
    KEEP_CLASS("_13APropPlatform.ms_oClass")
    KEEP_CLASS("_9APropDoor.ms_oClass")
    KEEP_CLASS("_12APropTrigger.ms_oClass")
    KEEP_CLASS("_22APropTriggerEnemyGroup.ms_oClass")
    KEEP_CLASS("_18APropTriggerReverb.ms_oClass")
    KEEP_CLASS("_14APropTriggerVO.ms_oClass")
    KEEP_CLASS("_13APropTeleport.ms_oClass")
    KEEP_CLASS("_14APropDeathZone.ms_oClass")
    KEEP_CLASS("_11APropSwitch.ms_oClass")
    KEEP_CLASS("_19APropSwitchPressure.ms_oClass")
    KEEP_CLASS("_17APropInteractable.ms_oClass")
    KEEP_CLASS("_12APropStamper.ms_oClass")
    KEEP_CLASS("_11APropVolume.ms_oClass")
    KEEP_CLASS("_14APropQuicksand.ms_oClass")
    KEEP_CLASS("_13APropWindZone.ms_oClass")
    KEEP_CLASS("_10APropWater.ms_oClass")
    KEEP_CLASS("_8ACounter.ms_oClass")
    KEEP_CLASS("_11APropTurret.ms_oClass")
    KEEP_CLASS("_15APropCheckpoint.ms_oClass")
    KEEP_CLASS("_18APropHUBCheckpoint.ms_oClass")
    KEEP_CLASS("_14APropClimbable.ms_oClass")
    KEEP_CLASS("_10APropTramp.ms_oClass")
    KEEP_CLASS("_13APropCatapult.ms_oClass")
    KEEP_CLASS("_16APropCrustyShell.ms_oClass")
    KEEP_CLASS("_10APropLever.ms_oClass")
    KEEP_CLASS("_8APropSky.ms_oClass")
    KEEP_CLASS("_14APropAIBarrier.ms_oClass")
    KEEP_CLASS("_14APropWaterSoak.ms_oClass")
    KEEP_CLASS("_7APropFX.ms_oClass")
    KEEP_CLASS("_11APropWalkTo.ms_oClass")
    KEEP_CLASS("_13APropStamper2.ms_oClass")
    KEEP_CLASS("_12APropHunting.ms_oClass")
    KEEP_CLASS("_9APropHint.ms_oClass")
    KEEP_CLASS("_10APropMusic.ms_oClass")
    KEEP_CLASS("_15APropDecoration.ms_oClass")
    KEEP_CLASS("_16APropHUBBuilding.ms_oClass")
    KEEP_CLASS("_16APropDestination.ms_oClass")
    KEEP_CLASS("_14APropGenerator.ms_oClass")
    KEEP_CLASS("_25APropTriggerConstantEnemy.ms_oClass")
    KEEP_CLASS("_21APropBonusLevelFinish.ms_oClass")
    KEEP_CLASS("_7AParrot.ms_oClass")
    KEEP_CLASS("_17APropCoconukeTree.ms_oClass")
    KEEP_CLASS("_13APropCoconuke.ms_oClass")
    KEEP_CLASS("_15APropSpawnPoint.ms_oClass")
    KEEP_CLASS("_14APropRipZipper.ms_oClass")
    KEEP_CLASS("_19APropPlayerTeleport.ms_oClass")
    KEEP_CLASS("_14APickupGeneric.ms_oClass")
    KEEP_CLASS("_20APickupParrotFeather.ms_oClass")
    KEEP_CLASS("_26APickupParrotFeatherGolden.ms_oClass")
    KEEP_CLASS("_11APickupAmmo.ms_oClass")
    KEEP_CLASS("_13APickupHealth.ms_oClass")
    KEEP_CLASS("_17APickupSpeedBoost.ms_oClass")
    KEEP_CLASS("_18APickupDamageBoost.ms_oClass")
    KEEP_CLASS("_22APickupInvulnerability.ms_oClass")
    KEEP_CLASS("_19APickupSamPowerSuit.ms_oClass")
    KEEP_CLASS("_17APickupBonusLevel.ms_oClass")
    KEEP_CLASS("_21APickupBonusLevelTime.ms_oClass")
    KEEP_CLASS("_6AEnemy.ms_oClass")
    KEEP_CLASS("_13AEnemyWrapper.ms_oClass")
    KEEP_CLASS("_10ASandGrunt.ms_oClass")
    KEEP_CLASS("_15ASandGruntMelee.ms_oClass")
    KEEP_CLASS("_17ASandGruntMissile.ms_oClass")
    KEEP_CLASS("_12ASandMonster.ms_oClass")
    KEEP_CLASS("_15ATurfGruntMelee.ms_oClass")
    KEEP_CLASS("_12ATurfMonster.ms_oClass")
    KEEP_CLASS("_12ARockMonster.ms_oClass")
    KEEP_CLASS("_19AVolcanicGruntMelee.ms_oClass")
    KEEP_CLASS("_21AVolcanicGruntMissile.ms_oClass")
    KEEP_CLASS("_12AInsectGuard.ms_oClass")
    KEEP_CLASS("_13AFuriousFlora.ms_oClass")
    KEEP_CLASS("_15ACrustyArmoured.ms_oClass")
    KEEP_CLASS("_9ADamnBird.ms_oClass")
    KEEP_CLASS("_14AOozeSandGrunt.ms_oClass")
    KEEP_CLASS("_14AOozeTurfGrunt.ms_oClass")
    KEEP_CLASS("_11AVegieBrute.ms_oClass")
    KEEP_CLASS("_13AAmbientLight.ms_oClass")
    KEEP_CLASS("_17ADirectionalLight.ms_oClass")
    KEEP_CLASS("_11APointLight.ms_oClass")
    KEEP_CLASS("_6ALight.ms_oClass")
    KEEP_CLASS("_13AAmbientSound.ms_oClass")
    KEEP_CLASS("_7AAIHint.ms_oClass")
}

#undef KEEP_CLASS
