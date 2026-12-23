// Unit 0x7F18B6C0-0x7F18B994: TUnk7F18B6C0, which plays a list of rumble steps
// on a controller (TUnk7F2ABEBCEntry in Nicktoons Unite!).

#include <new>
#include "toshi/TMemory.h"
#include "game/TUnk7F18B6C0.h"

TUnk7F18B6C0::TUnk7F18B6C0()
{
    m_uiFlags = 0;
    m_pController = TNULL;
    m_pSteps = TNULL;
    m_iNumSteps = 0;
    m_iStep = 0;
    m_fTime = 0.0f;
}

TUnk7F18B6C0::~TUnk7F18B6C0()
{
}

TBOOL TUnk7F18B6C0::Unk7F18B714(TInputGCDeviceController *a_pController)
{
    m_uiFlags |= FLAG_ENABLED;
    m_pController = a_pController;
    return TTRUE;
}

void TUnk7F18B6C0::Unk7F18B730()
{
    Unk7F18B768();
    m_pController = TNULL;
    m_uiFlags = 0;
}

void TUnk7F18B6C0::Unk7F18B768()
{
    m_pSteps = TNULL;
    m_iNumSteps = 0;
    m_iStep = 0;
    if (m_pController)
        m_pController->StopMotorHard();
}

void TUnk7F18B6C0::Unk7F18B7A8(TINT a_iEnable)
{
    if (a_iEnable) {
        m_uiFlags |= FLAG_ENABLED;
    } else {
        m_uiFlags &= ~FLAG_ENABLED;
        Unk7F18B768();
    }
}

void TUnk7F18B6C0::Unk7F18B7F4(TFLOAT a_fDeltaTime)
{
    if (m_pController && (m_uiFlags & FLAG_ENABLED) && !(m_uiFlags & FLAG_PAUSED) && m_iStep < m_iNumSteps) {
        m_fTime += a_fDeltaTime;
        TInputGCDeviceController::MotorCommand *pStep = m_pSteps + m_iStep;
        if (pStep) {
            if (!(pStep->m_fTime > m_fTime)) {
                do {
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
                } while (pStep->m_fTime <= m_fTime);
            }
        }
    }
}

void TUnk7F18B6C0::Unk7F18B8E4(TINT a_iPause)
{
    if (m_pController) {
        if (a_iPause) {
            m_uiFlags |= FLAG_PAUSED;
            m_pController->StopMotorHard();
        } else {
            m_uiFlags &= ~FLAG_PAUSED;
            Unk7F18B7F4(0.0f);
        }
    }
}

TBOOL TUnk7F18B6C0::Unk7F18B948(TInputGCDeviceController::MotorCommand *a_pSteps, TINT a_iNumSteps)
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
