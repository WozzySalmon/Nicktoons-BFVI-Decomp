// The vibration of the controllers (Unite's game/AJoinManager.cpp).
#include <new>
#include "game/AApplication.h"
#include "game/AVibrationManager.h"
#include "game/ASaveFile.h"
#include "game/APlayerManager.h"
#include "toshi/TMemory.h"


AVibrationManager *AVibrationManager::ms_pSingleton = TNULL;

typedef TInputGCDeviceController::MotorCommand MotorCommand;

// A step of an effect: when, and what.
struct EffectStep {
    TFLOAT m_fTime;
    TUINT m_uiCommand;
};

static EffectStep s_aEffect0[4] = {
    {0.0f, MotorCommand::COMMAND_RUMBLE},
    {0.25f, MotorCommand::COMMAND_STOP},
    {0.5f, MotorCommand::COMMAND_RUMBLE},
    {0.75f, MotorCommand::COMMAND_STOP_HARD},
};
static EffectStep s_aEffect1[2] = {{0.0f, MotorCommand::COMMAND_RUMBLE}, {0.1f, MotorCommand::COMMAND_STOP_HARD}};
static EffectStep s_aEffect2[2] = {{0.0f, MotorCommand::COMMAND_RUMBLE}, {0.2f, MotorCommand::COMMAND_STOP_HARD}};
static EffectStep s_aEffect3[2] = {{0.0f, MotorCommand::COMMAND_RUMBLE}, {0.3f, MotorCommand::COMMAND_STOP_HARD}};
static EffectStep s_aEffect4[2] = {{0.0f, MotorCommand::COMMAND_RUMBLE}, {0.2f, MotorCommand::COMMAND_STOP_HARD}};
static EffectStep s_aEffect5[2] = {{0.0f, MotorCommand::COMMAND_RUMBLE}, {0.4f, MotorCommand::COMMAND_STOP_HARD}};
static EffectStep s_aEffect6[2] = {{0.0f, MotorCommand::COMMAND_RUMBLE}, {0.6f, MotorCommand::COMMAND_STOP_HARD}};
static EffectStep s_aEffect7[2] = {{0.0f, MotorCommand::COMMAND_RUMBLE}, {0.3f, MotorCommand::COMMAND_STOP_HARD}};
static EffectStep s_aEffect8[2] = {{0.0f, MotorCommand::COMMAND_RUMBLE}, {0.6f, MotorCommand::COMMAND_STOP_HARD}};
static EffectStep s_aEffect9[2] = {{0.0f, MotorCommand::COMMAND_RUMBLE}, {0.9f, MotorCommand::COMMAND_STOP_HARD}};

struct Effect {
    EffectStep *m_pSteps; // 0x0
    TINT m_iNumSteps;     // 0x4
};

static Effect s_aEffects[AVibrationManager::NUM_EFFECTS] = {
    {s_aEffect0, 4}, {s_aEffect1, 2}, {s_aEffect2, 2}, {s_aEffect3, 2}, {s_aEffect4, 2},
    {s_aEffect5, 2}, {s_aEffect6, 2}, {s_aEffect7, 2}, {s_aEffect8, 2}, {s_aEffect9, 2},
};

AVibrationManager::AVibrationManager()
    : m_iLastRequest(-1), m_pMotors(TNULL), m_iNumMotors(0), m_uiFlags(0), m_iPlayers(2)
{
    CreateMotors();
}

AVibrationManager::~AVibrationManager()
{
    Reset();
    delete[] m_pMotors;
}

