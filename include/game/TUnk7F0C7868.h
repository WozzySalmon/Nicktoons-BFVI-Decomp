#ifndef GAME_TUNK7F0C7868_H
#define GAME_TUNK7F0C7868_H

#include "toshi/T2DList.h"
#include "toshi/TVector4.h"

class ABaseEntity;
class TPlane;

// The octree of the level's entities (0x33090 bytes, a part of the entity
// system): a cube cut in 8 again and again, so that whole parts of the level
// out of view are skipped at once. Code in game/Unk7F0C7868.cpp.
class TUnk7F0C7868 {
public:
    enum {
        MAX_ENTITIES = 0x400,
        MAX_NODES = 0x800
    };

    // An entity in a cube's list.
    struct Item : public T2DList<Item>::Node {
        Item() : m_pEntity(TNULL) {}
        ~Item() {}

        ABaseEntity *m_pEntity; // 0x8
    };

    // A cube (0x60 bytes).
    struct Cube : public T2DList<Cube>::Node {
        Cube()
        {
            m_pParent = TNULL;
            m_vCentre.Set(TVector3::VEC_ZERO);
            m_iSize = 0;
            for (TINT i = 7; i >= 0; i--)
                m_apChildren[i] = TNULL;
        }

        TBOOL HasChildren() const
        {
            for (TINT i = 0; i < 8; i++) {
                if (m_apChildren[i])
                    return TTRUE;
            }
            return TFALSE;
        }

        void Reset()
        {
            m_pParent = TNULL;
            m_iSize = 0;
            m_vCentre = TVector3::VEC_ZERO;
        }

        T2DList<Item> m_oItems; // 0x8
        Cube *m_pParent;        // 0x10
        // Bit 0: the high x half, bit 1: the high z half, bit 2: the low y half.
        Cube *m_apChildren[8];  // 0x14
        TVector4 m_vCentre __attribute__((aligned(16))); // 0x40
        TINT m_iSize;           // 0x50: a side's length
    };

    TUnk7F0C7868() __asm__("fn_7F0C7868");
    ~TUnk7F0C7868();

    // Fits the outer cube around the entities.
    void Init(T2DList<ABaseEntity> &a_rEntities) __asm__("fn_7F0C7ADC");
    void Insert(ABaseEntity *a_pEntity) __asm__("fn_7F0C7F7C");
    void Remove(ABaseEntity *a_pEntity) __asm__("fn_7F0C7FC0");
    // Marks the entities in the camera's view.
    void Cull() __asm__("fn_7F0C810C");
    // Finds the entity's cube again after it has moved.
    void Update(ABaseEntity *a_pEntity) __asm__("fn_7F0C8150");
    void DebugDraw() __asm__("fn_7F0C8350");
    // Init has been called.
    TBOOL IsReady() const { return m_bReady; }

private:
    // The part of the cube that the entity fits in, or -1.
    TINT GetChildIndex(ABaseEntity *a_pEntity, Cube *a_pCube) __asm__("fn_7F0C8378");
    void Insert(ABaseEntity *a_pEntity, Cube *a_pCube) __asm__("fn_7F0C8528");
    void Cull(Cube *a_pCube, TINT a_iClipFlags, const TPlane *a_pPlanes) __asm__("fn_7F0C85DC");
    // One of the cube's 8 parts, made if it isn't there yet.
    Cube *GetChild(Cube *a_pCube, TINT a_iIndex) __asm__("fn_7F0C87C8");
    void RemoveItem(ABaseEntity *a_pEntity, Cube *a_pCube) __asm__("fn_7F0C89E4");
    void DebugDraw(Cube *a_pCube, TINT a_iDepth) __asm__("fn_7F0C8A90");
    TBOOL Contains(ABaseEntity *a_pEntity, Cube *a_pCube);
    void AddItem(ABaseEntity *a_pEntity, Cube *a_pCube) TSTRIPPED;

public:
    TBOOL m_bReady;               // 0x0
    Cube m_oRoot;                 // 0x10
    Item m_aItems[MAX_ENTITIES];  // 0x70
    Cube m_aCubes[MAX_NODES];     // 0x3070
    T2DList<Item> m_oFreeItems;   // 0x33070
    T2DList<Cube> m_oFreeCubes;   // 0x33078
    TINT m_iMinSize;              // 0x33080: the smallest cube's
};

#endif
