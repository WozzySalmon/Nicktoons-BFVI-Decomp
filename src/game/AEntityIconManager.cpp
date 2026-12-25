// AEntityIconManager, the icons above the entities.
#include <new>
#include "toshi/TTextureNames.h"
#include "game/AEntityIcon.h"
#include "game/AGUIManager.h"
#include "game/AEntityIconManager.h"
#include "toshi/TMemory.h"

AEntityIconManager *AEntityIconManager::ms_pSingleton = TNULL;


static const TCHAR *s_aszIcons[] = { "LocationIcon", "OldHermitCrab", "LittleCrab", "Tucker", "InsectQueen" };

AEntityIconManager::AEntityIconManager()
{
    for (TINT i = 0; i < MAX_ICONS; i++) {
        m_apIcons[i] = new AEntityIcon();
        AGUIManager::ms_pSingleton->GetSafeArea()->AddChildTail(m_apIcons[i]);
    }
}

AEntityIconManager::~AEntityIconManager()
{
    for (TINT i = 0; i < MAX_ICONS; i++) {
        delete m_apIcons[i];
        m_apIcons[i] = TNULL;
    }
}

void AEntityIconManager::Update(TFLOAT a_fDeltaTime)
{
    for (TINT i = 0; i < MAX_ICONS; i++) {
        AEntityIcon *pIcon = m_apIcons[i];
        if (pIcon->m_pOwner)
            pIcon->Update(a_fDeltaTime);
    }
}

AEntityIcon *AEntityIconManager::AddIcon(ABaseEntity *a_pEntity, TINT a_iIcon, TBOOL a_bTurns)
{
    TINT iFree = -1;
    for (TINT i = 0; i < MAX_ICONS; i++) {
        if (!m_apIcons[i]->m_pOwner) {
            iFree = i;
            break;
        }
    }
    m_apIcons[iFree]->SetOwner(a_pEntity);
    m_apIcons[iFree]->m_bTurns = a_bTurns;
    m_apIcons[iFree]->SetIcon(s_aszIcons[a_iIcon]);
    return m_apIcons[iFree];
}

void AEntityIconManager::RemoveIcon(AEntityIcon *a_pIcon)
{
    if (a_pIcon) {
        for (TINT i = 0; i < MAX_ICONS; i++) {
            if (a_pIcon == m_apIcons[i]) {
                a_pIcon->SetVisible(TFALSE);
                m_apIcons[i]->SetOwner(TNULL);
                return;
            }
        }
    }
}

void Unk7F07B40C() {}
void Unk7F07B410() {}