void AVibrationManager::Update(TFLOAT a_fDeltaTime)
{
    if (AreMotorsOff() == TTRUE)
        return;

    // The request of the highest priority that starts, for each controller.
    TINT aiRequests[NUM_MOTORS];
    TINT aiPriorities[NUM_MOTORS];
    TINT aiPlayers[NUM_MOTORS];
    AInputDeviceHandle *apControllers[NUM_MOTORS];
    for (TINT i = 0; i < NUM_MOTORS; i++) {
        aiRequests[i] = -1;
        aiPriorities[i] = -1;
        aiPlayers[i] = -1;
        apControllers[i] = TNULL;
    }

    Request *pRequests = m_aRequests;
    for (TINT j = 0; j < MAX_REQUESTS; j++) {
        Request &rRequest = pRequests[j];
        if (rRequest.m_fTime < 0.0f) {
            if (rRequest.m_bLoop == TTRUE)
                rRequest.m_fTime = rRequest.m_fLength;
            else
                rRequest.Reset();
        }
        if (rRequest.m_fTime == rRequest.m_fLength) {
            TINT iController = rRequest.m_pController->m_iIndex;
            if (iController != 4 && CheckHigherPriority(aiPriorities[iController], rRequest.m_iPriority) == TTRUE) {
                aiRequests[iController] = j;
                aiPriorities[iController] = rRequest.m_iPriority;
                aiPlayers[iController] = rRequest.m_iPlayer;
                apControllers[iController] = rRequest.m_pController;
            }
        }
    }

    AInputManager2 *pInput = AInputManager2::ms_pSingleton;
    TBOOL bInput = pInput != TNULL;
    if (bInput == TTRUE) {
        APlayerManager *pPlayers = TNULL;
        TBOOL bPlayers = APlayerManager::ms_pSingleton != TNULL;
        if (bPlayers == TTRUE)
            pPlayers = APlayerManager::ms_pSingleton;
        for (TINT k = 0; k < NUM_MOTORS; k++) {
            if (aiPlayers[k] != -1 && pPlayers) {
                APlayer *pPlayer = pPlayers->GetPlayerAt(aiPlayers[k]);
                if (!pPlayer || !pPlayer->m_pPlayer)
                    continue;
            }
            TINT iRequest = aiRequests[k];
            if (iRequest == -1)
                continue;
            TInputGCDeviceController *pController = (TInputGCDeviceController *)pInput->GetControllerHandle(k)->m_pDevice;
            if (!pController || pController != GetMotor(pController)->m_pController)
                continue;
            TVibrator *pMotor = GetMotor(pController);
            if (pMotor && !IsFlagged(FLAG_PAUSED))
                {
                    Request *pRequest = pRequests + iRequest;
                    pMotor->RunScript(pRequest->m_pSteps, pRequest->m_iNumSteps);
                }
        }
    }

    for (TINT l = 0; l < MAX_REQUESTS; l++) {
        if (pRequests[l].m_iEffect != -1 && pRequests[l].m_fTime >= 0.0f)
            pRequests[l].m_fTime -= a_fDeltaTime;
    }

    if (!IsFlagged(FLAG_PAUSED)) {
        for (TINT m = 0; m < m_iNumMotors; m++) {
            m_pMotors[m].Pause(TFALSE);
            m_pMotors[m].Update(a_fDeltaTime);
        }
    } else {
        for (TINT n = 0; n < m_iNumMotors; n++)
            m_pMotors[n].Pause(TTRUE);
    }
}

void AVibrationManager::Pause()
{
    m_uiFlags |= FLAG_PAUSED;
    for (TINT i = 0; i < m_iNumMotors; i++)
        m_pMotors[i].Pause(TTRUE);
}

void AVibrationManager::Reset()
{
    for (TINT i = 0; i < MAX_REQUESTS; i++)
        m_aRequests[i].Reset();
    for (TINT j = 0; j < m_iNumMotors; j++)
        m_pMotors[j].Reset();
}

// Two functions the linker dropped: this one made a request too, and the other
// (after GetEffectLength) gave -1.0f.
static TSTRIPPED void AVibrationManager_StrippedRequest(AVibrationManager *a_pThis)
{
    AVibrationManager::Request oRequest;
    a_pThis->AddRequest(oRequest);
}

