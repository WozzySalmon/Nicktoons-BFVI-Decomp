// Unit 0x7F1355AC-0x7F136474: APropFXSurface, a surface that splashes.
#include <new>
#include "game/ACharEntity.h"
#include "game/AEntityIOPacket.h"
#include "game/APropFXSurface.h"
#include "game/AEntityParams.h"
#include "toshi/TMemory.h"
#include "toshi/TStringManager.h"
#include "toshi/TCollision.h"

TINT PlaySoundAtPosition(TINT a_iSound, const TVector4 &a_rcPosition, TINT a_iTrack, TFLOAT a_fDistanceSq) __asm__("PlaySoundAtPosition__FiRC8TVector4if");

TDEFINE_CLASS(APropFXSurface, AInvisibleEntity, 0x10000, 16);
T2DList<APropFXSurface::Visitor> APropFXSurface::ms_oFreeVisitors;

APropFXSurface::APropFXSurface()
    : m_iSoundID(-1)
{
    m_pFlags->m_uFlags |= AEntityFlags::FLAG_FX;
    for (TINT i = 0; i < NUM_SLOTS; i++)
        m_aSlots[i].m_bUsed = TFALSE;
}

APropFXSurface::~APropFXSurface()
{
    RemoveAllVisitors();
}

void APropFXSurface::ProcessParams(AEntityParams *a_pProperties)
{
    AInvisibleEntity::ProcessParams(a_pProperties);
    const TCHAR *szEffect = TNULL;
    a_pProperties->GetValue(&szEffect, "EnterEffectName");
    if (szEffect && TStringManager::String8Length(szEffect)) {
        for (TINT i = 0; i < NUM_SLOTS; i++)
            m_aSlots[i].m_aEffects[EFFECT_Enter].Initialize(szEffect);
        // (True for every name: it should compare with 0.)
        if (TStringManager::String8Compare(szEffect, "Env_SplashOoze_Large") || TStringManager::String8Compare(szEffect, "Env_SplashOoze_Medium") ||
            TStringManager::String8Compare(szEffect, "Env_SplashOoze_Small") || TStringManager::String8Compare(szEffect, "Env_Splash_Large") ||
            TStringManager::String8Compare(szEffect, "Env_Splash_Medium") || TStringManager::String8Compare(szEffect, "Env_Splash_Small"))
            m_iSoundID = 85;
    }
    szEffect = TNULL;
    a_pProperties->GetValue(&szEffect, "InsideEffectName");
    if (szEffect && TStringManager::String8Length(szEffect)) {
        for (TINT i = 0; i < NUM_SLOTS; i++)
            m_aSlots[i].m_aEffects[EFFECT_Inside].Initialize(szEffect);
    }
    szEffect = TNULL;
    a_pProperties->GetValue(&szEffect, "ExitEffectName");
    if (szEffect && TStringManager::String8Length(szEffect)) {
        for (TINT i = 0; i < NUM_SLOTS; i++)
            m_aSlots[i].m_aEffects[EFFECT_Exit].Initialize(szEffect);
    }
}

void APropFXSurface::HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket)
{
    if ((GetFlags() & AEntityFlags::LOD_Mask) != AEntityFlags::LOD_High || a_rcPacket.m_iMessage != AEntityIOPacket::MESSAGE_Touched || ms_oFreeVisitors.IsEmpty())
        return;
    if (!a_pCaller->IsA(&ACharEntity::ms_oClass))
        return;
    if (!TCollision::AABBvsOBB(a_pCaller->GetBasePosition(), a_pCaller->GetHalfSize(), GetCollisionObject()->GetCenter(), GetCollisionObject()->m_oMatrix,
                     GetCollisionObject()->GetHalfSize()))
        return;
    if (a_pCaller->IsFlagged(AEntityFlags::FLAG_Visible)) {
        T2DList<Visitor>::Iterator it = m_oVisitors.Begin();
        T2DList<Visitor>::Iterator itEnd = m_oVisitors.End();
        for (; it != itEnd; ++it) {
            if (a_pCaller == it->m_pEntity)
                return;
        }
        TINT i;
        for (i = 0; i < NUM_SLOTS; i++) {
            if (!m_aSlots[i].m_bUsed && m_aSlots[i].m_aEffects[EFFECT_Enter].IsFinished() && m_aSlots[i].m_aEffects[EFFECT_Inside].IsFinished() &&
                m_aSlots[i].m_aEffects[EFFECT_Exit].IsFinished())
                break;
        }
        if (i < NUM_SLOTS) {
            if (a_rcPacket.m_iMessage == AEntityIOPacket::MESSAGE_Touched) {
                if (m_aSlots[i].m_aEffects[EFFECT_Enter].HasEffect() == TTRUE) {
                    TMatrix44 oMatrix;
                    GetEffectMatrix(a_pCaller, oMatrix);
                    m_aSlots[i].m_aEffects[EFFECT_Enter].TriggerEffect(oMatrix);
                    if (m_iSoundID != -1)
                        PlaySoundAtPosition(m_iSoundID, oMatrix.GetTranslation(), -1, -1.0f);
                }
                Visitor *pVisitor = ms_oFreeVisitors.PopBack();
                pVisitor->m_pEntity = a_pCaller;
                pVisitor->m_pSlot = &m_aSlots[i];
                m_oVisitors.PushBack(pVisitor);
            }
            m_pFlags->m_uFlags |= AEntityFlags::FLAG_AlwaysUpdate;
        }
    }
}

