// Unit 0x7F0C91E0-0x7F0C9580: gives the characters' motors their turns
// (include/game/AGndMotorManager.h).
#include <new>
#include "toshi/TMemory.h"
#include "game/AGndMotorManager.h"

AGndMotorManager *AGndMotorManager::ms_pSingleton = TNULL;

AGndMotorManager::AGndMotorManager()
{
}

AGndMotorManager::~AGndMotorManager()
{
    m_oMotors.RemoveAll();
}

void AGndMotorManager::Add(AGndMotorComponent *a_pMotor)
{
    TBOOL bWasEmpty = m_oMotors.IsEmpty();
    m_oMotors.PushBack(a_pMotor);
    if (bWasEmpty == TTRUE)
        m_itTurn = m_oMotors.Begin();
}

void AGndMotorManager::Remove(AGndMotorComponent *a_pMotor)
{
    for (T2DList<AGndMotorComponent>::Iterator it = m_oMotors.Begin(); it != m_oMotors.End(); it++) {
        if ((AGndMotorComponent *)it == a_pMotor) {
            if (it == m_itTurn) {
                m_itTurn++;
                if (m_itTurn == m_oMotors.End())
                    m_itTurn++;
            }
            T2DList<AGndMotorComponent>::Iterator itOld = it;
            m_oMotors.Erase(itOld);
            break;
        }
    }
}

void AGndMotorManager::Update(TFLOAT a_fDeltaTime)
{
    if (!m_oMotors.IsEmpty()) {
        T2DList<AGndMotorComponent>::Iterator it = m_itTurn;
        for (it++; it != m_itTurn; it++) {
            if (it != m_oMotors.End()) {
                if (it->IsFlagged(AGndMotorComponent::FLAG_WantsTurn)) {
                    it->m_uiFlags |= AGndMotorComponent::FLAG_HasTurn;
                    break;
                }
            }
        }
        m_itTurn = it;
    }
}