TINT AVibrationManager::Play(TINT a_iController, TINT a_iEffect, TINT a_iPlayer, TINT a_iPriority, TBOOL a_bLoop)
{
    if (IsMotorOff(a_iController) == TTRUE)
        return -1;

    Request oRequest;
    oRequest.m_pController = AInputManager2::ms_pSingleton->GetDeviceHandle(a_iController);
    oRequest.m_iPlayer = a_iPlayer;
    oRequest.m_iPriority = a_iPriority;
    oRequest.m_iEffect = a_iEffect;
    GetEffect(a_iEffect, oRequest.m_pSteps, oRequest.m_iNumSteps);
    TFLOAT fLength = GetEffectLength(oRequest.m_iEffect);
    oRequest.m_bLoop = a_bLoop;
    oRequest.m_fTime = fLength;
    oRequest.m_fLength = fLength;
    return AddRequest(oRequest);
}

TBOOL AVibrationManager::CheckHigherPriority(TINT a_iPriority, TINT a_iNewPriority)
{
    if (a_iNewPriority == 999)
        return TTRUE;
    return a_iNewPriority > a_iPriority;
}

TINT AVibrationManager::AddRequest(const Request &a_rcRequest)
{
    TINT iRequest = FindFreeRequest();
    if (iRequest == -1)
        return -1;
    Request *pRequests = m_aRequests;
    Request &rRequest = pRequests[iRequest];
    rRequest = a_rcRequest;
    return iRequest;
}

TINT AVibrationManager::FindFreeRequest()
{
    TINT iLastRequest = m_iLastRequest;
    TINT iRequest = iLastRequest + 1;
    do {
        if (iRequest == MAX_REQUESTS)
            iRequest = 0;
        if (iRequest == iLastRequest) {
            iRequest = -1;
            break;
        }
        Request *pRequest = &m_aRequests[iRequest];
        if (pRequest->m_fTime < 0.0f)
            break;
        iRequest++;
    } while (TTRUE);
    if (iRequest != -1)
        m_iLastRequest = iRequest;
    return iRequest;
}

TFLOAT AVibrationManager::GetEffectLength(TINT a_iEffect)
{
    MotorCommand *pSteps = TNULL;
    TINT iNumSteps = 0;
    if (GetEffect(a_iEffect, pSteps, iNumSteps) == TTRUE) {
        MotorCommand *pEnd = pSteps + iNumSteps;
        return pEnd[-1].m_fTime;
    }
    return -1.0f;
}

static TSTRIPPED TFLOAT AVibrationManager_StrippedMinusOne() { return -1.0f; }

TBOOL AVibrationManager::GetEffect(TUINT a_uiEffect, MotorCommand *&a_rpSteps, TINT &a_riNumSteps)
{
    if (a_uiEffect < NUM_EFFECTS) {
        a_rpSteps = (MotorCommand *)s_aEffects[a_uiEffect].m_pSteps;
        a_riNumSteps = s_aEffects[a_uiEffect].m_iNumSteps;
        return TTRUE;
    }
    a_rpSteps = TNULL;
    a_riNumSteps = 0;
    return TFALSE;
}

void AVibrationManager::CreateMotors()
{
    m_pMotors = new TVibrator[NUM_MOTORS];
    m_iNumMotors = NUM_MOTORS;
    if (g_oTheApp.m_pSaveFile->m_pData->m_oSettings.m_uiVibration == 1)
        m_uiFlags |= FLAG_ENABLED;
    else
        m_uiFlags &= ~FLAG_ENABLED;
}

void AVibrationManager::SetEnabled(TBOOL a_bEnabled)
{
    g_oTheApp.m_pSaveFile->m_pData->m_oSettings.SetVibration((void *)a_bEnabled);
    for (TINT i = 0; i < m_iNumMotors; i++) {
        if (m_pMotors[i].m_pController)
            m_pMotors[i].Enable(a_bEnabled);
    }
    if (a_bEnabled)
        m_uiFlags |= FLAG_ENABLED;
    else
        m_uiFlags &= ~FLAG_ENABLED;
}

