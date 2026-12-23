#ifndef GAME_TUNK7F090D4C_H
#define GAME_TUNK7F090D4C_H

#include "game/AFXCompositionInstance.h"
#include "game/AVisibleEntity.h"
#include "toshi/T2DList.h"
#include "toshi/TSingleton.h"

class TUnk7F090D4C;

template <> class TSingleton<TUnk7F090D4C> {
public:
    TSingleton();
    ~TSingleton();

    static TUnk7F090D4C *GetSingleton() { return ms_pSingleton; }

    static TUnk7F090D4C *ms_pSingleton __asm__("lbl_8013531C");
};

// A playing effect and the entity it follows (0x10 bytes).
class TUnk7F091798Node : public T2DList<TUnk7F091798Node>::Node {
public:
    TUnk7F091798Node() : m_pEntity(TNULL), m_pEffect(TNULL) {}
    ~TUnk7F091798Node() {}

    AVisibleEntity *GetEntity() const { return m_pEntity; }
    void SetEntity(AVisibleEntity *a_pEntity) { m_pEntity = a_pEntity; }
    AFXCompositionInstance *GetEffect() const { return m_pEffect; }

    AVisibleEntity *m_pEntity;         // 0x8
    AFXCompositionInstance *m_pEffect; // 0xC
};

// The effects that play at characters: a pool of ten compositions of each type
// (0x41B0 bytes). Code in game/Unk7F090D4C.cpp.
class TUnk7F090D4C : public TSingleton<TUnk7F090D4C> {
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

    TUnk7F090D4C();
    virtual ~TUnk7F090D4C();

    void Unk7F090EDC();
    // Plays an effect of a type at an entity, if it isn't playing already.
    TBOOL Unk7F090FCC(AVisibleEntity *a_pEntity, TINT a_eType);
    // Stops an entity's effect of a type.
    void Unk7F091164(AVisibleEntity *a_pEntity, TINT a_eType);
    // Stops all effects of an entity.
    void Unk7F0912A0(AVisibleEntity *a_pEntity);
    // Moves an entity's effects to another one, or frees them.
    void Unk7F0913A4(AVisibleEntity *a_pEntity, AVisibleEntity *a_pNewEntity);
    TBOOL Unk7F091454(AVisibleEntity *a_pEntity, TINT a_eType);
    void Unk7F091590(TFLOAT a_fDeltaTime);
    // The linker left it out; only its -1.0f is there. What it did is unknown.
    TFLOAT UnkStripped() const TSTRIPPED;

    T2DList<TUnk7F091798Node> m_oFreeNodes;                      // 0x4
    T2DList<TUnk7F091798Node> m_oUsedNodes;                      // 0xC
    TUnk7F091798Node m_aNodes[NUM_NODES];                        // 0x14
    AFXCompositionInstance m_aEffects[TYPE_NUMOF][NUM_EFFECTS];  // 0xA0
    // 0x41A0: vtable
};

inline TSingleton<TUnk7F090D4C>::TSingleton()
{
    ms_pSingleton = static_cast<TUnk7F090D4C *>(this);
}

inline TSingleton<TUnk7F090D4C>::~TSingleton()
{
    ms_pSingleton = TNULL;
}

#endif
