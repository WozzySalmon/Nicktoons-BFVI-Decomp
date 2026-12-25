// Unit 0x7F02A738-0x7F02E010: AGameCamera, the camera that follows the
// players.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TObject.h"
#include "toshi/TVector4.h"
#include "toshi/TMath.h"
#include "toshi/TMemory.h"
#include "toshi/TStringManager.h"
#include "toshi/TTRB.h"
#include "game/AApplication.h"
#include "game/AEnemyManager.h"
#include "game/AEntityModelComponent.h"
#include "game/AGameCamera.h"
#include "game/AModelInstance.h"
#include "game/APlayerBehaviour.h"
#include "game/APlayerEntity.h"
#include "game/AGndMotorComponent.h"
#include "game/APlayerManager.h"
#include "toshi/TMathConstants.h"


static inline TFLOAT DegToRad(TFLOAT a_fDeg) { return a_fDeg * 0.017453294f; }

// The camera's settings that all levels share ("Camera" in
// Data/camdata.trb).
struct CameraSettings {
    TFLOAT m_fHeight;          // 0x0
    TFLOAT m_fSpeed;           // 0x4
    TFLOAT m_fSideScrollSpeed; // 0x8
    TFLOAT m_fOffset;          // 0xC
    TFLOAT m_fSideOffset;      // 0x10
    TFLOAT m_fWeight;          // 0x14
    TFLOAT m_fDamp;            // 0x18
    TFLOAT m_fSideDamp;        // 0x1C
    TFLOAT m_fCylDamp;         // 0x20
    TFLOAT m_fMax;             // 0x24
    TFLOAT m_fZoomSpeed;       // 0x28
    TFLOAT m_fCylSpeed;        // 0x2C
    TFLOAT m_fCylMax;          // 0x30
    TFLOAT m_fCataRear;        // 0x34
    TFLOAT m_fCataUp;          // 0x38
    TFLOAT m_fCataSide;        // 0x3C
    TFLOAT m_fCataFOV;         // 0x40
    TFLOAT m_fCataPitch;       // 0x44
};

TDEFINE_CLASS(AGameCamera, ACamera, 0x10000, 16);

AGameCamera::AGameCamera()
    : m_bReset(TTRUE), m_bSideScroll(TFALSE), m_fZoom(0.0f), m_bEnabled(TFALSE), m_pCylinder(TNULL), m_bCatapult(TFALSE),
      m_bCelebrating(TFALSE), m_fCelebrate(0.0f), m_pCelebratingPlayer(TNULL), m_fCylinderBlend(0.0f), m_pOldCylinder(TNULL),
      m_bInvert(TFALSE), m_cvHeight("cam_height", 1.3f), m_cvSpeed("cam_speed", 2.5f),
      m_cvSideScrollSpeed("cam_sidescrollspeed", 7.0f), m_cvOffset("cam_offset", 1.5f), m_cvSideOffset("cam_sideoffset", 1.5f),
      m_cvWeight("cam_weight", 0.8f), m_cvDamp("cam_damp", 0.6f), m_cvSideDamp("cam_sidedamp", 0.6f),
      m_cvCylDamp("cam_cyldamp", 0.6f), m_cvMax("cam_max", 5.0f), m_cvZoomSpeed("cam_zoomspeed", 0.9f),
      m_cvCylSpeed("cam_cylspeed", 10.0f), m_cvCataRear("cam_catarear", 1.0f), m_cvCataUp("cam_cataup", 1.0f),
      m_cvCataSide("cam_cataside", 1.0f), m_cvCataFOV("cam_catafov", 75.0f), m_cvCataPitch("cam_catapitch", 17.0f),
      m_cvVertDamp("cam_vertdamp", 2.0f), m_cvShow("cam_show", false), m_cvCylBlend("cam_cylblend", 1.0f),
      m_cvCylMax("cam_cylmax", 9.0f), m_cvForceMultiCam("cam_forcemulticamdistnace", false),
      m_cvCelebrateZoomSpeed("cam_celebratezoomspeed", 8.0f), m_cvCelebrateMinDistance("cam_celebratemindistance", 5.0f),
      m_cvCelebrateReverse("cam_celebratereverse", 8.0f), m_cvTestZ("cam_testz", 0.5f), m_cvInvertCyl("cam_invertcyl", 0.5f),
      m_cvTwoPlayCutoff("cam_twoplay_cutoff", 15.0f)
{
    m_pTRB = TNULL;
    m_pRegions = TNULL;
    m_pCameras = TNULL;
    m_pSideScrolls = TNULL;
    m_pCylinders = TNULL;
    m_vTarget.Set(0.0f, 0.0f, 0.0f, 1.0f);
}

void AGameCamera::LoadSettings()
{
    TTRB *pTRB = new TTRB();
    // The original goes on with the deleted file after an error.
    if (pTRB->Load("Data/camdata.trb", 0) != TTRB::ERROR_OK)
        delete pTRB;
    CameraSettings *pSettings = (CameraSettings *)pTRB->GetSymbolAddress("Camera");
    m_cvSpeed.m_fValue = pSettings->m_fSpeed;
    m_cvHeight.m_fValue = pSettings->m_fHeight;
    m_cvOffset.m_fValue = pSettings->m_fOffset;
    m_cvSideOffset.m_fValue = pSettings->m_fSideOffset;
    m_cvWeight.m_fValue = pSettings->m_fWeight;
    m_cvSideScrollSpeed.m_fValue = pSettings->m_fSideScrollSpeed;
    m_cvDamp.m_fValue = pSettings->m_fDamp;
    m_cvSideDamp.m_fValue = pSettings->m_fSideDamp;
    m_cvCylDamp.m_fValue = pSettings->m_fCylDamp;
    m_cvMax.m_fValue = pSettings->m_fMax;
    m_cvZoomSpeed.m_fValue = pSettings->m_fZoomSpeed;
    m_cvCylSpeed.m_fValue = pSettings->m_fCylSpeed;
    m_cvCylMax.m_fValue = pSettings->m_fCylMax;
    m_cvCataRear.m_fValue = pSettings->m_fCataRear;
    m_cvCataUp.m_fValue = pSettings->m_fCataUp;
    m_cvCataSide.m_fValue = pSettings->m_fCataSide;
    m_cvCataFOV.m_fValue = pSettings->m_fCataFOV;
    m_cvCataPitch.m_fValue = pSettings->m_fCataPitch;
    pTRB->Close();
    delete pTRB;
}

