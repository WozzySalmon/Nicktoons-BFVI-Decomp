// The shadows under characters and pickups.
#pragma implementation "AShadowGroundFunctor.h"
#define ASHADOWGROUNDFUNCTOR_DEFINE_INLINES
#include <new>
#include "toshi/TMath.h"
#include "toshi/TMatrix44.h"
#include "game/ABaseEntity.h"
#include "game/AProp.h"
#include "game/ARandom.h"
#include "game/AInstanceRenderer.h"
#include "game/ACollisionManager2.h"
#include "game/ACollisionModelInstance.h"
#include "game/ACollisionObject.h"
#include "game/AShadowGroundFunctor.h"
#include "game/AShadow.h"

struct ShadowColour {
    ShadowColour(TUINT32 a_uiColour) : m_uiColour(a_uiColour) {}

    TUINT32 m_uiColour; // 0x0
};

struct ShadowType {
    const TCHAR *m_szModel; // 0x0
    ShadowColour m_oColour; // 0x4
};

TMatrix44 g_amShadowMatrices[AShadow::MAX_SHADOWS];

// Const, so the constructor can read a name before it stores the position.
extern const ShadowType g_aShadowTypes[];
const ShadowType g_aShadowTypes[] = {
    { "Fx_Shadow.trb", ShadowColour(0xFFFFFFFF) },
    { "Fx_ShadowBright.trb", ShadowColour(0x0094E6FF) },
    { "Fx_ShadowBright.trb", ShadowColour(0xFAA000FF) },
    { "Fx_ShadowBright.trb", ShadowColour(0x6600FFFF) },
    { "Fx_ShadowBright.trb", ShadowColour(0xFF4800FF) },
    { "Fx_ShadowBright.trb", ShadowColour(0xACE400FF) },
    { "Fx_ShadowBright.trb", ShadowColour(0x42C900FF) }
};

// The shadows of this frame, and how many rays were cast in it.
AShadow *AShadow::ms_apShadows[MAX_SHADOWS];
TINT g_iNumShadows = 0;
TINT g_iNumShadowRays = 0;

AShadow::AShadow(TINT a_iType, TFLOAT a_fUnused)
{
    m_vPosition = TVector4::VEC_ZERO;
    m_ucFlags = FLAG_UPDATE;
    m_uiType = a_iType;
    m_uiFrames = 1;
    m_fOpacity = 0.0f;
    m_iModel = AInstanceRenderer::ms_pSingleton->AddModel(g_aShadowTypes[a_iType].m_szModel);
    AInstanceRenderer::ms_pSingleton->SetMaterials(m_iModel);
}

AShadow::~AShadow()
{
    AInstanceRenderer::ms_pSingleton->RemoveModel(m_iModel);
}

void AShadow::Update(const TVector4 &a_rcPosition, ACollisionObject *a_pObject, TBOOL a_bUpdate)
{
    if (m_ucFlags & FLAG_HIDDEN)
        m_ucFlags &= ~FLAG_VISIBLE;
    else
        UpdateVisibility(a_rcPosition, a_pObject, a_bUpdate);
}

void AShadow::UpdateVisibility(const TVector4 &a_rcPosition, ACollisionObject *a_pObject, TBOOL a_bUpdate)
{
    if (g_iNumShadowRays < MAX_RAYS) {
        m_uiFrames--;
        if (m_uiFrames == 0) {
            a_bUpdate = TTRUE;
            g_iNumShadowRays++;
        }
    }
    if (a_bUpdate || (m_ucFlags & FLAG_UPDATE)) {
        m_ucFlags &= ~FLAG_UPDATE;
        FindGround(a_rcPosition, a_pObject);
    }
    if (m_ucFlags & FLAG_VISIBLE) {
        if (m_ucFlags & FLAG_ON_GROUND) {
            if (g_iNumShadows < MAX_SHADOWS)
                ms_apShadows[g_iNumShadows++] = this;
        }
    }
}

