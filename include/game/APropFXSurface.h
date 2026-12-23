#ifndef GAME_APROPFXSURFACE_H
#define GAME_APROPFXSURFACE_H

#include "game/AFXCompositionInstance.h"
#include "game/AInvisibleEntity.h"
#include "toshi/T2DList.h"

// A surface (of water or ooze) with effects where something comes in, is
// inside and comes out (0x14C0 bytes). Code in game/Unk7F1355AC.cpp.
class APropFXSurface : public AInvisibleEntity {
    TDECLARE_CLASS();

public:
    enum { NUM_SLOTS = 8 };

    enum EFFECT {
        EFFECT_Enter,
        EFFECT_Inside,
        EFFECT_Exit,
        NUM_EFFECTS
    };

    // The effects of one entity.
    struct Slot {
        AFXCompositionInstance m_aEffects[NUM_EFFECTS];
        TBOOL m_bUsed; // 0x270
    };

    // An entity in the surface.
    class Visitor : public T2DList<Visitor>::Node {
    public:
        Visitor() : m_pEntity(TNULL), m_pSlot(TNULL) {}
        // Empty, but it makes DeleteAll test each for TNULL.
        ~Visitor() {}

        ABaseEntity *m_pEntity; // 0x8
        Slot *m_pSlot;          // 0xC
    };

    APropFXSurface();
    virtual ~APropFXSurface();

    virtual void Unk7F0C210C(TFLOAT a_fDeltaTime);
    virtual void Unk7F0C23A4(TUnk7F069E78 *a_pProperties);
    virtual void HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket);

    // Gives all its visitors back to the free ones.
    void RemoveAllVisitors();
    static void InitialiseStatic();
    static void DeinitialiseStatic();
    // The matrix for an effect: on the surface, above or below the position.
    void GetEffectMatrix(const TVector4 &a_rcPosition, TMatrix44 &a_rOut);
    void GetEffectMatrix(ABaseEntity *a_pEntity, TMatrix44 &a_rOut);

    static T2DList<Visitor> ms_oFreeVisitors;

    T2DList<Visitor> m_oVisitors; // 0xA0
    Slot m_aSlots[NUM_SLOTS];     // 0xB0
    TINT m_iSoundID;              // 0x14B0
};

#endif
