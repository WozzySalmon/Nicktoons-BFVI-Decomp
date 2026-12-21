// Seeded unit game/Unk7F18B6C0.cpp (remaining functions are still original bytes).

#include <new>
#include "toshi/Defines.h"
#include "toshi/TInputDeviceController.h"
#include "toshi/T2DList.h"
#include "toshi/TVector2.h"

class TInputGCDeviceController : public TInputDeviceController {
public:
    struct MotorCommand {
        union {
            TINT m_iUnk0;
            TFLOAT m_fTime;
        };
        TUINT m_uiCommand;
    };

    virtual void SetMotor(const MotorCommand &a_rCommand) __asm__("fn_7F18B1BC");
};

class TUnk7F18B994 {
public:
    TUINT32 Unk7F18BAC4() const __asm__("fn_7F18BAC4");
    TUINT32 m_uiUnk00;
};

TUINT32 TUnk7F18B994::Unk7F18BAC4() const { return m_uiUnk00; }

class TUnk7F18B6C0 {
public:
    void Unk7F18B7F4(TFLOAT a_fDeltaTime);

    TUINT32 m_uiFlags;
    TInputGCDeviceController *m_pController;
    TInputGCDeviceController::MotorCommand *m_pSteps;
    TINT m_iNumSteps;
    TINT m_iStep;
    TFLOAT m_fTime;
};

void TUnk7F18B6C0::Unk7F18B7F4(TFLOAT a_fDeltaTime)
{
    if (m_pController && (m_uiFlags & 1) && !(m_uiFlags & 2) && m_iStep < m_iNumSteps) {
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