void APropFXSurface::Tick(TFLOAT a_fDeltaTime)
{
    AInvisibleEntity::Tick(a_fDeltaTime);
    TBOOL bBusy = TFALSE;
    for (TINT i = 0; i < NUM_SLOTS; i++) {
        if (m_aSlots[i].m_aEffects[EFFECT_Enter].Update(a_fDeltaTime) == TTRUE)
            bBusy = TTRUE;
        if (m_aSlots[i].m_aEffects[EFFECT_Inside].Update(a_fDeltaTime) == TTRUE)
            bBusy = TTRUE;
        if (m_aSlots[i].m_aEffects[EFFECT_Exit].Update(a_fDeltaTime) == TTRUE)
            bBusy = TTRUE;
    }
    if (!m_oVisitors.IsEmpty()) {
        T2DList<Visitor>::Iterator it = m_oVisitors.Begin();
        while (it != m_oVisitors.End()) {
            Visitor *pVisitor = it;
            ++it;
            TMatrix44 oMatrix;
            if (!(pVisitor->m_pEntity->GetFlags() & AEntityFlags::FLAG_Hashed) || !pVisitor->m_pEntity->IsFlagged(AEntityFlags::FLAG_Visible) ||
                !TCollision::AABBvsOBB(pVisitor->m_pEntity->GetBasePosition(), pVisitor->m_pEntity->GetHalfSize(), GetCollisionObject()->GetCenter(),
                             GetCollisionObject()->m_oMatrix, GetCollisionObject()->GetHalfSize())) {
                if (pVisitor->m_pSlot->m_aEffects[EFFECT_Exit].HasEffect() == TTRUE) {
                    GetEffectMatrix(pVisitor->m_pEntity, oMatrix);
                    pVisitor->m_pSlot->m_aEffects[EFFECT_Exit].TriggerEffect(oMatrix);
                }
                if (pVisitor->m_pSlot->m_aEffects[EFFECT_Inside].HasEffect() == TTRUE)
                    pVisitor->m_pSlot->m_aEffects[EFFECT_Inside].Stop();
                pVisitor->m_pSlot->m_bUsed = TFALSE;
                pVisitor->m_pSlot = TNULL;
                pVisitor->Remove();
                ms_oFreeVisitors.PushBack(pVisitor);
            } else {
                const TVector4 &rcHalfSize = pVisitor->m_pEntity->GetHalfSize();
                TVector4 vEntity = pVisitor->m_pEntity->GetBasePosition();
                // y points down.
                if (vEntity.y - rcHalfSize.y > GetCollisionObject()->GetCenter().y - GetCollisionObject()->GetHalfSize().y) {
                    // It is all below the surface.
                    if (!pVisitor->m_pSlot->m_aEffects[EFFECT_Inside].IsFinished())
                        pVisitor->m_pSlot->m_aEffects[EFFECT_Inside].Stop();
                } else if (pVisitor->m_pSlot->m_aEffects[EFFECT_Inside].HasEffect() == TTRUE) {
                    GetEffectMatrix(pVisitor->m_pEntity, oMatrix);
                    if (pVisitor->m_pSlot->m_aEffects[EFFECT_Inside].IsFinished())
                        pVisitor->m_pSlot->m_aEffects[EFFECT_Inside].TriggerEffect(oMatrix);
                    else
                        pVisitor->m_pSlot->m_aEffects[EFFECT_Inside].SetTransform(oMatrix);
                }
            }
        }
    } else if (!bBusy) {
        m_pFlags->m_uFlags &= ~AEntityFlags::FLAG_AlwaysUpdate;
    }
}

void APropFXSurface::RemoveAllVisitors()
{
    while (!m_oVisitors.IsEmpty())
        ms_oFreeVisitors.PushBack(m_oVisitors.PopBack());
}

void APropFXSurface::InitialiseStatic()
{
    for (TINT i = 0; i < NUM_SLOTS; i++)
        ms_oFreeVisitors.PushBack(new Visitor());
}

void APropFXSurface::DeinitialiseStatic()
{
    ms_oFreeVisitors.DeleteAll();
}

void APropFXSurface::GetEffectMatrix(const TVector4 &a_rcPosition, TMatrix44 &a_rOut)
{
    a_rOut = GetTransform();
    TVector4 vPosition = a_rcPosition;
    vPosition.y = GetCollisionObject()->GetCenter().y - GetCollisionObject()->GetHalfSize().y;
    a_rOut.GetTranslation() = vPosition;
}

void APropFXSurface::GetEffectMatrix(ABaseEntity *a_pEntity, TMatrix44 &a_rOut)
{
    GetEffectMatrix(a_pEntity->GetPosition(), a_rOut);
}

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT APropFXSurface_Stripped()
{
    return -1.0f;
}
