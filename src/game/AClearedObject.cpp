// Unit 0x7F171860-0x7F171978: AClearedObject (include/game/AClearedObject.h).

#include <new>
#include "toshi/TMemory.h"
#include "game/AClearedObject.h"
#include "toshi/TUtil.h"

AClearedObject g_oClearedObject;

AClearedObject::AClearedObject()
{
    m_iUnused00 = 0;
    TUtil::MemSet(m_aUnk04, 0, sizeof(m_aUnk04));
}

AClearedObject::~AClearedObject()
{
}
