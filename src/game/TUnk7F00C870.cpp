// The vibration of the controllers (Unite's game/Unk7F02E34C.cpp).
#include <new>
#include "game/TUnk7F00C870.h"
#include "game/TUnk7F0A7C60.h"
#include "game/TUnk8013558C.h"
#include "toshi/TMemory.h"

extern TUnk80135098 *lbl_80135098 __asm__("lbl_80135098");
extern TUnk7F0A7C60 *lbl_800AD584[] __asm__("lbl_800AD584");

TUnk7F00C870 *TUnk7F00C870::ms_pSingleton = TNULL;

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

static Effect s_aEffects[TUnk7F00C870::NUM_EFFECTS] = {
    {s_aEffect0, 4}, {s_aEffect1, 2}, {s_aEffect2, 2}, {s_aEffect3, 2}, {s_aEffect4, 2},
    {s_aEffect5, 2}, {s_aEffect6, 2}, {s_aEffect7, 2}, {s_aEffect8, 2}, {s_aEffect9, 2},
};

TUnk7F00C870::TUnk7F00C870()
    : m_iLastRequest(-1), m_pMotors(TNULL), m_iNumMotors(0), m_uiFlags(0), m_iPlayers(2)
{
    CreateMotors();
}

TUnk7F00C870::~TUnk7F00C870()
{
    Reset();
    delete[] m_pMotors;
}

void TUnk7F00C870::Update(TFLOAT a_fDeltaTime)
{
    if (AreMotorsOff() == TTRUE)
        return;

    // The request of the highest priority that starts, for each controller.
    TINT aiRequests[NUM_MOTORS];
    TINT aiPriorities[NUM_MOTORS];
    TINT aiPlayers[NUM_MOTORS];
    TUnk80135098Slot *apControllers[NUM_MOTORS];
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
            TINT iController = rRequest.m_pController->m_iUnk4;
            if (iController != 4 && Unk7F00CF24(aiPriorities[iController], rRequest.m_iPriority) == TTRUE) {
                aiRequests[iController] = j;
                aiPriorities[iController] = rRequest.m_iPriority;
                aiPlayers[iController] = rRequest.m_iPlayer;
                apControllers[iController] = rRequest.m_pController;
            }
        }
    }

    TUnk80135098 *pInput = lbl_80135098;
    TBOOL bInput = pInput != TNULL;
    if (bInput == TTRUE) {
        TUnk8013558C *pPlayers = TNULL;
        TBOOL bPlayers = lbl_8013558C != TNULL;
        if (bPlayers == TTRUE)
            pPlayers = lbl_8013558C;
        for (TINT k = 0; k < NUM_MOTORS; k++) {
            if (aiPlayers[k] != -1 && pPlayers) {
                TUnk7F10E2B8Player *pPlayer = pPlayers->Unk7F10E2B8(aiPlayers[k]);
                if (!pPlayer || !pPlayer->m_pPlayer)
                    continue;
            }
            TINT iRequest = aiRequests[k];
            if (iRequest == -1)
                continue;
            TInputGCDeviceController *pController = (TInputGCDeviceController *)pInput->Unk7F00A9FC(k)->m_pUnk0;
            if (!pController || pController != GetMotor(pController)->m_pController)
                continue;
            TUnk7F18B6C0 *pMotor = GetMotor(pController);
            if (pMotor && !IsFlagged(FLAG_PAUSED))
                {
                    Request *pRequest = pRequests + iRequest;
                    pMotor->Unk7F18B948(pRequest->m_pSteps, pRequest->m_iNumSteps);
                }
        }
    }

    for (TINT l = 0; l < MAX_REQUESTS; l++) {
        if (pRequests[l].m_iEffect != -1 && pRequests[l].m_fTime >= 0.0f)
            pRequests[l].m_fTime -= a_fDeltaTime;
    }

    if (!IsFlagged(FLAG_PAUSED)) {
        for (TINT m = 0; m < m_iNumMotors; m++) {
            m_pMotors[m].Unk7F18B8E4(TFALSE);
            m_pMotors[m].Unk7F18B7F4(a_fDeltaTime);
        }
    } else {
        for (TINT n = 0; n < m_iNumMotors; n++)
            m_pMotors[n].Unk7F18B8E4(TTRUE);
    }
}

