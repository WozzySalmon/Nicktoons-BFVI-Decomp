// Unit 0x7F0C91E0-0x7F0C9580: gives the characters' motors their turns
// (include/game/TUnk80135548.h).
#include <new>
#include "toshi/TMemory.h"
#include "game/TUnk80135548.h"

TUnk80135548::TUnk80135548()
{
}

TUnk80135548::~TUnk80135548()
{
    m_oMotors.Unk7F05EC1C();
}

void TUnk80135548::Add(TUnk7F0BE9A4 *a_pMotor)
{
    TBOOL bWasEmpty = m_oMotors.IsEmpty();
    m_oMotors.PushBack(a_pMotor);
    if (bWasEmpty == TTRUE)
        m_itTurn = m_oMotors.Begin();
}

void TUnk80135548::Remove(TUnk7F0BE9A4 *a_pMotor)
{
    for (T2DList<TUnk7F0BE9A4>::Iterator it = m_oMotors.Begin(); it != m_oMotors.End(); it++) {
        if ((TUnk7F0BE9A4 *)it == a_pMotor) {
            if (it == m_itTurn) {
                m_itTurn++;
                if (m_itTurn == m_oMotors.End())
                    m_itTurn++;
            }
            T2DList<TUnk7F0BE9A4>::Iterator itOld = it;
            m_oMotors.Erase(itOld);
            break;
        }
    }
}

void TUnk80135548::Update(TFLOAT a_fDeltaTime)
{
    if (!m_oMotors.IsEmpty()) {
        T2DList<TUnk7F0BE9A4>::Iterator it = m_itTurn;
        for (it++; it != m_itTurn; it++) {
            if (it != m_oMotors.End()) {
                if (it->IsFlagged(TUnk7F0BE9A4::FLAG_WantsTurn)) {
                    it->m_iUnk3F4 |= TUnk7F0BE9A4::FLAG_HasTurn;
                    break;
                }
            }
        }
        m_itTurn = it;
    }
}
