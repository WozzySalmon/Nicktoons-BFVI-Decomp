// TUnk80135254, the icons above the entities.
#include <new>
#include "toshi/TTextureNames.h"
#include "game/TUnk7F07A9E0.h"
#include "game/TUnk80135224.h"
#include "game/TUnk80135254.h"
#include "toshi/TMemory.h"

extern TUnk80135224 *lbl_80135224;

static const TCHAR *s_aszIcons[] = { "LocationIcon", "OldHermitCrab", "LittleCrab", "Tucker", "InsectQueen" };

TUnk80135254::TUnk80135254()
{
    for (TINT i = 0; i < MAX_ICONS; i++) {
        m_apIcons[i] = new TUnk7F07A9E0();
        lbl_80135224->Unk7F0676B4()->AddChildTail(m_apIcons[i]);
    }
}

TUnk80135254::~TUnk80135254()
{
    for (TINT i = 0; i < MAX_ICONS; i++) {
        delete m_apIcons[i];
        m_apIcons[i] = TNULL;
    }
}

void TUnk80135254::Update(TFLOAT a_fDeltaTime)
{
    for (TINT i = 0; i < MAX_ICONS; i++) {
        TUnk7F07A9E0 *pIcon = m_apIcons[i];
        if (pIcon->m_pOwner)
            pIcon->Update(a_fDeltaTime);
    }
}

TUnk7F07A9E0 *TUnk80135254::Unk7F07B2E0(ABaseEntity *a_pEntity, TINT a_iIcon, TBOOL a_bTurns)
{
    TINT iFree = -1;
    for (TINT i = 0; i < MAX_ICONS; i++) {
        if (!m_apIcons[i]->m_pOwner) {
            iFree = i;
            break;
        }
    }
    m_apIcons[iFree]->Unk7F07AAEC(a_pEntity);
    m_apIcons[iFree]->m_bTurns = a_bTurns;
    m_apIcons[iFree]->SetIcon(s_aszIcons[a_iIcon]);
    return m_apIcons[iFree];
}

void TUnk80135254::Unk7F07B38C(TUnk7F07A9E0 *a_pIcon)
{
    if (a_pIcon) {
        for (TINT i = 0; i < MAX_ICONS; i++) {
            if (a_pIcon == m_apIcons[i]) {
                a_pIcon->SetVisible(TFALSE);
                m_apIcons[i]->Unk7F07AAEC(TNULL);
                return;
            }
        }
    }
}

void Unk7F07B40C() {}
void Unk7F07B410() {}
