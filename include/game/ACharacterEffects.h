#ifndef GAME_ACHARACTEREFFECTS_H
#define GAME_ACHARACTEREFFECTS_H

#include "game/AFXCompositionInstance.h"
#include "game/AVisibleEntity.h"
#include "toshi/T2DList.h"
#include "toshi/TSingleton.h"

class ACharacterEffects;

template <> class TSingleton<ACharacterEffects> {
public:
    TSingleton();
    ~TSingleton();

    static ACharacterEffects *GetSingleton() { return ms_pSingleton; }

    static ACharacterEffects *ms_pSingleton __asm__("lbl_8013531C");
};

// A playing effect and the entity it follows (0x10 bytes).
class ACharacterEffectNode : public T2DList<ACharacterEffectNode>::Node {
public:
    ACharacterEffectNode() : m_pEntity(TNULL), m_pEffect(TNULL) {}
    ~ACharacterEffectNode() {}

    AVisibleEntity *GetEntity() const { return m_pEntity; }
    void SetEntity(AVisibleEntity *a_pEntity) { m_pEntity = a_pEntity; }
    AFXCompositionInstance *GetEffect() const { return m_pEffect; }

    AVisibleEntity *m_pEntity;         // 0x8
    AFXCompositionInstance *m_pEffect; // 0xC
};

// The effects that play at characters: a pool of ten compositions of each type
// (0x41B0 bytes). Code in game/ACharacterEffects.cpp.
class ACharacterEffects : public TSingleton<ACharacterEffects> {
public:
    enum {
        TYPE_AMMOPICKUP,
        TYPE_HEALTHPICKUP,
        TYPE_SPEEDBOOST,
        TYPE_DAMAGEBOOST,
        TYPE_INVULNERABILITY,
        TYPE_SPEEDBOOSTPICKUP,
        TYPE_DAMAGEBOOSTPICKUP,
        TYPE_INVULNERABILITYPICKUP,
        TYPE_NUMOF
    };

    enum {
        NUM_EFFECTS = 10, // of each type
        NUM_NODES = 8
    };

    ACharacterEffects();
    virtual ~ACharacterEffects();

    void Initialise();
    // Plays an effect of a type at an entity, if it isn't playing already.
    TBOOL PlayEffect(AVisibleEntity *a_pEntity, TINT a_eType);
    // Stops an entity's effect of a type.
    void StopEffect(AVisibleEntity *a_pEntity, TINT a_eType);
    // Stops all effects of an entity.
    void StopEffects(AVisibleEntity *a_pEntity);
    // Moves an entity's effects to another one, or frees them.
    void MoveEffects(AVisibleEntity *a_pEntity, AVisibleEntity *a_pNewEntity);
    TBOOL IsPlaying(AVisibleEntity *a_pEntity, TINT a_eType);
    void Update(TFLOAT a_fDeltaTime);
    // The linker left it out; only its -1.0f is there. What it did is unknown.
    TFLOAT UnkStripped() const TSTRIPPED;

    T2DList<ACharacterEffectNode> m_oFreeNodes;                      // 0x4
    T2DList<ACharacterEffectNode> m_oUsedNodes;                      // 0xC
    ACharacterEffectNode m_aNodes[NUM_NODES];                        // 0x14
    AFXCompositionInstance m_aEffects[TYPE_NUMOF][NUM_EFFECTS];  // 0xA0
    // 0x41A0: vtable
};

inline TSingleton<ACharacterEffects>::TSingleton()
{
    ms_pSingleton = static_cast<ACharacterEffects *>(this);
}

inline TSingleton<ACharacterEffects>::~TSingleton()
{
    ms_pSingleton = TNULL;
}

#endif
