// Unit 0x7F18B6C0-0x7F18B994: TVibrator, which plays a list of rumble steps
// on a controller (TUnk7F2ABEBCEntry in Nicktoons Unite!).

#include <new>
#include "toshi/TMemory.h"
#include "game/TVibrator.h"

TVibrator::TVibrator()
{
    m_uiFlags = 0;
    m_pController = TNULL;
    m_pSteps = TNULL;
    m_iNumSteps = 0;
    m_iStep = 0;
    m_fTime = 0.0f;
}

TVibrator::~TVibrator()
{
}

TBOOL TVibrator::Create(TInputGCDeviceController *a_pController)
{
    m_uiFlags |= FLAG_ENABLED;
    m_pController = a_pController;
    return TTRUE;
}

void TVibrator::Destroy()
{
    Reset();
    m_pController = TNULL;
    m_uiFlags = 0;
}

void TVibrator::Reset()
{
    m_pSteps = TNULL;
    m_iNumSteps = 0;
    m_iStep = 0;
    if (m_pController)
        m_pController->StopMotorHard();
}

void TVibrator::Enable(TINT a_iEnable)
{
    if (a_iEnable) {
        m_uiFlags |= FLAG_ENABLED;
    } else {
        m_uiFlags &= ~FLAG_ENABLED;
        Reset();
    }
}

void TVibrator::Update(TFLOAT a_fDeltaTime)
{
    if (m_pController && (m_uiFlags & FLAG_ENABLED) && !(m_uiFlags & FLAG_PAUSED) && m_iStep < m_iNumSteps) {
        m_fTime += a_fDeltaTime;
        TInputGCDeviceController::MotorCommand *pStep = m_pSteps + m_iStep;
        if (pStep) {
            while (pStep->m_fTime <= m_fTime) {
                m_pController->SetMotor(*pStep);
                m_iStep++;
                if (m_iStep < m_iNumSteps) {
                    pStep++;
                } else {
                    m_pSteps = TNULL;
                    m_iNumSteps = 0;
                    m_iStep = 0;
                    pStep = TNULL;
                }
                if (pStep == TNULL)
                    break;
            }
        }
    }
}

void TVibrator::Pause(TINT a_iPause)
{
    if (m_pController) {
        if (a_iPause) {
            m_uiFlags |= FLAG_PAUSED;
            m_pController->StopMotorHard();
        } else {
            m_uiFlags &= ~FLAG_PAUSED;
            Update(0.0f);
        }
    }
}

TBOOL TVibrator::RunScript(TInputGCDeviceController::MotorCommand *a_pSteps, TINT a_iNumSteps)
{
    if (m_pController && m_iStep >= m_iNumSteps) {
        m_pSteps = a_pSteps;
        m_iStep = 0;
        m_iNumSteps = a_iNumSteps;
        m_fTime = 0.0f;
        return TTRUE;
    }
    return TFALSE;
}
