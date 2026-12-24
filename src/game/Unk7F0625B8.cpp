// A box with the pickups of a level.
#include <new>
#include "toshi/TMemory.h"
#include "game/GUICommon.h"
#include "game/ALevelPickupsBox.h"

// The order of the kinds of pickups.
static const TINT s_aiPickups[7] = { 4, 0, 10, 8, 2, 12, 6 };

// The removed constructor; only its strings and numbers are left.
static TSTRIPPED TINT ALevelPickupsBox_Stripped(TFLOAT *a_pfOut, TINT a_iIndex)
{
    TString16().Format(TS16_LITERAL("\000%\000s\000 \000%\000d\000 \000/\000 \000%\000d\000\n\000"));
    a_pfOut[0] = 5.0f;
    a_pfOut[1] = 0.0f;
    a_pfOut[2] = 1.0f;
    a_pfOut[3] = 20.0f;
    return s_aiPickups[a_iIndex];
}

ALevelPickupsBox::~ALevelPickupsBox()
{
    m_oTable.RemoveElement(&m_oText1);
    m_oTable.RemoveElement(&m_oCounts);
    m_oTable.RemoveElement(&m_oText2);
    m_oTable.RemoveElement(&m_oUnk4D0);
    m_oTable.RemoveSelf();
}
