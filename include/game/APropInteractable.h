#ifndef GAME_APROPINTERACTABLE_H
#define GAME_APROPINTERACTABLE_H

#include "game/AFXCompositionInstance.h"
#include "game/AProp.h"
#include "toshi/T2DynamicVector.h"
#include "toshi/TMatrix44.h"

class APickupableComponent;
class AShakerComponent;
class TUnk7F07A048;
class TUnk7F090298;
class TUnk7F166FE4;
struct AAttackMessage;

// A prop that players can touch, hit and use (0x3D0 bytes). Its data says what
// each of them does. Code in game/Unk7F1208D4.cpp.
class APropInteractable : public AProp {
    TDECLARE_CLASS();

public:
    enum STATE {
        STATE_Idle,
        STATE_Animating,
        STATE_WaitForDestruction,
        STATE_Destroying,
        STATE_WaitForRespawn,
        STATE_PickedUp,
        STATE_FadeOut = 7,
        STATE_FadeIn // it has respawned
    };

    enum FLAG {
        FLAG_Pickupable,
        FLAG_DestroyOnTouch,
        FLAG_AnimateOnTouch,
        FLAG_TriggerOnTouch,
        FLAG_SpawnPickupsOnTouch,
        FLAG_DamageOnTouch,
        FLAG_AnimateOnAttack,
        FLAG_TriggerOnAttack,
        FLAG_SpawnPickupsOnAttack,
        FLAG_DestroyOnInteract,
        FLAG_AnimateOnInteract,
        FLAG_TriggerOnInteract,
        FLAG_SpawnPickupsOnInteract,
        FLAG_DestroyOnTriggered,
        FLAG_AnimateOnTriggered,
        FLAG_SpawnPickupsOnTriggered,
        FLAG_TriggerOnDestroy,
        FLAG_SpawnPickupsOnDestroy,
        FLAG_RespawnOnDestroy,
        FLAG_AnimateOnce,
        FLAG_TriggerOnce,
        FLAG_SpawnPickupsOnce,
        FLAG_HasAnimated,
        FLAG_HasTriggered,
        FLAG_HasSpawnedPickups,
        FLAG_Indestructible,
        FLAG_CameraShakeOnAnimationEnd,
        FLAG_BigBash,        // only a big hit counts
        FLAG_JumpSlam,       // only a jump slam counts
        FLAG_CodedAnimation, // it shakes instead of playing animations
        FLAG_Shaking,
        FLAG_HasExplosionFX,
        FLAG_HasImpactFX,
        FLAG_Timeout,        // it doesn't react now
        FLAG_FadeOutOnAnimationEnd,
        NUM_FLAGS
    };

    class Flags {
    public:
        Flags() TSTRIPPED;
        void Set(TINT a_iFlag) TSTRIPPED;
        void Clear(TINT a_iFlag) TSTRIPPED;
        void Set(TINT a_iFlag, TBOOL a_bSet) TSTRIPPED;
        TBOOL IsSet(TINT a_iFlag) const TSTRIPPED;

        TUINT32 m_auiFlags[2]; // 0x0
    };

    APropInteractable() __asm__("fn_7F120944");
    virtual ~APropInteractable();
    virtual void Tick(TFLOAT a_fDeltaTime) __asm__("fn_7F1227AC");
    virtual void OnLODChanging(TINT a_iLOD) __asm__("Unk7F12273C__17APropInteractablei");
    virtual void PostCreate() __asm__("fn_7F12157C");
    virtual void ProcessParams(AEntityParams *a_pParams) __asm__("fn_7F120BE4");
    virtual void SetVisible(TBOOL a_bVisible) __asm__("Unk7F122E38__17APropInteractablei");
    virtual void HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket) __asm__("fn_7F1216DC");
    virtual TINT Unk7F0C2990() { return TTRUE; }
    virtual TFLOAT Unk7F0C29A0() __asm__("Unk7F1236F4__17APropInteractable");
    virtual TINT Unk7F0C29AC() { return CanBeAttacked(); }
    virtual TBOOL Unk7F0C22DC() __asm__("Unk7F1238E4__17APropInteractable");
    virtual TBOOL Unk7F123AB8() { return CanBeAttacked(); }

