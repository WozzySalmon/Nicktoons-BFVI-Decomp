#ifndef GAME_TUNK7F0C54F4_H
#define GAME_TUNK7F0C54F4_H

#include "game/TUnk7F0C57D4Type.h"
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
class TUnk7F0C54F4 : public TUnkSingletonBase<TUnk7F0C54F4> {
public:
    enum {
        MAX_ENTITIES = 0x400
    };

    typedef TStack<TUnk7F0C57D4Type *, 128> Types;
    typedef T2Map<TINT, TUnk7F0C5F14Val, TUnk7F0C5F14Comparator> EnemyCounts;

    TUnk7F0C54F4() __asm__("fn_7F0C50AC");
    ~TUnk7F0C54F4();

    // A new entity of the type with this name.
    ABaseEntity *Unk7F0C521C(const TCHAR *a_szName) __asm__("fn_7F0C521C");
    // Puts an entity in the level, and takes it out.
    void Unk7F0C52E8(ABaseEntity *a_pEntity) __asm__("fn_7F0C52E8");
    void Unk7F0C538C(ABaseEntity *a_pEntity) __asm__("fn_7F0C538C");
    // Takes it out and deletes it.
    void Unk7F0C5438(ABaseEntity *a_pEntity) __asm__("fn_7F0C5438");
    void Unk7F0C54A0() __asm__("fn_7F0C54A0");
    // With bit 0 of a_uiFlags only the entities with flag 0x20000.
    void Unk7F0C54F4(TFLOAT a_fDelta, TUINT a_uiFlags) __asm__("fn_7F0C54F4");
    void Unk7F0C5674() __asm__("fn_7F0C5674");
    // The type with this name, loaded if it isn't yet.
    TUnk7F0C57D4Type *Unk7F0C5730(const TCHAR *a_szName) __asm__("fn_7F0C5730");
    TUnk7F0C57D4Type *Unk7F0C57D4(const TCHAR *a_szName, TTRB *a_pTRB) __asm__("fn_7F0C57D4");
    // Sets every entity's last search.
    void Unk7F0C5890(TUINT a_uiSearch) __asm__("fn_7F0C5890");
    // Sends every entity packet 10.
    void Unk7F0C5920() __asm__("fn_7F0C5920");
    // The level needs a_iCount enemies of this kind: more of them with a_bAdd,
    // else at least that many.
    void Unk7F0C59E0(TINT a_iKind, TINT a_iCount, TBOOL a_bAdd) __asm__("fn_7F0C59E0");
    // Makes the enemies.
    void Unk7F0C5B0C() __asm__("fn_7F0C5B0C");
    // Finds the entities in view or close to the player.
    void Unk7F0C5C00() __asm__("fn_7F0C5C00");

    // Takes the next free entry of the table.
    TUnk7F0CFlags *NewFlags(ABaseEntity *a_pOwner)
    {
        TUnk7F0CFlags *pFlags = &m_pFlags[m_iFlagsCount++];
        pFlags->m_pOwner = a_pOwner;
        pFlags->m_iUnk08 = 1;
        return pFlags;
    }

    // Whether a_iIndex is one of the table's entries in use.
    TBOOL IsValidFlags(TINT a_iIndex) const { return a_iIndex < m_iFlagsCount; }

    static TUnk7F0C54F4 *ms_pSingleton __asm__("lbl_8013552C");

    // 0x0 is the empty base.
    T2DList<ABaseEntity> m_oEntities; // 0x4
    Types m_oTypes;                   // 0xC
    TUnk7F0C7868 m_oOctree;           // 0x210
    EnemyCounts m_oEnemyCounts;       // 0x332A0
    TUnk7F0CFlags *m_pFlags;          // 0x332B8: the entities' flags
    TINT m_iFlagsCount;               // 0x332BC
};

extern TUnk7F0C54F4 *lbl_8013552C __asm__("lbl_8013552C");

#endif
