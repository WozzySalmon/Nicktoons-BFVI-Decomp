// AModelFXBreakpointComponent, which plays the effects of the breakpoints in the animations of
// an entity's own model.
// Copies of the tables of AShadowGroundFunctor and ATRBResource are here too.
#pragma implementation "ATRBResource.h"
#pragma implementation "AShadowGroundFunctor.h"
#define ATRBRESOURCE_SECOND_COPY

#include <new>
#include "game/ABaseEntity.h"
#include "game/ACollisionFunctor.h"
#include "game/AEntityComponents.h"
#include "game/AFXCompositionInstance.h"
#include "game/AModelInstance.h"
#include "game/ACollisionManager2.h"
#include "game/AModelFXBreakpointComponent.h"
#include "game/ACollisionModelInstance.h"
#include "toshi/TMath.h"
#include "toshi/TMemory.h"
#include "toshi/TModelAnimInterface.h"
#include "toshi/TSkeleton.h"
#include "toshi/TStringManager.h"

extern const TFLOAT g_fHalfPi __asm__("lbl_80136CB0");
extern "C" TFLOAT fn_7F1E8EE8(TFLOAT a_fValue); // tan

#include "game/ATRBResourceFactory.h"
#include "game/AShadowGroundFunctor.h"

static inline TFLOAT DegToRad(TFLOAT a_fDeg) { return a_fDeg * 0.017453294f; }

// Its data file.
class AModelFXBreakpointResource : public ATRBResource {
public:
    AModelFXBreakpointResource(const TCHAR *a_szName, const TCHAR *a_szPath) : ATRBResource(a_szName, a_szPath) {}
    virtual ~AModelFXBreakpointResource() {}
    virtual const TCHAR *GetExtension() { return "FXBreakpoints.trb"; }
};

AModelFXBreakpointComponent::AModelFXBreakpointComponent(ABaseEntity *a_pEntity)
    : AEntityComponent(a_pEntity), m_pResource(TNULL), m_pModel(TNULL), m_pCompositions(TNULL), m_pData(TNULL)
{
    for (TINT i = 0; i < MAX_ACTIVE_FX; i++)
        m_apActiveFX[i] = TNULL;
}

AModelFXBreakpointComponent::~AModelFXBreakpointComponent()
{
    delete[] m_pCompositions;
    m_pCompositions = TNULL;
    if (m_pResource)
        ATRBResourceFactory::ms_pSingleton->DestroyResource(m_pResource);
}

void AModelFXBreakpointComponent::Initialize(const TCHAR *a_szModelName, AEntityModelComponent *a_pModel)
{
    m_pModel = a_pModel;
    TString8 strName(m_pOwner->m_pTypeData->m_strName.GetBuffer());
    strName += "FXBreakpointCompResource";
    ATRBResourceFactory *pFactory = ATRBResourceFactory::ms_pSingleton;
    m_pResource = pFactory->GetResource<AModelFXBreakpointResource>(strName.GetBuffer(), m_pOwner->m_pTypeData->m_strName.GetBuffer());
    const TCHAR *szFile = a_szModelName;
    for (const TCHAR *pSlash = TStringManager::String8FindChar(szFile, '/'); pSlash; pSlash = TStringManager::String8FindChar(szFile, '/'))
        szFile = pSlash + 1;
    TCHAR szName[64];
    TStringManager::String8Copy(szName, szFile);
    TStringManager::String8ToLowerCase(szName);
    m_pData = (Data *)m_pResource->GetTRBData(szName);
    if (m_pData) {
        TModelAnimInterface *pAnimInterface = m_pModel->m_pModelInstance->m_pAnimInterface;
        m_pCompositions = new AFXCompositionInstance[m_pData->m_iNumFX];
        for (TINT i = 0; i < m_pData->m_iNumFX; i++) {
            m_pData->m_pFX[i].m_iAnimationID = pAnimInterface->GetAnimID(m_pData->m_pFX[i].m_szAnimation);
            m_pData->m_pFX[i].m_iIndex = i;
            m_pCompositions[i].Initialize(m_pData->m_pFX[i].m_szComposition);
        }
    }
}