private:
    void PlayIdleAnimation() __asm__("Unk7F12165C__17APropInteractable");
    // What each packet does; TTRUE if it did something.
    TBOOL OnTouch(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket) __asm__("fn_7F121CC8");
    TBOOL OnAttack(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket) __asm__("fn_7F121E8C");
    TBOOL OnInteract(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket) __asm__("fn_7F1221F4");
    TBOOL OnTriggered(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket) __asm__("fn_7F1222DC");
    // Whether it is the right kind of hit.
    TBOOL IsHitBy(const AEntityIOPacket &a_rcPacket) __asm__("Unk7F121E18__17APropInteractableP17TUnk7F121E18Event");
    void StartDestruction(ABaseEntity *a_pCaller) __asm__("Unk7F122390__17APropInteractablei");
    void OnDestroyed() __asm__("fn_7F122408");
    void DamageEntity(ABaseEntity *a_pEntity) __asm__("fn_7F1225C0");
    void DamageNearbyEntities() __asm__("fn_7F1226A4");
    TBOOL CanRespawnAt(const TVector4 &a_rcPosition) __asm__("fn_7F122E94");
    void UpdateRespawn(TFLOAT a_fDeltaTime) __asm__("fn_7F122F6C");
    void PlayAnimation(TINT a_iAnim) __asm__("fn_7F123184");
    void TriggerLinks() __asm__("Unk7F123238__17APropInteractable");
    void SpawnPickups(ABaseEntity *a_pCaller) __asm__("fn_7F1232C0");
    void PlayFX(TVector4 a_vPosition, TBOOL a_bExplosion) __asm__("fn_7F123594");
    TBOOL CanBeAttacked() __asm__("fn_7F123730");
    // A rumble effect for the player who hit it.
    void PlayRumble(ABaseEntity *a_pPlayer, TINT a_iEffect) __asm__("Unk7F12385C__17APropInteractableP17APropInteractablei");
    // At once, or with the animation.
    void StartSpawningPickups(ABaseEntity *a_pCaller) __asm__("Unk7F12390C__17APropInteractablei");
    // The button over it.
    void ShowIcon(TBOOL a_bShow) __asm__("Unk7F123954__17APropInteractablei");

public:
    TINT m_iState;              // 0x140
    Flags m_oFlags;             // 0x144
    TINT m_iIdleAnim;           // 0x14C
    TINT m_iInteractAnim;       // 0x150
    TINT m_iDestroyAnim;        // 0x154
    TINT m_iPickupType;         // 0x158: 23 for none
    TINT m_iPickupCount;        // 0x15C
    TINT m_iUnk160;
    ABaseEntity *m_pCaller;     // 0x164: who destroys it, or gets the pickups
    TBOOL m_bSpawnPickups;      // 0x168: after m_fSpawnPickupsDelay
    TINT m_iMaxHitPoints;       // 0x16C: -1 for none
    TINT m_iHitPoints;          // 0x170
    TMatrix44 m_oStartMatrix;   // 0x180
    TFLOAT m_fTimer;            // 0x1C0: of its state
    TFLOAT m_fDestructionDelay; // 0x1C4
    TFLOAT m_fRespawnDelay;     // 0x1C8
    TFLOAT m_fDamageRadius;     // 0x1CC
    TINT m_iDamage;             // 0x1D0
    TINT m_iRecoil;             // 0x1D4
    TFLOAT m_fTimeoutTime;      // 0x1D8
    TFLOAT m_fTimeout;          // 0x1DC
    TFLOAT m_fFadeOutTime;      // 0x1E0
    TFLOAT m_fFadeInTime;       // 0x1E4
    TFLOAT m_fSpawnPickupsDelay; // 0x1E8
    TFLOAT m_fSpawnPickupsTime; // 0x1EC
    APickupableComponent *m_pPickupable; // 0x1F0
    TUnk7F166FE4 *m_pMat;       // 0x1F4
    AShakerComponent *m_pShaker; // 0x1F8
    AFXCompositionInstance m_oExplosionFX; // 0x200
    AFXCompositionInstance m_oImpactFX;    // 0x2D0
    T2DynamicVector<const TClass *> m_oUnk3A0;
    TBOOL m_bDone;              // 0x3B8: it has happened already (a saved game?)
    TBOOL m_bUnlocked;          // 0x3BC
    TINT m_iImpactSound;        // 0x3C0
    TINT m_iExplosionSound;     // 0x3C4
    TUnk7F090298 *m_pShadow;    // 0x3C8
    TUnk7F07A048 *m_pIcon;      // 0x3CC
};

inline APropInteractable::Flags::Flags()
{
    for (TINT i = 0; i < 2; i++)
        m_auiFlags[i] = 0;
}

inline void APropInteractable::Flags::Set(TINT a_iFlag) { m_auiFlags[a_iFlag / 32] |= 1 << (a_iFlag % 32); }
inline void APropInteractable::Flags::Clear(TINT a_iFlag) { m_auiFlags[a_iFlag / 32] &= ~(1 << (a_iFlag % 32)); }

inline void APropInteractable::Flags::Set(TINT a_iFlag, TBOOL a_bSet)
{
    if (a_bSet)
        Set(a_iFlag);
    else
        Clear(a_iFlag);
}

inline TBOOL APropInteractable::Flags::IsSet(TINT a_iFlag) const { return (m_auiFlags[a_iFlag / 32] & (1 << (a_iFlag % 32))) != 0; }

#endif