AGameCamera::~AGameCamera()
{
    Unload();
}

TBOOL AGameCamera::Load(const TCHAR *a_szFileName)
{
    Unload();
    m_pTRB = new TTRB();
    if (m_pTRB->Load(a_szFileName, 0) != TTRB::ERROR_OK) {
        delete m_pTRB;
        m_pTRB = TNULL;
        return TFALSE;
    }

    m_pRegions = (RegionList *)m_pTRB->GetSymbolAddress("Regions");
    for (TINT i = 0; i < (TINT)m_pRegions->m_uiNum; i++) {
        m_pRegions->m_pItems[i].m_apAxes[0]->Normalise();
        m_pRegions->m_pItems[i].m_apAxes[1]->Normalise();
        m_pRegions->m_pItems[i].m_apAxes[2]->Normalise();
    }

    m_pCameras = (List<Camera> *)m_pTRB->GetSymbolAddress("Cameras");

    m_pSideScrolls = (List<SideScroll> *)m_pTRB->GetSymbolAddress("Sidescroll");
    if (m_pSideScrolls) {
        for (TINT i = 0; i < m_pSideScrolls->m_iNum; i++) {
            m_pSideScrolls->m_pItems[i].m_apAxes[0]->Normalise();
            m_pSideScrolls->m_pItems[i].m_apAxes[1]->Normalise();
            m_pSideScrolls->m_pItems[i].m_apAxes[2]->Normalise();
        }
    }

    m_pCylinders = (List<Cylinder> *)m_pTRB->GetSymbolAddress("Cylinders");
    if (m_pCylinders) {
        for (TINT i = 0; i < m_pCylinders->m_iNum && i < 5; i++) {
            if (TStringManager::String8CompareNoCase(m_pCylinders->m_pItems[i].m_szType, "invert", 6) == 0)
                m_abInvert[i] = TTRUE;
        }
    }

    m_bCatapult = TFALSE;
    m_bCelebrating = TFALSE;
    m_fCelebrate = 0.0f;
    return TTRUE;
}

void AGameCamera::Unload()
{
    for (TINT i = 0; i < 5; i++)
        m_abInvert[i] = TFALSE;

    if (m_pTRB) {
        m_pCylinder = TNULL;
        m_pOldCylinder = TNULL;
        m_pTRB->Close();
        delete m_pTRB;
        m_pTRB = TNULL;
        m_pRegions = TNULL;
        m_pCameras = TNULL;
        m_pSideScrolls = TNULL;
        m_pCylinders = TNULL;
    }
}

void AGameCamera::Update(TFLOAT a_fDeltaTime)
{
    if (APlayerManager::IsSingletonCreated() && APlayerManager::ms_pSingleton->m_oCharacters.Size() != 0 && m_pTRB && !g_oTheApp.m_bPaused) {
        static TVector4 s_vPosition = m_oMatrix.m_mMatrix.GetTranslation();
        static TFLOAT s_fFOV;
        static TFLOAT s_fBlend;
        static TFLOAT s_fDistance;
        static TVector4 s_vTarget;
        static TVector4 s_vOffset;
        static TVector4 s_vPlayers;

        TBOOL bTwoPlayers = UpdateTarget(a_fDeltaTime, s_vTarget, s_fDistance, s_vOffset, s_vPlayers);
        m_bSideScroll = IsInSideScroll(s_vPlayers);
        TINT iRegion = FindRegion(s_vPlayers);
        if (iRegion != -1) {
            UpdateRegionCamera(a_fDeltaTime, iRegion, s_fFOV);
        } else {
            static TINT s_aiCameras[2];
            s_aiCameras[0] = -1;
            s_aiCameras[1] = -1;
            m_iRegionCamera = -1;
            TVector4 vTarget = m_vTarget;
            vTarget.Substract(s_vOffset);
            UpdateZoom(a_fDeltaTime, bTwoPlayers, s_fDistance);
            if (m_pCylinder) {
                UpdateCylinder(s_fFOV, s_fDistance, bTwoPlayers);
            } else {
                TINT iNumCameras = FindCameras(s_vPlayers, s_aiCameras, s_fBlend);
                if (iNumCameras == 2)
                    UpdateTwoCameras(a_fDeltaTime, s_fDistance, s_fBlend, s_aiCameras[0], s_aiCameras[1], bTwoPlayers, s_fFOV);
                else if (iNumCameras == 1)
                    UpdateOneCamera(a_fDeltaTime, s_fDistance, s_aiCameras[0], bTwoPlayers, s_fFOV);
            }
        }

        if (!m_bReset) {
            if (!m_bSideScroll)
                m_vPosition.Substract(s_vOffset);
            Smooth(a_fDeltaTime, s_vPosition, s_fFOV);
        } else {
            s_vPosition = m_vPosition;
            m_bReset = TFALSE;
        }

        if (m_bCatapult) {
            UpdateCatapult();
        } else if (m_bCelebrating) {
                TVector4 vTarget = m_vTarget;
                TVector4 vPlayer = m_pCelebratingPlayer->GetPosition();
                vTarget.y -= m_cvHeight.GetFloat();
                TVector4 vFrom;
                TVector4 vAt;
                vAt.Lerp4(vTarget, vPlayer, m_fCelebrate);
                TVector4 vDirection = vAt - m_vPosition;
                vDirection.Normalise();
                TVector4 vClose = vAt - vDirection * m_cvCelebrateMinDistance.GetFloat();
                vFrom.Lerp4(m_vPosition, vClose, m_fCelebrate);
                m_fCelebrate += a_fDeltaTime;
                if (m_fCelebrate > 1.0f)
                    m_fCelebrate = 1.0f;
                LookAt(vFrom, vAt);
                m_oMatrix.m_fFOV = s_fFOV;
            } else if (m_fCelebrate > 0.0f) {
                TVector4 vTarget = m_vTarget;
                TVector4 vPlayer = m_pCelebratingPlayer->GetPosition();
                vTarget.y -= m_cvHeight.GetFloat();
                TVector4 vFrom;
                TVector4 vAt;
                vAt.Lerp4(vTarget, vPlayer, m_fCelebrate);
                vFrom.Lerp4(m_vPosition, vAt, m_fCelebrate);
                m_fCelebrate -= a_fDeltaTime;
                if (m_fCelebrate < 0.0f)
                    m_fCelebrate = 0.0f;
                LookAt(vFrom, vAt);
                m_oMatrix.m_fFOV = s_fFOV;
            } else {
                TVector4 vTarget = m_vTarget;
                vTarget.y -= m_cvHeight.GetFloat();
                LookAt(m_vPosition, vTarget);
                m_oMatrix.m_fFOV = s_fFOV;
            }
        ACamera::Update(a_fDeltaTime);
    }
}