void AModelFXBreakpointComponent::Tick(TFLOAT a_fDeltaTime)
{
    if (!m_pData)
        return;
    for (TINT i = 0; i < m_pData->m_iNumFX; i++)
        m_pCompositions[i].Update(a_fDeltaTime);
    UpdateBoneAttachedFX();
    if ((m_pOwner->GetFlags() & 0xE00) != 0x800 || !IsEnabled())
        return;

    TModelAnimInterface *pAnimInterface = m_pModel->m_pModelInstance->m_pAnimInterface;
    for (TINT i = 0; i < m_pData->m_iNumFX; i++) {
        FX &rFX = m_pData->m_pFX[i];
        TAnimation *pAnimation = pAnimInterface->GetAnimation(rFX.m_iAnimationID);
        if (pAnimation) {
            if (rFX.m_iIndex < 0)
                continue;
            TBOOL bAttached = TFALSE;
            if (rFX.m_uiFlags & AFXBreakpointComponent::FXFLAG_Attached) {
                for (TINT j = 0; j < MAX_ATTACHED_FX; j++) {
                    if (m_aAttached[j].m_pFX == &rFX) {
                        bAttached = TTRUE;
                        break;
                    }
                }
            }
            // The animation passed the breakpoint in this frame.
            TFLOAT fSeqTime = pAnimation->m_fSeqTime;
            TFLOAT fSpeed = pAnimation->m_fSpeed;
            if (!bAttached && fSeqTime > rFX.m_fTime && fSeqTime - a_fDeltaTime * fSpeed <= rFX.m_fTime &&
                (!(rFX.m_uiFlags & AFXBreakpointComponent::FXFLAG_Climbing) || rFX.m_iVariant == -1) && (!(rFX.m_uiFlags & AFXBreakpointComponent::FXFLAG_Surface) || rFX.m_iVariant == -1)) {
                TBOOL bActive = TFALSE;
                for (TINT j = 0; j < MAX_ACTIVE_FX; j++) {
                    if (m_apActiveFX[j] == &m_pData->m_pFX[i])
                        bActive = TTRUE;
                }
                if (!bActive) {
                    TriggerBreakpoint(&m_pData->m_pFX[i]);
                    TINT iSlot = -1;
                    for (TINT j = 0; j < MAX_ACTIVE_FX; j++) {
                        iSlot = j;
                        if (!m_apActiveFX[iSlot]) {
                            m_apActiveFX[iSlot] = &m_pData->m_pFX[i];
                            break;
                        }
                    }
                }
            } else {
                for (TINT j = 0; j < MAX_ACTIVE_FX; j++) {
                    if (m_apActiveFX[j] == &m_pData->m_pFX[i]) {
                        m_apActiveFX[j] = TNULL;
                        break;
                    }
                }
            }
        } else {
            for (TINT j = 0; j < MAX_ATTACHED_FX; j++) {
                if (m_aAttached[j].m_pFX && m_aAttached[j].m_pFX->m_iAnimationID == rFX.m_iAnimationID &&
                    (m_aAttached[j].m_pFX->m_uiFlags & AFXBreakpointComponent::FXFLAG_Attached))
                    m_aAttached[j].m_pComposition->Stop();
            }
            for (TINT j = 0; j < MAX_ACTIVE_FX; j++) {
                if (m_apActiveFX[j] == &m_pData->m_pFX[i]) {
                    m_apActiveFX[j] = TNULL;
                    break;
                }
            }
        }
    }
}

