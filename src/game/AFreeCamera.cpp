// Unit 0x7F029C54-0x7F02A738: the camera manager
// (include/game/ACameraManager.h) and AFreeCamera, from Nicktoons Unite!'s.
#include <new>
#include "game/ACameraManager.h"
#include "game/AFreeCamera.h"
#include "game/AGameCamera.h"
#include "game/AMovePCCamera.h"
#include "game/AScriptedCamera.h"
#include "game/AInputManager2.h"
#include "toshi/TMath.h"
#include "toshi/TMemory.h"
#include "toshi/TVector2.h"

extern AInputManager2 *lbl_80135098;
extern const TFLOAT g_fEpsilon __asm__("lbl_80136CD4");

ACameraManager::ACameraManager()
{
    m_iCurrentCamera = CAMERA_Game;
    m_apCameras[CAMERA_Free] = new AFreeCamera();
    m_apCameras[CAMERA_Game] = new AGameCamera();
    m_apCameras[CAMERA_Scripted] = new AScriptedCamera();
    m_apCameras[CAMERA_MovePC] = new AMovePCCamera();
}

ACameraManager::~ACameraManager()
{
    for (TINT i = 0; i < NUM_CAMERAS; i++)
        delete m_apCameras[i];
}

void ACameraManager::Update(TFLOAT a_fDeltaTime)
{
    m_apCameras[m_iCurrentCamera]->Update(a_fDeltaTime);
}

ACamera *ACameraManager::GetCurrentCamera()
{
    return m_apCameras[m_iCurrentCamera];
}

void ACameraManager::SetCurrentCamera(TINT a_iIndex)
{
    if (m_iCurrentCamera != a_iIndex) {
        if (a_iIndex == CAMERA_Game) {
            static_cast<AGameCamera *>(m_apCameras[a_iIndex])->m_bReset = TTRUE;
            if (m_iCurrentCamera == CAMERA_MovePC)
                static_cast<AMovePCCamera *>(m_apCameras[m_iCurrentCamera])->Release();
        }
        m_iCurrentCamera = a_iIndex;
    }
}

void ACameraManager::Unload()
{
    static_cast<AGameCamera *>(m_apCameras[CAMERA_Game])->Unload();
    static_cast<AScriptedCamera *>(m_apCameras[CAMERA_Scripted])->DeinitialiseActor();
}

TDEFINE_CLASS(AFreeCamera, ACamera, 0x10001, 16);

AFreeCamera::AFreeCamera() : m_bDisabled(TFALSE), m_fSpeed(6.0f), m_oController(lbl_80135098->m_aControllers[0])
{
}

AFreeCamera::~AFreeCamera()
{
}

void AFreeCamera::Update(TFLOAT a_fDeltaTime)
{
    if (!m_bDisabled) {
        AInputManager2 *pInput = lbl_80135098;
        TVector2 vTurn;
        pInput->GetCameraAimAxis(&vTurn, &GetController());
        TVector2 vMove;
        pInput->GetCameraMoveAxis(&vMove, &GetController());

        if (TMath::Abs(vTurn.x) > g_fEpsilon)
            Turn(vTurn.x * a_fDeltaTime);
        if (TMath::Abs(vTurn.y) > g_fEpsilon)
            Tilt(vTurn.y * a_fDeltaTime);

        if (vMove.x > g_fEpsilon)
            MoveRight(a_fDeltaTime);
        else if (vMove.x < 0.0f)
            MoveLeft(a_fDeltaTime);

        if (vMove.y > g_fEpsilon)
            MoveForward(a_fDeltaTime);
        else if (vMove.y < 0.0f)
            MoveBackward(a_fDeltaTime);
    }
}

// Makes a direction a position. The four moves below load the 1.0f where the
// original does only with the constant in an inline.
static inline void SetPositionW(TVector4 &a_rVector) { a_rVector.w = 1.0f; }

void AFreeCamera::MoveBackward(TFLOAT a_fDeltaTime)
{
    TVector4 vAxis = m_oMatrix.m_mMatrix.AsBasisVector4(BASISVECTOR_FORWARD);
    SetPositionW(vAxis);

    m_oMatrix.m_mMatrix.SetTranslation(m_oMatrix.m_mMatrix.GetTranslation() - vAxis * m_fSpeed * a_fDeltaTime);
}

void AFreeCamera::MoveForward(TFLOAT a_fDeltaTime)
{
    TVector4 vAxis = m_oMatrix.m_mMatrix.AsBasisVector4(BASISVECTOR_FORWARD);
    SetPositionW(vAxis);

    m_oMatrix.m_mMatrix.SetTranslation(m_oMatrix.m_mMatrix.GetTranslation() + vAxis * m_fSpeed * a_fDeltaTime);
}

void AFreeCamera::MoveLeft(TFLOAT a_fDeltaTime)
{
    TVector4 vAxis = m_oMatrix.m_mMatrix.AsBasisVector4(BASISVECTOR_RIGHT);
    SetPositionW(vAxis);

    m_oMatrix.m_mMatrix.SetTranslation(m_oMatrix.m_mMatrix.GetTranslation() - vAxis * m_fSpeed * a_fDeltaTime);
}

void AFreeCamera::MoveRight(TFLOAT a_fDeltaTime)
{
    TVector4 vAxis = m_oMatrix.m_mMatrix.AsBasisVector4(BASISVECTOR_RIGHT);
    SetPositionW(vAxis);

    m_oMatrix.m_mMatrix.SetTranslation(m_oMatrix.m_mMatrix.GetTranslation() + vAxis * m_fSpeed * a_fDeltaTime);
}

void AFreeCamera::Turn(TFLOAT a_fAngle)
{
    RotateAroundWorldUp(-a_fAngle);
}

void AFreeCamera::Tilt(TFLOAT a_fAngle)
{
    RotateAroundRight(-a_fAngle, 0.01f);
}

void AFreeCamera::SetSpeed(TFLOAT a_fSpeed)
{
    m_fSpeed = a_fSpeed;
}