inline void AGameCamera::SetCelebrating(TBOOL a_bCelebrating)
{
    AModelInstance *pInstance = m_pCelebratingPlayer->GetModelComponent()->m_pModelInstance;
    TINT iFlags = pInstance->m_uiFlags;
    if (a_bCelebrating)
        iFlags |= 0x2000;
    else
        iFlags &= ~0x2000;
    pInstance->m_uiFlags = iFlags;
    AEnemyManager::ms_pSingleton->PauseForCutscene(a_bCelebrating);
    m_bCelebrating = a_bCelebrating;
}

TBOOL AGameCamera::UpdateTarget(TFLOAT a_fDeltaTime, TVector4 &a_rvTarget, TFLOAT &a_rfDistance, TVector4 &a_rvOffset,
                                TVector4 &a_rvPlayers)
{
    static TVector4 s_vFacing(0.0f, 0.0f, 0.0f, 1.0f);

    TBOOL bRespawning = TFALSE;
    a_rvTarget.Set(0.0f, 0.0f, 0.0f, 1.0f);
    a_rvOffset.Set(0.0f, 0.0f, 0.0f, 1.0f);

    APlayerEntity *pPlayer1;
    if (APlayerManager::ms_pSingleton->m_oPlayers.Size() == 0)
        pPlayer1 = APlayerManager::ms_pSingleton->GetCharacterAt(0);
    else
        pPlayer1 = APlayerManager::ms_pSingleton->GetPlayerAt(APlayerManager::ms_pSingleton->m_iMainPlayer)->m_pPlayer;
    APlayerEntity *pPlayer2 = TNULL;
    if (APlayerManager::ms_pSingleton->m_oPlayers.Size() == 2)
        pPlayer2 = APlayerManager::ms_pSingleton->GetPlayerAt(APlayerManager::ms_pSingleton->GetOtherPlayer())->m_pPlayer;

    m_bCatapult = !pPlayer2 && pPlayer1->IsInCatapult();

    if ((((APlayerBehaviour *)pPlayer1->GetBehaviour())->m_eForced == APlayerBehaviour::FORCED_Celebrate ||
         (pPlayer2 && ((APlayerBehaviour *)pPlayer2->GetBehaviour())->m_eForced == APlayerBehaviour::FORCED_Celebrate)) &&
        !m_bCelebrating) {
        m_pCelebratingPlayer = ((APlayerBehaviour *)pPlayer1->GetBehaviour())->m_eForced == APlayerBehaviour::FORCED_Celebrate ? pPlayer1 : pPlayer2;
        SetCelebrating(TTRUE);
    } else if (m_bCelebrating && ((APlayerBehaviour *)pPlayer1->GetBehaviour())->m_eForced != APlayerBehaviour::FORCED_Celebrate &&
               !(pPlayer2 && ((APlayerBehaviour *)pPlayer2->GetBehaviour())->m_eForced == APlayerBehaviour::FORCED_Celebrate)) {
        SetCelebrating(TFALSE);
    }

    if (pPlayer1->m_bInDeathZone) {
        a_rvTarget = pPlayer1->m_vRespawnPoint;
        bRespawning = TTRUE;
    } else {
        a_rvTarget = pPlayer1->GetPosition();
        s_vFacing = pPlayer1->GetTransform().AsBasisVector4(BASISVECTOR_FORWARD);
        s_vFacing.y = 0.0f;
        s_vFacing.NormaliseXZ();
        if (!m_bSideScroll) {
            TVector4 vVelocity = pPlayer1->GetMotor()->m_vVelocity;
            vVelocity.y = 0.0f;
            vVelocity.Multiply(0.35f);
            s_vFacing.Add(vVelocity);
        }
        if (!m_pCylinder) {
            if (m_bSideScroll == TTRUE) {
                TVector4 vOffset = s_vFacing * m_cvSideOffset.GetFloat();
                a_rvOffset.Add(vOffset);
            } else {
                TVector4 vOffset = s_vFacing * m_cvOffset.GetFloat();
                a_rvOffset.Add(vOffset);
            }
        }
    }

    if (pPlayer1 && pPlayer2) {
        if (pPlayer2->m_bInDeathZone) {
            bRespawning = TTRUE;
            a_rvTarget.Substract(pPlayer2->m_vRespawnPoint);
        } else {
            a_rvTarget.Substract(pPlayer2->GetPosition());
        }
        if (a_rvTarget.MagnitudeSq() < m_cvTwoPlayCutoff.GetFloat() * m_cvTwoPlayCutoff.GetFloat()) {
            if (pPlayer1->IsInCatapult() && pPlayer2->IsInCatapult())
                a_rvTarget.Multiply(0.5f);
            else if (pPlayer2->IsInCatapult())
                a_rvTarget.Multiply(1.0f - m_cvWeight.GetFloat());
            else
                a_rvTarget.Multiply(m_cvWeight.GetFloat());
        }
        if (pPlayer2->m_bInDeathZone)
            a_rvTarget.Add(pPlayer2->m_vRespawnPoint);
        else
            a_rvTarget.Add(pPlayer2->GetPosition());
    }

    a_rvPlayers = a_rvTarget;
    a_rvTarget.Add(a_rvOffset);
    if (m_bReset) {
        m_vTarget = a_rvTarget;
        m_vTargetVelocity.Set(0.0f, 0.0f, 0.0f, 1.0f);
    }

    TMatrix44 oInverse;
    TMatrix44 oMatrix = m_oMatrix.m_mMatrix;
    oMatrix.SetTranslation3(0.0f, 0.0f, 0.0f);
    oInverse.Transpose(oMatrix);
    TVector4 vDelta = a_rvTarget - m_vTarget;
    oInverse.TransformVector(vDelta);
    TVector4 vMove(0.0f, 0.0f, 0.0f, 1.0f);
    if (m_pCylinder) {
        if (m_bInvert)
            Spring(m_cvInvertCyl.GetFloat(), m_cvTestZ.GetFloat(), a_fDeltaTime, vMove, vDelta, m_vTargetVelocity);
        else
            Spring(m_cvCylDamp.GetFloat(), m_cvTestZ.GetFloat(), a_fDeltaTime, vMove, vDelta, m_vTargetVelocity);
    } else if (m_bSideScroll) {
        Spring(m_cvSideDamp.GetFloat(), m_cvTestZ.GetFloat(), a_fDeltaTime, vMove, vDelta, m_vTargetVelocity);
    } else {
        Spring(m_cvDamp.GetFloat(), m_cvTestZ.GetFloat(), a_fDeltaTime, vMove, vDelta, m_vTargetVelocity);
    }
    oMatrix.TransformVector(vMove);
    m_vTarget = m_vTarget + vMove;

    if (m_pOldCylinder) {
        m_fCylinderBlend -= a_fDeltaTime;
        if (m_fCylinderBlend < 0.0f)
            m_pOldCylinder = TNULL;
    }
    Cylinder *pCylinder = FindCylinder(a_rvPlayers);
    if (m_pCylinder && m_pCylinder != pCylinder) {
        if (pCylinder == m_pOldCylinder)
            m_fCylinderBlend = m_cvCylBlend.GetFloat() - m_fCylinderBlend;
        else
            m_fCylinderBlend = m_cvCylBlend.GetFloat();
        m_pOldCylinder = m_pCylinder;
        m_pCylinder = pCylinder;
    } else {
        m_pCylinder = pCylinder;
    }

    if (!bRespawning) {
        if (TMath::Abs(m_vTarget.y - a_rvTarget.y) > m_cvVertDamp.GetFloat()) {
            if (m_vTarget.y < a_rvTarget.y)
                m_vTarget.y = a_rvTarget.y - m_cvVertDamp.GetFloat();
            else
                m_vTarget.y = a_rvTarget.y + m_cvVertDamp.GetFloat();
        }
    }

    a_rfDistance = 0.0f;
    TFLOAT fDistance;
    if (pPlayer1->m_bInDeathZone)
        fDistance = TVector4::Distance(pPlayer1->m_vRespawnPoint, m_vTarget);
    else
        fDistance = TVector4::Distance(pPlayer1->GetPosition(), m_vTarget);
    if (fDistance > a_rfDistance)
        a_rfDistance = fDistance;
    if (pPlayer2) {
        if (pPlayer2->m_bInDeathZone)
            fDistance = TVector4::Distance(pPlayer2->m_vRespawnPoint, m_vTarget);
        else
            fDistance = TVector4::Distance(pPlayer2->GetPosition(), m_vTarget);
        if (fDistance > a_rfDistance)
            a_rfDistance = fDistance;
    }
    return pPlayer2 ? TTRUE : TFALSE;
}

