// Unit 0x7F090D4C-0x7F091798: the effects that play at characters (pick-ups and
// boosts), a pool of ten compositions of each type.
#include <new>
#include "toshi/TMemory.h"
#include "game/TUnk7F090D4C.h"

TUnk7F090D4C::TUnk7F090D4C()
{
    for (TINT i = 0; i < NUM_NODES; i++)
        m_oFreeNodes.PushBack(&m_aNodes[i]);
}

TUnk7F090D4C::~TUnk7F090D4C()
{
    m_oUsedNodes.Unk7F05EC1C();
    m_oFreeNodes.Unk7F05EC1C();
}

void TUnk7F090D4C::Unk7F090EDC()
{
    for (TINT i = 0; i < NUM_EFFECTS; i++) {
        m_aEffects[TYPE_AMMOPICKUP][i].Initialize("FXC_AmmoPickUp");
        m_aEffects[TYPE_HEALTHPICKUP][i].Initialize("FXC_HealthPickUp");
        m_aEffects[TYPE_SPEEDBOOST][i].Initialize("Chr_SpeedBoostON");
        m_aEffects[TYPE_DAMAGEBOOST][i].Initialize("Chr_DamageBoostON");
        m_aEffects[TYPE_INVULNERABILITY][i].Initialize("Chr_InvulnerabilityON");
        m_aEffects[TYPE_SPEEDBOOSTPICKUP][i].Initialize("Chr_SpeedBoostPickUp");
        m_aEffects[TYPE_DAMAGEBOOSTPICKUP][i].Initialize("Chr_DamageBoostPickUp");
        m_aEffects[TYPE_INVULNERABILITYPICKUP][i].Initialize("Chr_InvulnerabilityPickUp");
    }
}

TBOOL TUnk7F090D4C::Unk7F090FCC(AVisibleEntity *a_pEntity, TINT a_eType)
{
    if (Unk7F091454(a_pEntity, a_eType) || m_oFreeNodes.IsEmpty())
        return TFALSE;
    AFXCompositionInstance *pEffect = TNULL;
    for (TINT i = 0; i < NUM_EFFECTS; i++) {
        if (m_aEffects[a_eType][i].IsFinished()) {
            pEffect = &m_aEffects[a_eType][i];
            break;
        }
    }
    if (pEffect == TNULL)
        return TFALSE;
    TUnk7F091798Node *pNode = m_oFreeNodes.PopBack();
    pNode->m_pEntity = a_pEntity;
    pNode->m_pEffect = pEffect;
    TMatrix44 oTransform = TMatrix44::IDENTITY;
    oTransform.SetTranslation(a_pEntity->GetPosition());
    pEffect->TriggerEffect(oTransform);
    m_oUsedNodes.PushBack(pNode);
    return TTRUE;
}

void TUnk7F090D4C::Unk7F091164(AVisibleEntity *a_pEntity, TINT a_eType)
{
    T2DList<TUnk7F091798Node>::Iterator it = m_oUsedNodes.Begin();
    TMatrix44 oTransform = TMatrix44::IDENTITY;
    while (it != m_oUsedNodes.End()) {
        TUnk7F091798Node *pNode = it;
        ++it;
        if (pNode->GetEntity() == a_pEntity) {
            for (TINT i = 0; i < NUM_EFFECTS; i++) {
                if (pNode->GetEffect() == &m_aEffects[a_eType][i]) {
                    pNode->GetEffect()->Stop();
                    break;
                }
            }
        }
    }
}

void TUnk7F090D4C::Unk7F0912A0(AVisibleEntity *a_pEntity)
{
    T2DList<TUnk7F091798Node>::Iterator it = m_oUsedNodes.Begin();
    TMatrix44 oTransform = TMatrix44::IDENTITY;
    while (it != m_oUsedNodes.End()) {
        TUnk7F091798Node *pNode = it;
        ++it;
        if (pNode->GetEntity() == a_pEntity)
            pNode->GetEffect()->Stop();
    }
}

void TUnk7F090D4C::Unk7F0913A4(AVisibleEntity *a_pEntity, AVisibleEntity *a_pNewEntity)
{
    T2DList<TUnk7F091798Node>::Iterator it = m_oUsedNodes.Begin();
    while (it != m_oUsedNodes.End()) {
        TUnk7F091798Node *pNode = it;
        ++it;
        if (pNode->GetEntity() == a_pEntity) {
            if (a_pNewEntity == TNULL) {
                pNode->Remove();
                m_oFreeNodes.PushBack(pNode);
            } else {
                pNode->SetEntity(a_pNewEntity);
            }
        }
    }
}

TBOOL TUnk7F090D4C::Unk7F091454(AVisibleEntity *a_pEntity, TINT a_eType)
{
    T2DList<TUnk7F091798Node>::Iterator it = m_oUsedNodes.Begin();
    TMatrix44 oTransform = TMatrix44::IDENTITY;
    while (it != m_oUsedNodes.End()) {
        TUnk7F091798Node *pNode = it;
        ++it;
        if (pNode->GetEntity() == a_pEntity) {
            for (TINT i = 0; i < NUM_EFFECTS; i++) {
                if (pNode->GetEffect() == &m_aEffects[a_eType][i])
                    return TTRUE;
            }
        }
    }
    return TFALSE;
}

void TUnk7F090D4C::Unk7F091590(TFLOAT a_fDeltaTime)
{
    T2DList<TUnk7F091798Node>::Iterator it = m_oUsedNodes.Begin();
    TMatrix44 oTransform = TMatrix44::IDENTITY;
    while (it != m_oUsedNodes.End()) {
        TUnk7F091798Node *pNode = it;
        ++it;
        oTransform.SetTranslation(pNode->GetEntity()->GetPosition());
        pNode->GetEffect()->SetTransform(oTransform);
        if (!pNode->GetEffect()->Update(a_fDeltaTime)) {
            pNode->Remove();
            m_oFreeNodes.PushBack(pNode);
        }
    }
}

TFLOAT TUnk7F090D4C::UnkStripped() const
{
    return -1.0f;
}
