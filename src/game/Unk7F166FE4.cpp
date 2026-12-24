// TUnk7F166FE4, a mat that bounces when a player lands on it.
#include <new>
#include "game/ABaseEntity.h"
#include "game/AEntityIOPacket.h"
#include "game/AProp.h"
#include "game/TUnk7F166FE4.h"
#include "toshi/TMemory.h"

TUnk7F166FE4::TUnk7F166FE4(ABaseEntity *a_pOwner) : AEntityComponent(a_pOwner), m_iAnimBounce(-1), m_oEntities(&lbl_80136388, 0, 2) {}

TUnk7F166FE4::~TUnk7F166FE4()
{
    m_oEntities.Clear();
}

void TUnk7F166FE4::FindAnimations()
{
    m_iAnimBounce = ((AProp *)m_pOwner)->CreateManualAnimation("anim_bounce");
}

void TUnk7F166FE4::AddEntity(ABaseEntity *a_pEntity)
{
    if (a_pEntity->GetFlags() & 0x10) {
        // One of each class.
        for (Entities::Iterator it = m_oEntities.Begin(), itEnd = m_oEntities.End(); it != itEnd; ++it) {
            if (*a_pEntity->GetClass() == *it.Value()->GetClass())
                return;
        }
        ABaseEntity *pEntity = a_pEntity;
        m_oEntities.PushBack(pEntity);
        if (m_iAnimBounce != -1)
            ((AProp *)m_pOwner)->AddManualAnimation(m_iAnimBounce, 0.0f, 0.15f, 1.0f, 1.0f);
    }
}

void TUnk7F166FE4::Tick(TFLOAT a_fDeltaTime)
{
    for (TINT i = 0; i < m_oEntities.Size(); i++) {
        AEntityIOPacket oPacket(15, TNULL);
        m_oEntities.At(i)->HandleEntityIO(m_pOwner, oPacket);
    }
    m_oEntities.Clear();
}

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT TUnk7F166FE4_Stripped()
{
    return -1.0f;
}