void AGameCamera::UpdateOneCamera(TFLOAT a_fDeltaTime, TFLOAT a_fDistance, TINT a_iCamera, TBOOL a_bTwoPlayers, TFLOAT &a_rfFOV)
{
    SetViews(a_iCamera, -1, a_bTwoPlayers);
    m_vPosition.Set(m_oView1.m_vDirection.AsVector3());
    m_vPosition.Normalise();
    m_vPosition.Negate3();
    m_vPosition.Multiply(m_oView1.m_fDistance);
    m_vPosition.Add(m_vTarget);
    a_rfFOV = m_pCameras->m_pItems[a_iCamera].m_fFOV;
}

void AGameCamera::UpdateTwoCameras(TFLOAT a_fDeltaTime, TFLOAT a_fDistance, TFLOAT a_fBlend, TINT a_iCamera1, TINT a_iCamera2,
                                   TBOOL a_bTwoPlayers, TFLOAT &a_rfFOV)
{
    SetViews(a_iCamera1, a_iCamera2, a_bTwoPlayers);
    a_rfFOV = TMath::Lerp(m_oView2.m_fFOV, m_oView1.m_fFOV, a_fBlend);
    TFLOAT fDistance = TMath::Lerp(m_oView2.m_fDistance, m_oView1.m_fDistance, a_fBlend);
    TVector4 vDirection;
    vDirection.Lerp3(m_oView2.m_vDirection, m_oView1.m_vDirection, a_fBlend);
    vDirection.Normalise();
    m_vPosition.Set(vDirection.AsVector3());
    m_vPosition.Negate3();
    m_vPosition.Multiply(fDistance);
    m_vPosition.Add(m_vTarget);
}

