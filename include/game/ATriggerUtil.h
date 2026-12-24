#ifndef GAME_ATRIGGERUTIL_H
#define GAME_ATRIGGERUTIL_H

#include "toshi/T2SList.h"

class ABaseEntity;
class AEntityParams;

// An entity that another one is linked to (0xC bytes): the entity once the
// level has loaded, and its ID.
class ATriggerUtilNode : public T2SList<ATriggerUtilNode>::Node {
public:
    ATriggerUtilNode() : m_pEntity(TNULL), m_iID(-1) {}

    ABaseEntity *m_pEntity; // 0x4
    TINT m_iID;             // 0x8
};

// The entities that a prop or pickup passes its events on to: AProp's second
// parent, at 0x120. (TUnk7F13ED24 in Nicktoons Unite!, by name there.)
class ATriggerUtil {
public:
    typedef T2SList<ATriggerUtilNode> List;

    ATriggerUtil() __asm__("fn_7F0CB7D4");
    virtual ~ATriggerUtil();
    // Reads the IDs.
    virtual void ProcessParams(AEntityParams *a_pProperties);
    // Looks the entities up.
    virtual void PostCreate();
    // Sends them the packet of type Unk7F0CBD18().
    virtual void Unk7F0CBAC4(ABaseEntity *a_pEntity) __asm__("fn_7F0CBAC4");
    // Sends them a packet of type 10.
    virtual void Unk7F0CBC24(ABaseEntity *a_pEntity) __asm__("fn_7F0CBC24");
    virtual TBOOL Unk7F0CBD18() __asm__("fn_7F0CBD18");

    // The entity linked to this one at the given place, or TNULL.
    ABaseEntity *Unk7F0CB934(TINT a_iIndex) __asm__("fn_7F0CB934");
    // Sends them a packet of this type.
    void Unk7F0CBB80(ABaseEntity *a_pEntity, TINT a_iType) __asm__("fn_7F0CBB80");

    List m_oList; // 0x0
};

// Fills the list of free nodes, and frees them.
void fn_7F0CB9B4() __asm__("fn_7F0CB9B4");
void fn_7F0CBA3C() __asm__("fn_7F0CBA3C");

#endif
