// A box with what a level has.
#include <new>
#include "toshi/TMemory.h"
#include "game/GUICommon.h"
#include "game/TUnk7F06147C.h"

// The removed constructor; only its strings and numbers are left.
static TSTRIPPED void TUnk7F060120_Stripped(TFLOAT *a_pfOut)
{
    a_pfOut[0] = 5.0f;
    a_pfOut[1] = 0.0f;
    a_pfOut[2] = 15.0f;
    a_pfOut[3] = 20.0f;
}

TUnk7F060120::~TUnk7F060120()
{
    m_oTable.RemoveElement(&m_oText);
    m_oTable.RemoveElement(&m_oPlaces);
    m_oTable.RemoveElement(&m_oUnk364);
    m_oTable.RemoveSelf();
}