void AGameCamera::UpdateRegionCamera(TFLOAT a_fDeltaTime, TINT a_iRegion, TFLOAT &a_rfFOV)
{
    if (m_iRegionCamera != m_pRegions->m_pItems[a_iRegion].m_iCamera) {
        m_iRegionCamera = m_pRegions->m_pItems[a_iRegion].m_iCamera;
        m_fRegionBlend = 1.0f;
        m_vBlendPosition = m_vPosition;
        m_vBlendTarget = m_vTarget;
        m_fBlendFOV = m_oMatrix.m_fFOV;
    }
    m_fRegionBlend -= a_fDeltaTime;
    if (m_fRegionBlend < 0.0f || m_bReset)
        m_fRegionBlend = 0.0f;

    TVector4 vFrom;
    vFrom.Set(m_pCameras->m_pItems[m_iRegionCamera].m_vFrom);
    TVector4 vAt;
    vAt.Set(m_pCameras->m_pItems[m_iRegionCamera].m_vAt);
    m_vPosition.Lerp3(vFrom, m_vBlendPosition, m_fRegionBlend);
    m_vTarget.Lerp3(vAt, m_vBlendTarget, m_fRegionBlend);
    a_rfFOV = TMath::Lerp(m_pCameras->m_pItems[m_iRegionCamera].m_fFOV, m_fBlendFOV, m_fRegionBlend);
}

void AGameCamera::Smooth(TFLOAT a_fDeltaTime, TVector4 &a_rvPosition, TFLOAT &a_rfFOV)
{
    static TVector4 s_vMove;

    TVector4 vMove = m_vPosition - a_rvPosition;
    s_vMove = vMove.AsVector3();
    TFLOAT fDistance = s_vMove.Magnitude();
    if (m_pCylinder)
        s_vMove.ClampLength(fDistance * (a_fDeltaTime * m_cvCylSpeed.GetFloat()));
    else if (!m_bSideScroll)
        s_vMove.ClampLength(fDistance * (a_fDeltaTime * m_cvSpeed.GetFloat()));
    else
        s_vMove.ClampLength(fDistance * (a_fDeltaTime * m_cvSideScrollSpeed.GetFloat()));
    a_rvPosition.Add(s_vMove);
    m_vPosition = a_rvPosition;

    TFLOAT fOld = m_oMatrix.m_fFOV;
    TFLOAT fChange = a_rfFOV - fOld;
    if (fChange < 0.0f) {
        if (fChange < -(a_fDeltaTime * DegToRad(15.0f)))
            fChange = -(a_fDeltaTime * DegToRad(15.0f));
    } else {
        if (fChange > a_fDeltaTime * DegToRad(15.0f))
            fChange = a_fDeltaTime * DegToRad(15.0f);
    }
    a_rfFOV = fOld + fChange;
}

TINT AGameCamera::FindRegion(const TVector4 &a_rcPosition)
{
    for (TUINT i = 0; i < m_pRegions->m_uiNum; i++) {
        if (m_pRegions->m_pItems[i].m_iCamera != -1 && IsInRegion(i, a_rcPosition) == TTRUE)
            return i;
    }
    return -1;
}

TBOOL AGameCamera::IsInRegion(TINT a_iRegion, const TVector4 &a_rcPosition)
{
    TVector4 vOffset = a_rcPosition - *m_pRegions->m_pItems[a_iRegion].m_pCentre;
    if (TMath::Abs(TVector4::DotProduct3(vOffset, *m_pRegions->m_pItems[a_iRegion].m_apAxes[0])) <= m_pRegions->m_pItems[a_iRegion].m_afHalfSize[0] &&
        TMath::Abs(TVector4::DotProduct3(vOffset, *m_pRegions->m_pItems[a_iRegion].m_apAxes[1])) <= m_pRegions->m_pItems[a_iRegion].m_afHalfSize[1])
        return TMath::Abs(TVector4::DotProduct3(vOffset, *m_pRegions->m_pItems[a_iRegion].m_apAxes[2])) <= m_pRegions->m_pItems[a_iRegion].m_afHalfSize[2];
    return TFALSE;
}

TBOOL AGameCamera::IsInSideScroll(const TVector4 &a_rcPosition)
{
    if (!m_pSideScrolls)
        return TFALSE;
    for (TINT i = 0; i < m_pSideScrolls->m_iNum; i++) {
        TVector4 vOffset = a_rcPosition - *m_pSideScrolls->m_pItems[i].m_pCentre;
        if (TMath::Abs(TVector4::DotProduct3(vOffset, *m_pSideScrolls->m_pItems[i].m_apAxes[0])) <= m_pSideScrolls->m_pItems[i].m_afHalfSize[0] &&
            TMath::Abs(TVector4::DotProduct3(vOffset, *m_pSideScrolls->m_pItems[i].m_apAxes[1])) <= m_pSideScrolls->m_pItems[i].m_afHalfSize[1] &&
            TMath::Abs(TVector4::DotProduct3(vOffset, *m_pSideScrolls->m_pItems[i].m_apAxes[2])) <= m_pSideScrolls->m_pItems[i].m_afHalfSize[2])
            return TTRUE;
    }
    return TFALSE;
}

