#ifndef GAME_AENTITYFACTORY_H
#define GAME_AENTITYFACTORY_H

#include "game/AEntityTypeData.h"
#include "game/TUnk7F0C7868.h"
#include "game/TUnk7F0CFlags.h"
#include "game/TUnkSingletonBase.h"
#include "toshi/T2DList.h"
#include "toshi/T2Map.h"
#include "toshi/TStack.h"

class ABaseEntity;
class TTRB;

// How many enemies of a kind the level needs.
class TUnk7F0C5F14Val {
public:
    void Add(TINT a_iCount) { m_iCount += a_iCount; }
    void Need(TINT a_iCount)
    {
        if (m_iCount < a_iCount)
            m_iCount = a_iCount;
    }
    void AddTotal(TINT a_iCount) { m_iTotal += a_iCount; }

    TINT m_iCount; // 0x0
    TINT m_iTotal; // 0x4
};

struct TUnk7F0C5F14Comparator {
    static TINT Compare(TINT a, TINT b) { return a - b; }
};

// The entity system (0x332C0 bytes): makes the level's entities, updates them
// and deletes them. Code in game/Unk7F0C50AC.cpp.
class AEntityFactory : public TUnkSingletonBase<AEntityFactory> {
public:
    enum {
        MAX_ENTITIES = 0x400
    };

    typedef TStack<AEntityTypeData *, 128> Types;
    typedef T2Map<TINT, TUnk7F0C5F14Val, TUnk7F0C5F14Comparator> EnemyCounts;

    AEntityFactory();
    ~AEntityFactory();

    // A new entity of the type with this name.
    ABaseEntity *CreateEntity(const TCHAR *a_szName);
    // Puts an entity in the level, and takes it out.
    void AddEntity(ABaseEntity *a_pEntity);
    void RemoveEntity(ABaseEntity *a_pEntity);
    // Takes it out and deletes it.
    void DestroyEntity(ABaseEntity *a_pEntity);
    void DestroyAllEntities();
    // With bit 0 of a_uiFlags only the entities with flag 0x20000.
    void Tick(TFLOAT a_fDelta, TUINT a_uiFlags);
    void PreRenderUpdate();
    // The type with this name, loaded if it isn't yet.
    AEntityTypeData *AddPrecachedTypeData(const TCHAR *a_szName);
    AEntityTypeData *AddTypeData(const TCHAR *a_szName, TTRB *a_pTRB);
    // Sets every entity's last search.
    void SetAllUnitTimeStamps(TUINT a_uiSearch);
    // Sends every entity packet 10.
    void Unk7F0C5920() __asm__("fn_7F0C5920");
    // The level needs a_iCount enemies of this kind: more of them with a_bAdd,
    // else at least that many.
    void Unk7F0C59E0(TINT a_iKind, TINT a_iCount, TBOOL a_bAdd) __asm__("fn_7F0C59E0");
    // Makes the enemies.
    void CreatePools();
    // Finds the entities in view or close to the player.
    void UpdateEntitiesLOD();

    // Takes the next free entry of the table.
    TUnk7F0CFlags *NewFlags(ABaseEntity *a_pOwner)
    {
        TUnk7F0CFlags *pFlags = &m_pFlags[m_iFlagsCount++];
        pFlags->m_pOwner = a_pOwner;
        pFlags->m_iUnk08 = 1;
        return pFlags;
    }

    static AEntityFactory *ms_pSingleton __asm__("lbl_8013552C");

    // 0x0 is the empty base.
    T2DList<ABaseEntity> m_oEntities; // 0x4
    Types m_oTypes;                   // 0xC
    TUnk7F0C7868 m_oOctree;           // 0x210
    EnemyCounts m_oEnemyCounts;       // 0x332A0
    TUnk7F0CFlags *m_pFlags;          // 0x332B8: the entities' flags
    TINT m_iFlagsCount;               // 0x332BC
};

extern AEntityFactory *lbl_8013552C __asm__("lbl_8013552C");

#endif
