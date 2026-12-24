#ifndef GAME_AENTITYICONMANAGER_H
#define GAME_AENTITYICONMANAGER_H

#include "game/TStaticSingleton.h"

class ABaseEntity;
class AEntityIcon;

// The icons above the entities (0x44 bytes). Code in game/AEntityIconManager.cpp.
class AEntityIconManager : public TStaticSingleton<AEntityIconManager> {
public:
    enum {
        MAX_ICONS = 16
    };

    static AEntityIconManager *ms_pSingleton __asm__("lbl_80135254");

    AEntityIconManager();
    ~AEntityIconManager();

    void Update(TFLOAT a_fDeltaTime);
    // An icon above an entity, and takes it away.
    AEntityIcon *AddIcon(ABaseEntity *a_pEntity, TINT a_iIcon, TBOOL a_bTurns);
    void RemoveIcon(AEntityIcon *a_pIcon);

    AEntityIcon *m_apIcons[MAX_ICONS]; // 0x4
};

extern AEntityIconManager *lbl_80135254 __asm__("lbl_80135254");

#endif