void AGameCamera::Spring(TFLOAT a_fDampXY, TFLOAT a_fDampZ, TFLOAT a_fDeltaTime, TVector4 &a_rvPosition, const TVector4 &a_rcTarget,
                         TVector4 &a_rvVelocity)
{
    TFLOAT fTime = a_fDeltaTime * 3.75f;
    TFLOAT fTimeXY = fTime / a_fDampXY;
    TFLOAT fTimeZ = fTime / a_fDampZ;
    if (fTimeXY >= 1.0f) {
        a_rvPosition.x = a_rcTarget.x;
        a_rvPosition.y = a_rcTarget.y;
        a_rvVelocity.x = 0.0f;
        a_rvVelocity.y = 0.0f;
    } else {
        TFLOAT fOffset = a_rcTarget.x - a_rvPosition.x;
        TFLOAT fForce = fOffset - 2.0f * a_rvVelocity.x;
        a_rvPosition.x += a_rvVelocity.x * fTimeXY;
        a_rvVelocity.x += fForce * fTimeXY;
        fOffset = a_rcTarget.y - a_rvPosition.y;
        fForce = fOffset - 2.0f * a_rvVelocity.y;
        a_rvPosition.y += a_rvVelocity.y * fTimeXY;
        a_rvVelocity.y += fForce * fTimeXY;
    }
    if (fTimeZ >= 1.0f) {
        a_rvPosition.z = a_rcTarget.z;
        a_rvVelocity.z = 0.0f;
    } else {
        TFLOAT fForceZ = (a_rcTarget.z - a_rvPosition.z) - 2.0f * a_rvVelocity.z;
        a_rvPosition.z += a_rvVelocity.z * fTimeZ;
        a_rvVelocity.z += fForceZ * fTimeZ;
    }
}

TINT AGameCamera::FindCameras(const TVector4 &a_rcPosition, TINT *a_piCameras, TFLOAT &a_rfBlend)
{
    TFLOAT afDistances[2] = { g_fMaxFloat, g_fMaxFloat };
    TINT iNumFound = 0;
    TINT i;
    TINT j;
    TINT iNumCameras;

    TUINT uiRegion;
    for (uiRegion = 0; uiRegion < m_pRegions->m_uiNum; uiRegion++) {
        if (IsInRegion(uiRegion, a_rcPosition) == TTRUE)
            break;
    }

    if (uiRegion >= m_pRegions->m_uiNum) {
        // Not in a region: of the cameras without one.
        iNumCameras = m_pCameras->m_iNum;
        for (i = 0; i < iNumCameras; i++) {
            if (m_pCameras->m_pItems[i].m_iType == Camera::TYPE_Unused || (m_pCameras->m_pItems[i].m_iType == Camera::TYPE_Region && m_pCameras->m_pItems[i].m_iRegion != 0))
                continue;
            TFLOAT fDistance = TVector3::DistanceSq(m_pCameras->m_pItems[i].m_vAt, a_rcPosition.AsVector3());
            if (fDistance < afDistances[0]) {
                a_piCameras[0] = i;
                iNumFound = 1;
                afDistances[0] = fDistance;
            }
        }
        for (i = 0; i < iNumCameras; i++) {
            if (i == a_piCameras[0])
                continue;
            if (m_pCameras->m_pItems[i].m_iType == Camera::TYPE_Unused || (m_pCameras->m_pItems[i].m_iType == Camera::TYPE_Region && m_pCameras->m_pItems[i].m_iRegion != 0))
                continue;
            TFLOAT fDistance = TVector3::DistanceSq(m_pCameras->m_pItems[i].m_vAt, a_rcPosition.AsVector3());
            if (fDistance < afDistances[1]) {
                a_piCameras[1] = i;
                iNumFound = 2;
                afDistances[1] = fDistance;
            }
        }
    } else {
        // Of the region's cameras and its neighbours'.
        iNumCameras = m_pCameras->m_iNum;
        TINT iNumNeighbours = m_pRegions->m_pItems[uiRegion].m_iNumNeighbours;
        for (i = 0; i < iNumCameras; i++) {
            if (m_pCameras->m_pItems[i].m_iRegion != m_pRegions->m_pItems[uiRegion].m_iID)
                continue;
            TFLOAT fDistance = TVector3::DistanceSq(m_pCameras->m_pItems[i].m_vAt, a_rcPosition.AsVector3());
            if (fDistance < afDistances[0]) {
                a_piCameras[0] = i;
                iNumFound = 1;
                afDistances[0] = fDistance;
            }
        }
        for (j = 0; j < iNumNeighbours; j++) {
            Region &rNeighbour = m_pRegions->m_pItems[m_pRegions->m_pItems[uiRegion].m_aiNeighbours[j]];
            for (i = 0; i < iNumCameras; i++) {
                if (m_pCameras->m_pItems[i].m_iType == Camera::TYPE_Unused || m_pCameras->m_pItems[i].m_iRegion != rNeighbour.m_iID)
                    continue;
                TFLOAT fDistance = TVector3::DistanceSq(m_pCameras->m_pItems[i].m_vAt, a_rcPosition.AsVector3());
                if (fDistance < afDistances[0]) {
                    a_piCameras[0] = i;
                    iNumFound = 1;
                    afDistances[0] = fDistance;
                }
            }
        }
        for (i = 0; i < iNumCameras; i++) {
            if (i == a_piCameras[0])
                continue;
            if (m_pCameras->m_pItems[i].m_iType == Camera::TYPE_Unused || m_pCameras->m_pItems[i].m_iRegion != m_pRegions->m_pItems[uiRegion].m_iID)
                continue;
            TFLOAT fDistance = TVector3::DistanceSq(m_pCameras->m_pItems[i].m_vAt, a_rcPosition.AsVector3());
            if (fDistance < afDistances[1]) {
                a_piCameras[1] = i;
                iNumFound = 2;
                afDistances[1] = fDistance;
            }
        }
        for (j = 0; j < iNumNeighbours; j++) {
            Region &rNeighbour = m_pRegions->m_pItems[m_pRegions->m_pItems[uiRegion].m_aiNeighbours[j]];
            for (i = 0; i < iNumCameras; i++) {
                if (i == a_piCameras[0])
                    continue;
                if (m_pCameras->m_pItems[i].m_iType == Camera::TYPE_Unused || m_pCameras->m_pItems[i].m_iRegion != rNeighbour.m_iID)
                    continue;
                TFLOAT fDistance = TVector3::DistanceSq(m_pCameras->m_pItems[i].m_vAt, a_rcPosition.AsVector3());
                if (fDistance < afDistances[1]) {
                    a_piCameras[1] = i;
                    iNumFound = 2;
                    afDistances[1] = fDistance;
                }
            }
        }
    }

    if (iNumFound == 2)
        a_rfBlend = 1.0f - afDistances[0] / (afDistances[0] + afDistances[1]);
    return iNumFound;
}