void AShadow::FindGround(const TVector4 &a_rcPosition, ACollisionObject *a_pObject)
{
    m_ucFlags &= ~(FLAG_VISIBLE | FLAG_ON_GROUND);
    AShadowGroundFunctor oFunctor;
    TINT iFlags = 0;
    TFLOAT fDistance = 6.0f;
    if (m_uiType == 0)
        fDistance += fDistance;
    ACollisionRayHits oHits;
    TVector4 vStart = a_rcPosition;
    vStart.y -= 0.2f;
    ACollisionObject *pGround =
        ACollisionManager2::ms_pSingleton->CollideRay(vStart, TVector4::VEC_POSY, fDistance, &oHits, a_pObject, &oFunctor, iFlags, ~0xB0, 4);
    m_uiFrames = ARandom::ms_pSingleton->m_oRandom.GetInt(20) + 10;
    if (pGround) {
        ACollisionRayHits *pHits = &oHits;
        TINT iNumHits = pHits->Size();
        TFLOAT fNearest = 9999.0f;
        TINT iNearest = -1;
        for (TINT i = 0; i < iNumHits; i++) {
            ACollisionRayHit &rItem = pHits->At(i);
            if (!rItem.m_pOwner && rItem.m_fDistance < fNearest) {
                fNearest = rItem.m_fDistance;
                iNearest = i;
            }
        }
        if (iNearest >= 0) {
            TVector4 vNormal = GetHitNormal(&pHits->At(iNearest));
            if (vNormal.y <= -0.5f) {
                m_fNormalX = vNormal.x;
                m_fNormalY = vNormal.y;
                m_fNormalZ = vNormal.z;
                m_vPosition = vStart + TVector4::VEC_POSY * fNearest;
                m_vPosition.y -= 0.06f;
                m_fOpacity = 1.0f - (fNearest - 0.2f) * 0.16666667f;
                TMath::Clip(m_fOpacity, 0.0f, 0.967f);
                m_ucFlags |= FLAG_VISIBLE | FLAG_ON_GROUND;
                if (pGround->m_iType == 1 || pGround->m_iType == 2) {
                    // Something that moves: look again in the next frame.
                    if (((ABaseEntity *)pGround->m_pOwner)->IsFlagged(AEntityFlags::FLAG_Platform))
                        m_uiFrames = 1;
                }
            }
        }
    }
}

void AShadow::DrawAll()
{
    if (g_iNumShadows == 0)
        return;
    TMatrix44 *pMatrices = g_amShadowMatrices;
    for (TINT i = 0; i < g_iNumShadows; i++) {
        AShadow *pShadow = ms_apShadows[i];
        TMatrix44 &rMatrix = pMatrices[i];
        rMatrix.AsBasisVector4(BASISVECTOR_UP).Set(pShadow->m_fNormalX, pShadow->m_fNormalY, pShadow->m_fNormalZ, 0.0f);
        rMatrix.AsBasisVector4(BASISVECTOR_RIGHT).Set(-1.0f, 0.0f, 0.0f, 0.0f);
        rMatrix.AsBasisVector4(BASISVECTOR_FORWARD).CrossProduct(rMatrix.AsBasisVector4(BASISVECTOR_RIGHT), rMatrix.AsBasisVector4(BASISVECTOR_UP));
        rMatrix.AsBasisVector4(BASISVECTOR_RIGHT).CrossProduct(rMatrix.AsBasisVector4(BASISVECTOR_FORWARD), rMatrix.AsBasisVector4(BASISVECTOR_UP));
        TVector4 &rTranslation = rMatrix.AsBasisVector4(BASISVECTOR_TRANSLATION);
        rTranslation.z = 0.0f;
        rTranslation.y = 0.0f;
        rTranslation.x = 0.0f;
        rTranslation.w = 1.0f;
    }
    for (TINT i = 0; i < g_iNumShadows; i++) {
        AShadow *pShadow = ms_apShadows[i];
        AInstanceRenderer::ms_pSingleton->Add(pShadow->m_iModel, &g_amShadowMatrices[i], &pShadow->m_vPosition, pShadow->m_fOpacity,
                                         g_aShadowTypes[pShadow->m_uiType].m_oColour.m_uiColour);
    }
    g_iNumShadows = 0;
}

inline TBOOL AShadowGroundFunctor::HitIgnorableObject(ACollisionObject *a_pObject)
{
    return !a_pObject->GetOwner()->IsA(&AProp::ms_oClass);
}

// A removed function; only its number is left.
static TSTRIPPED TFLOAT AShadow_Stripped() { return -1.0f; }