TBOOL AVibrationManager::IsMotorEnabled(TINT a_iMotor)
{
    if (a_iMotor == -1 || !m_pMotors[a_iMotor].m_pController)
        return TFALSE;
    return m_pMotors[a_iMotor].m_uiFlags & TVibrator::FLAG_ENABLED;
}

TBOOL AVibrationManager::IsMotorEnabled(AInputDeviceHandle *a_pController)
{
    return IsMotorEnabled(FindMotor(a_pController));
}

TBOOL AVibrationManager::SetMotorEnabled(TBOOL a_bEnabled, TINT a_iMotor)
{
    if (m_pMotors[a_iMotor].m_pController) {
        m_pMotors[a_iMotor].Enable(a_bEnabled);
        return TTRUE;
    }
    return TFALSE;
}

TBOOL AVibrationManager::SetMotorEnabled(TBOOL a_bEnabled, AInputDeviceHandle *a_pController)
{
    return SetMotorEnabled(a_bEnabled, FindMotor(a_pController));
}

TINT AVibrationManager::FindMotor(AInputDeviceHandle *a_pController)
{
    for (TINT i = 0; i < NUM_MOTORS; i++) {
        if (m_pMotors[i].m_pController == a_pController->GetPointer())
            return i;
    }
    return -1;
}

TVibrator *AVibrationManager::Alloc(TInputGCDeviceController *a_pController)
{
    TINT iPort = a_pController->GetPortIndex();
    TVibrator *pMotor = (TVibrator *)(iPort * sizeof(TVibrator) + (TUINT)m_pMotors);
    if (!pMotor->m_pController) {
        if (m_pMotors[iPort].Create(a_pController) == TTRUE) {
            m_pMotors[iPort].Enable(IsFlagged(FLAG_ENABLED));
            return &m_pMotors[iPort];
        } else {
            m_pMotors[iPort].Destroy();
            return TNULL;
        }
    }
    return pMotor;
}

TVibrator *AVibrationManager::GetMotor(TInputGCDeviceController *a_pController)
{
    for (TINT i = 0; i < m_iNumMotors; i++) {
        if (a_pController == m_pMotors[i].m_pController)
            return &m_pMotors[i];
    }
    return TNULL;
}

TVibrator *AVibrationManager::GetMotor(TINT a_iMotor)
{
    return &m_pMotors[a_iMotor];
}

void AVibrationManager::PlayForPlayers(TINT a_iEffect)
{
    APlayerManager *pPlayers = APlayerManager::ms_pSingleton;
    TINT iNumPlayers = pPlayers->m_oPlayers.Size();
    APlayer *pPlayer;
    for (TINT i = 0; i < iNumPlayers; i++) {
        pPlayer = pPlayers->GetPlayerAt(i);
        if (pPlayer) {
            if ((m_iPlayers == 0 || m_iPlayers == 2) && i == 0) {
                AInputDeviceHandle oController = pPlayer->m_oController;
                Play(oController.GetIndex(), a_iEffect, -1, 0, TFALSE);
            }
            if ((m_iPlayers == 1 || m_iPlayers == 2) && APlayerManager::ms_pSingleton->m_oPlayers.Size() == 2 && i == 1) {
                AInputDeviceHandle oController = pPlayer->m_oController;
                Play(oController.GetIndex(), a_iEffect, -1, 0, TFALSE);
            }
        }
    }
}

TBOOL AVibrationManager::AreMotorsOff()
{
    TBOOL bOff = TTRUE;
    for (TINT i = 0; i < NUM_MOTORS; i++) {
        TVibrator *pMotor = GetMotor(i);
        if (pMotor && (pMotor->m_uiFlags & TVibrator::FLAG_ENABLED)) {
            bOff = TFALSE;
            break;
        }
    }
    return bOff;
}

TBOOL AVibrationManager::IsMotorOff(TINT a_iMotor)
{
    TVibrator *pMotor = GetMotor(a_iMotor);
    TBOOL bOff = TFALSE;
    if (!pMotor || (pMotor->m_uiFlags & TVibrator::FLAG_ENABLED) == 0)
        bOff = TTRUE;
    return bOff;
}