void AGameCamera::SetViews(TINT a_iCamera1, TINT a_iCamera2, TBOOL a_bTwoPlayers)
{
    m_oView1.m_iCamera = a_iCamera1;
    if (a_iCamera1 != -1) {
        if (a_bTwoPlayers) {
            if (m_pCameras->m_pItems[a_iCamera1].m_vFrom2.MagnitudeSq() == 0.0f) {
                TVector3 vFar = m_pCameras->m_pItems[a_iCamera1].m_vFrom - m_pCameras->m_pItems[a_iCamera1].m_vAt;
                vFar.Normalize();
                vFar.Multiply(m_cvMax.GetFloat());
                vFar.Add(m_pCameras->m_pItems[a_iCamera1].m_vFrom);
                m_oView1.m_vDirection.Lerp3(TVector4(m_pCameras->m_pItems[a_iCamera1].m_vAt - m_pCameras->m_pItems[a_iCamera1].m_vFrom),
                                            TVector4(m_pCameras->m_pItems[a_iCamera1].m_vAt - vFar), m_fZoom);
            } else {
                m_oView1.m_vDirection.Lerp3(TVector4(m_pCameras->m_pItems[a_iCamera1].m_vAt - m_pCameras->m_pItems[a_iCamera1].m_vFrom),
                                            TVector4(m_pCameras->m_pItems[a_iCamera1].m_vAt2 - m_pCameras->m_pItems[a_iCamera1].m_vFrom2), m_fZoom);
            }
        } else {
            m_oView1.m_vDirection = m_pCameras->m_pItems[a_iCamera1].m_vAt - m_pCameras->m_pItems[a_iCamera1].m_vFrom;
        }
        m_oView1.m_fDistance = m_oView1.m_vDirection.Magnitude();
        m_oView1.m_fFOV = m_pCameras->m_pItems[a_iCamera1].m_fFOV;
    }

    m_oView2.m_iCamera = a_iCamera2;
    if (a_iCamera2 != -1) {
        if (a_bTwoPlayers) {
            if (m_pCameras->m_pItems[a_iCamera2].m_vFrom2.MagnitudeSq() == 0.0f) {
                TVector3 vFar = m_pCameras->m_pItems[a_iCamera2].m_vFrom - m_pCameras->m_pItems[a_iCamera2].m_vAt;
                vFar.Normalize();
                vFar.Multiply(m_cvMax.GetFloat());
                vFar.Add(m_pCameras->m_pItems[a_iCamera2].m_vFrom);
                m_oView2.m_vDirection.Lerp3(TVector4(m_pCameras->m_pItems[a_iCamera2].m_vAt - m_pCameras->m_pItems[a_iCamera2].m_vFrom),
                                            TVector4(m_pCameras->m_pItems[a_iCamera2].m_vAt - vFar), m_fZoom);
            } else {
                m_oView2.m_vDirection.Lerp3(TVector4(m_pCameras->m_pItems[a_iCamera2].m_vAt - m_pCameras->m_pItems[a_iCamera2].m_vFrom),
                                            TVector4(m_pCameras->m_pItems[a_iCamera2].m_vAt2 - m_pCameras->m_pItems[a_iCamera2].m_vFrom2), m_fZoom);
            }
        } else {
            m_oView2.m_vDirection = m_pCameras->m_pItems[a_iCamera2].m_vAt - m_pCameras->m_pItems[a_iCamera2].m_vFrom;
        }
        m_oView2.m_fDistance = m_oView2.m_vDirection.Magnitude();
        m_oView2.m_fFOV = m_pCameras->m_pItems[a_iCamera2].m_fFOV;
    }
}

void AGameCamera::UpdateZoom(TFLOAT a_fDeltaTime, TBOOL a_bTwoPlayers, TFLOAT a_fDistance)
{
    const TPlane &rcPlane = m_aViewPlanes[1];
    TFLOAT fDistance = rcPlane.m_fDistance - TVector3::DotProduct(m_vTarget.AsVector3(), rcPlane.m_Normal);
    if (a_fDistance > fDistance - 1.0f && a_bTwoPlayers == TTRUE)
        m_fZoom += m_cvZoomSpeed.GetFloat() * a_fDeltaTime;
    else if (a_fDistance < fDistance - 1.5f)
        m_fZoom -= m_cvZoomSpeed.GetFloat() * a_fDeltaTime;
    if (m_fZoom < 0.0f)
        m_fZoom = 0.0f;
    else if (m_fZoom > 1.0f)
        m_fZoom = 1.0f;
}