void TUnk7F00C870::Pause()
{
    m_uiFlags |= FLAG_PAUSED;
    for (TINT i = 0; i < m_iNumMotors; i++)
        m_pMotors[i].Unk7F18B8E4(TTRUE);
}

void TUnk7F00C870::Reset()
{
    for (TINT i = 0; i < MAX_REQUESTS; i++)
        m_aRequests[i].Reset();
    for (TINT j = 0; j < m_iNumMotors; j++)
        m_pMotors[j].Unk7F18B768();
}

TINT TUnk7F00C870::Play(TINT a_iController, TINT a_iEffect, TINT a_iPlayer, TINT a_iPriority, TBOOL a_bLoop)
{
    if (IsMotorOff(a_iController) == TTRUE)
        return -1;

    Request oRequest;
    oRequest.m_pController = lbl_80135098->Unk7F00A4B0(a_iController);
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

// Two functions the linker dropped: this one made a request too, and the other
// (after GetEffectLength) gave -1.0f.
static TSTRIPPED void TUnk7F00C870_StrippedRequest(TUnk7F00C870 *a_pThis)
{
    TUnk7F00C870::Request oRequest;
    a_pThis->AddRequest(oRequest);
}

TBOOL TUnk7F00C870::Unk7F00CF24(TINT a_iPriority, TINT a_iNewPriority)
{
    if (a_iNewPriority == 999)
        return TTRUE;
    return a_iNewPriority > a_iPriority;
}

TINT TUnk7F00C870::AddRequest(const Request &a_rcRequest)
{
    TINT iRequest = FindFreeRequest();
    if (iRequest == -1)
        return -1;
    Request *pRequests = m_aRequests;
    Request &rRequest = pRequests[iRequest];
    rRequest = a_rcRequest;
    return iRequest;
}

TINT TUnk7F00C870::FindFreeRequest()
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

TFLOAT TUnk7F00C870::GetEffectLength(TINT a_iEffect)
{
    MotorCommand *pSteps = TNULL;
    TINT iNumSteps = 0;
    if (GetEffect(a_iEffect, pSteps, iNumSteps) == TTRUE) {
        MotorCommand *pEnd = pSteps + iNumSteps;
        return pEnd[-1].m_fTime;
    }
    return -1.0f;
}

static TSTRIPPED TFLOAT TUnk7F00C870_StrippedMinusOne() { return -1.0f; }

TBOOL TUnk7F00C870::GetEffect(TUINT a_uiEffect, MotorCommand *&a_rpSteps, TINT &a_riNumSteps)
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

void TUnk7F00C870::CreateMotors()
{
    m_pMotors = new TUnk7F18B6C0[NUM_MOTORS];
    m_iNumMotors = NUM_MOTORS;
    if (lbl_800AD584[0]->m_pUnkC->m_oUnk420.m_uiUnkD == 1)
        m_uiFlags |= FLAG_ENABLED;
    else
        m_uiFlags &= ~FLAG_ENABLED;
}

void TUnk7F00C870::SetEnabled(TBOOL a_bEnabled)
{
    lbl_800AD584[0]->m_pUnkC->m_oUnk420.Unk7F0A8138((void *)a_bEnabled);
    for (TINT i = 0; i < m_iNumMotors; i++) {
        if (m_pMotors[i].m_pController)
            m_pMotors[i].Unk7F18B7A8(a_bEnabled);
    }
    if (a_bEnabled)
        m_uiFlags |= FLAG_ENABLED;
    else
        m_uiFlags &= ~FLAG_ENABLED;
}

TBOOL TUnk7F00C870::IsMotorEnabled(TINT a_iMotor)
{
    if (a_iMotor == -1 || !m_pMotors[a_iMotor].m_pController)
        return TFALSE;
    return m_pMotors[a_iMotor].m_uiFlags & TUnk7F18B6C0::FLAG_ENABLED;
}

TBOOL TUnk7F00C870::IsMotorEnabled(TUnk80135098::TUnk138 *a_pController)
{
    return IsMotorEnabled(FindMotor(a_pController));
}

TBOOL TUnk7F00C870::SetMotorEnabled(TBOOL a_bEnabled, TINT a_iMotor)
{
    if (m_pMotors[a_iMotor].m_pController) {
        m_pMotors[a_iMotor].Unk7F18B7A8(a_bEnabled);
        return TTRUE;
    }
    return TFALSE;
}

TBOOL TUnk7F00C870::SetMotorEnabled(TBOOL a_bEnabled, TUnk80135098::TUnk138 *a_pController)
{
    return SetMotorEnabled(a_bEnabled, FindMotor(a_pController));
}

TINT TUnk7F00C870::FindMotor(TUnk80135098::TUnk138 *a_pController)
{
    for (TINT i = 0; i < NUM_MOTORS; i++) {
        if (m_pMotors[i].m_pController == a_pController->GetPointer())
            return i;
    }
    return -1;
}

TUnk7F18B6C0 *TUnk7F00C870::AddController(TInputGCDeviceController *a_pController)
{
    TINT iPort = a_pController->GetPortIndex();
    TUnk7F18B6C0 *pMotor = (TUnk7F18B6C0 *)(iPort * sizeof(TUnk7F18B6C0) + (TUINT)m_pMotors);
    if (!pMotor->m_pController) {
        if (m_pMotors[iPort].Unk7F18B714(a_pController) == TTRUE) {
            m_pMotors[iPort].Unk7F18B7A8(IsFlagged(FLAG_ENABLED));
            return &m_pMotors[iPort];
        } else {
            m_pMotors[iPort].Unk7F18B730();
            return TNULL;
        }
    }
    return pMotor;
}

TUnk7F18B6C0 *TUnk7F00C870::GetMotor(TInputGCDeviceController *a_pController)
{
    for (TINT i = 0; i < m_iNumMotors; i++) {
        if (a_pController == m_pMotors[i].m_pController)
            return &m_pMotors[i];
    }
    return TNULL;
}

TUnk7F18B6C0 *TUnk7F00C870::GetMotor(TINT a_iMotor)
{
    return &m_pMotors[a_iMotor];
}

void TUnk7F00C870::PlayForPlayers(TINT a_iEffect)
{
    TUnk8013558C *pPlayers = lbl_8013558C;
    TINT iNumPlayers = pPlayers->m_oUnk04.Unk7F0050A8();
    TUnk7F10E2B8Player *pPlayer;
    for (TINT i = 0; i < iNumPlayers; i++) {
        pPlayer = pPlayers->Unk7F10E2B8(i);
        if (pPlayer) {
            if ((m_iPlayers == 0 || m_iPlayers == 2) && i == 0) {
                TUnk80135098::TUnk138 oController = pPlayer->m_oController;
                Play(oController.GetIndex(), a_iEffect, -1, 0, TFALSE);
            }
            if ((m_iPlayers == 1 || m_iPlayers == 2) && lbl_8013558C->m_oUnk04.Unk7F0050A8() == 2 && i == 1) {
                TUnk80135098::TUnk138 oController = pPlayer->m_oController;
                Play(oController.GetIndex(), a_iEffect, -1, 0, TFALSE);
            }
        }
    }
}

TBOOL TUnk7F00C870::AreMotorsOff()
{
    TBOOL bOff = TTRUE;
    for (TINT i = 0; i < NUM_MOTORS; i++) {
        TUnk7F18B6C0 *pMotor = GetMotor(i);
        if (pMotor && (pMotor->m_uiFlags & TUnk7F18B6C0::FLAG_ENABLED)) {
            bOff = TFALSE;
            break;
        }
    }
    return bOff;
}

TBOOL TUnk7F00C870::IsMotorOff(TINT a_iMotor)
{
    TUnk7F18B6C0 *pMotor = GetMotor(a_iMotor);
    TBOOL bOff = TFALSE;
    if (!pMotor || (pMotor->m_uiFlags & TUnk7F18B6C0::FLAG_ENABLED) == 0)
        bOff = TTRUE;
    return bOff;
}
