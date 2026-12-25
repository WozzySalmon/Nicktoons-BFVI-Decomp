// Unit 0x7F090D4C-0x7F091798: the effects that play at characters (pick-ups and
// boosts), a pool of ten compositions of each type.
#include <new>
#include "toshi/TMemory.h"
#include "game/ACharacterEffects.h"

ACharacterEffects *TSingleton<ACharacterEffects>::ms_pSingleton = TNULL;

ACharacterEffects::ACharacterEffects()
{
    for (TINT i = 0; i < NUM_NODES; i++)
        m_oFreeNodes.PushBack(&m_aNodes[i]);
}

ACharacterEffects::~ACharacterEffects()
{
    m_oUsedNodes.RemoveAll();
    m_oFreeNodes.RemoveAll();
}

void ACharacterEffects::Initialise()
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

TBOOL ACharacterEffects::PlayEffect(AVisibleEntity *a_pEntity, TINT a_eType)
{
    if (IsPlaying(a_pEntity, a_eType) || m_oFreeNodes.IsEmpty())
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
    ACharacterEffectNode *pNode = m_oFreeNodes.PopBack();
    pNode->m_pEntity = a_pEntity;
    pNode->m_pEffect = pEffect;
    TMatrix44 oTransform = TMatrix44::IDENTITY;
    oTransform.SetTranslation(a_pEntity->GetPosition());
    pEffect->TriggerEffect(oTransform);
    m_oUsedNodes.PushBack(pNode);
    return TTRUE;
}

void ACharacterEffects::StopEffect(AVisibleEntity *a_pEntity, TINT a_eType)
{
    T2DList<ACharacterEffectNode>::Iterator it = m_oUsedNodes.Begin();
    TMatrix44 oTransform = TMatrix44::IDENTITY;
    while (it != m_oUsedNodes.End()) {
        ACharacterEffectNode *pNode = it;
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

void ACharacterEffects::StopEffects(AVisibleEntity *a_pEntity)
{
    T2DList<ACharacterEffectNode>::Iterator it = m_oUsedNodes.Begin();
    TMatrix44 oTransform = TMatrix44::IDENTITY;
    while (it != m_oUsedNodes.End()) {
        ACharacterEffectNode *pNode = it;
        ++it;
        if (pNode->GetEntity() == a_pEntity)
            pNode->GetEffect()->Stop();
    }
}

void ACharacterEffects::MoveEffects(AVisibleEntity *a_pEntity, AVisibleEntity *a_pNewEntity)
{
    T2DList<ACharacterEffectNode>::Iterator it = m_oUsedNodes.Begin();
    while (it != m_oUsedNodes.End()) {
        ACharacterEffectNode *pNode = it;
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

TBOOL ACharacterEffects::IsPlaying(AVisibleEntity *a_pEntity, TINT a_eType)
{
    T2DList<ACharacterEffectNode>::Iterator it = m_oUsedNodes.Begin();
    TMatrix44 oTransform = TMatrix44::IDENTITY;
    while (it != m_oUsedNodes.End()) {
        ACharacterEffectNode *pNode = it;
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

void ACharacterEffects::Update(TFLOAT a_fDeltaTime)
{
    T2DList<ACharacterEffectNode>::Iterator it = m_oUsedNodes.Begin();
    TMatrix44 oTransform = TMatrix44::IDENTITY;
    while (it != m_oUsedNodes.End()) {
        ACharacterEffectNode *pNode = it;
        ++it;
        oTransform.SetTranslation(pNode->GetEntity()->GetPosition());
        pNode->GetEffect()->SetTransform(oTransform);
        if (!pNode->GetEffect()->Update(a_fDeltaTime)) {
            pNode->Remove();
            m_oFreeNodes.PushBack(pNode);
        }
    }
}

TFLOAT ACharacterEffects::UnkStripped() const
{
    return -1.0f;
}