AGameCamera::Cylinder *AGameCamera::FindCylinder(const TVector4 &a_rcPosition)
{
    if (!m_pCylinders)
        return TNULL;
    for (TINT i = 0; i < m_pCylinders->m_iNum; i++) {
        Cylinder *pCylinder = &m_pCylinders->m_pItems[i];
        if (a_rcPosition.y <= pCylinder->m_vPosition.y && a_rcPosition.y >= pCylinder->m_vPosition.y - pCylinder->m_fHeight) {
            TVector4 vOffset = a_rcPosition;
            vOffset.Substract(pCylinder->GetPosition());
            if (vOffset.MagnitudeSqXZ() <= pCylinder->m_fRadius * pCylinder->m_fRadius)
                return pCylinder;
        }
    }
    return TNULL;
}

void AGameCamera::UpdateCylinder(TFLOAT &a_rfFOV, TFLOAT a_fDistance, TBOOL a_bTwoPlayers)
{
    m_bInvert = TFALSE;
    for (TINT i = 0; i < m_pCylinders->m_iNum; i++) {
        if (&m_pCylinders->m_pItems[i] == m_pCylinder && i <= 4)
            m_bInvert = m_abInvert[i];
    }

    m_vPosition = m_vTarget;
    m_vPosition.y = m_pCylinder->m_vPosition.y;
    m_vPosition.Substract(m_pCylinder->GetPosition());
    m_vPosition.NormaliseXZ();
    m_vPosition.Multiply(m_bInvert != TFALSE ? -m_pCylinder->m_fDistance : m_pCylinder->m_fDistance);
    m_vPosition.y += m_pCylinder->m_fUp;

    if (m_pOldCylinder != TNULL) {
        TVector4 vOld = m_vTarget;
        vOld.y = m_pOldCylinder->m_vPosition.y;
        vOld.Substract(m_pOldCylinder->GetPosition());
        vOld.NormaliseXZ();
        vOld.Multiply(m_bInvert != TFALSE ? -m_pOldCylinder->m_fDistance : m_pOldCylinder->m_fDistance);
        vOld.y += m_pOldCylinder->m_fUp;
        TFLOAT fDuration = m_cvCylBlend.GetFloat();
        TFLOAT fBlend = m_fCylinderBlend / fDuration;
        m_vPosition.Lerp3(m_vPosition, vOld, fBlend);
    }

    if (a_bTwoPlayers != TFALSE && m_bInvert == TFALSE) {
        TVector4 vFar = m_vPosition;
        vFar.Normalise();
        vFar.Multiply(m_pCylinder->m_fDistance + m_cvCylMax.GetFloat());
        m_vPosition.Lerp3(m_vPosition, vFar, m_fZoom);
    }

    m_vPosition.Add(m_vTarget);
    a_rfFOV = m_pCylinder->m_fFOV;
}

void AGameCamera::UpdateCatapult()
{
    APlayerEntity *pPlayer = APlayerManager::ms_pSingleton->GetPlayerAt(0)->m_pPlayer;

    TVector4 vBack;
    vBack.Set(pPlayer->GetTransform().AsBasisVector3(BASISVECTOR_FORWARD));
    vBack.Normalise();
    vBack.Multiply(-m_cvCataRear.GetFloat());
    TVector4 vSide;
    vSide.Set(pPlayer->GetTransform().AsBasisVector3(BASISVECTOR_RIGHT));
    vSide.Normalise();
    vSide.Multiply(m_cvCataSide.GetFloat());
    TVector4 vUp;
    TBOOL bLimited = TFALSE;

    TVector4 vBehind = pPlayer->GetPosition() + vBack;
    if (vBehind.y > pPlayer->GetPosition().y) {
        TVector4 vFlat = vBack;
        vFlat.y = 0.0f;
        TFLOAT fPitch = vFlat.GetAngleBetweenVector(vBack);
        TFLOAT fMaxPitch = DegToRad(m_cvCataPitch.GetFloat());
        if (fPitch > fMaxPitch) {
            TVector4 vStart = vFlat;
            vBack.Normalise();
            vFlat.Normalise();
            TVector4 vAxis;
            vAxis.CrossProduct(vFlat, vBack);
            vAxis.Normalise();
            vBack = TVector4::RotateAboutAxis(vStart, vAxis, fMaxPitch);
            vBack.Normalise();
            vBack.Multiply(m_cvCataRear.GetFloat());
            vUp = TVector4::RotateAboutAxis(TVector4::VEC_NEGY, vAxis, fMaxPitch);
            vUp.Normalise();
            vUp.Multiply(m_cvCataUp.GetFloat());
            bLimited = TTRUE;
        }
    }
    if (!bLimited) {
        vUp = pPlayer->GetTransform().AsBasisVector3(BASISVECTOR_UP);
        vUp.Normalise();
        vUp.Multiply(-m_cvCataUp.GetFloat());
    }

    TVector4 vFrom = pPlayer->GetPosition() + vBack + vUp + vSide;
    TVector4 vAt = vBack;
    vAt.Normalise();
    vAt.Multiply(-8.0f);
    vAt.Add(pPlayer->GetPosition());
    LookAt(vFrom, vAt);
    m_oMatrix.m_fFOV = DegToRad(m_cvCataFOV.GetFloat());
}

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT AGameCamera_Stripped()
{
    return -1.0f;
}