void AModelFXBreakpointComponent::TriggerBreakpoint(FX *a_pFX)
{
    if (a_pFX->m_iBone >= 0) {
        TMatrix44 oBone;
        m_pModel->m_pModelInstance->GetBoneMatrix(a_pFX->m_iBone, &oBone);
        if (a_pFX->m_uiFlags & AFXBreakpointComponent::FXFLAG_NoRotation) {
            TMatrix44 oTransform = TMatrix44::IDENTITY;
            oTransform.SetTranslation3(oBone.GetTranslation3());
            m_pCompositions[a_pFX->m_iIndex].TriggerEffect(oTransform);
        } else if (a_pFX->m_uiFlags & AFXBreakpointComponent::FXFLAG_Decal) {
            ComputeDecalMatrix(oBone);
            m_pCompositions[a_pFX->m_iIndex].TriggerEffect(oBone);
        } else
            m_pCompositions[a_pFX->m_iIndex].TriggerEffect(oBone);

        TBOOL bAttached = TFALSE;
        TINT iFree = -1;
        for (TINT i = 0; i < MAX_ATTACHED_FX; i++) {
            if (a_pFX == m_aAttached[i].m_pFX)
                bAttached = TTRUE;
            else if (!m_aAttached[i].m_pFX)
                iFree = i;
        }
        if (!bAttached && iFree >= 0) {
            m_aAttached[iFree].m_pFX = a_pFX;
            m_aAttached[iFree].m_pComposition = &m_pCompositions[a_pFX->m_iIndex];
        }
    } else if (a_pFX->m_uiFlags & AFXBreakpointComponent::FXFLAG_Decal) {
        TMatrix44 oTransform;
        m_pModel->m_pModelInstance->GetMatrix(oTransform);
        ComputeDecalMatrix(oTransform);
        m_pCompositions[a_pFX->m_iIndex].TriggerEffect(oTransform);
    } else {
        TMatrix44 oTransform;
        m_pModel->m_pModelInstance->GetMatrix(oTransform);
        m_pCompositions[a_pFX->m_iIndex].TriggerEffect(oTransform);
    }
}

void AModelFXBreakpointComponent::UpdateBoneAttachedFX()
{
    for (TINT i = 0; i < MAX_ATTACHED_FX; i++) {
        if (m_aAttached[i].m_pFX) {
            if (m_aAttached[i].m_pComposition->IsFinished()) {
                m_aAttached[i].m_pFX = TNULL;
                m_aAttached[i].m_pComposition = TNULL;
            } else {
                TMatrix44 oBone;
                m_pModel->m_pModelInstance->GetBoneMatrix(m_aAttached[i].m_pFX->m_iBone, &oBone);
                if (m_aAttached[i].m_pFX->m_uiFlags & AFXBreakpointComponent::FXFLAG_NoRotation) {
                    TMatrix44 oTransform = TMatrix44::IDENTITY;
                    oTransform.SetTranslation3(oBone.GetTranslation3());
                    m_aAttached[i].m_pComposition->SetTransform(oTransform);
                } else
                    m_aAttached[i].m_pComposition->SetTransform(oBone);
            }
        }
    }
}

void AModelFXBreakpointComponent::SetVisible(TBOOL a_bVisible)
{
    m_bEnabled = a_bVisible;
    if (m_pData && !a_bVisible) {
        for (TINT i = 0; i < m_pData->m_iNumFX; i++)
            m_pCompositions[i].Stop();
        for (TINT i = 0; i < MAX_ACTIVE_FX; i++)
            m_apActiveFX[i] = TNULL;
        for (TINT i = 0; i < MAX_ATTACHED_FX; i++) {
            m_aAttached[i].m_pFX = TNULL;
            m_aAttached[i].m_pComposition = TNULL;
        }
    }
}

void AModelFXBreakpointComponent::ComputeDecalMatrix(TMatrix44 &a_rMatrix)
{
    TVector4 vPosition = a_rMatrix.GetTranslation();
    AShadowGroundFunctor oFunctor;
    TFLOAT fDistance = 6.0f;
    ACollisionRayHits oHits;
    ACollisionObject *pGround = ACollisionManager2::GetSingleton()->CollideRay(vPosition + TVector4::VEC_NEGY * 0.1f, TVector4::VEC_POSY, fDistance, &oHits,
                                                                     m_pOwner->GetCollisionObject(), &oFunctor, 0, -0xB1, 4);
    if (pGround) {
        TVector4 vNormal = TVector4::VEC_NEGY;
        if (pGround->m_iType == 0)
            vNormal = GetHitNormal(oHits.GetArray());
        vNormal.ClampLengthXZ(vNormal.y * fn_7F1E8EE8(g_fHalfPi - DegToRad(50.0f)));
        vNormal.Normalise();
        a_rMatrix.LookAtDirection(vNormal, TVector4::VEC_NEGY);
        a_rMatrix.Unk7F293218(-g_fHalfPi);
    } else
        a_rMatrix.Identity();
    a_rMatrix.SetTranslation(vPosition);
}

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT AModelFXBreakpointComponent_Stripped()
{
    return -1.0f;
}
