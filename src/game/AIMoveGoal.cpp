// Unit 0x7F14E61C-0x7F14E714: AIMoveGoal_t's reset, with the static vector
// it resets the goal to (as in Nicktoons Unite!).
#include <new>
#include "game/AIMoveGoal.h"

const TVector4 &AIMoveGoal_t::GetGoal() const
{
    return m_vGoal;
}

static TVector4 s_vInvalidGoal(0.0f, -10000.0f, 0.0f, -10000.0f);

void AIMoveGoal_t::Reset()
{
    m_vGoal = s_vInvalidGoal;
    m_vFacing = TVector4::VEC_ZERO;
    m_iUnused20 = 1;
    m_eMoveType = 4;
    m_fRadius = 0.0f;
}
