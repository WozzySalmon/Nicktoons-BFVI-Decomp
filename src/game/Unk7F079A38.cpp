// The data for what a player has left.
#include <new>
#include "game/GUICommon.h"
#include "game/TUnk7F077878.h"
#include "game/TUnk7F078F7C.h"

const TCHAR *TUnk7F078F7C::GetPicture(TINT a_iIndex)
{
    const TCHAR *const *pszPictures = lbl_8013524C->m_pData->m_aszPictures;
    return pszPictures[a_iIndex];
}

void TUnk7F078F7C::GetPosition(TINT a_iIndex, TFLOAT &a_rfX, TFLOAT &a_rfY)
{
    const TVector2 *pPositions = lbl_8013524C->m_pData->m_avPositions;
    a_rfX = pPositions[a_iIndex].x;
    a_rfY = pPositions[a_iIndex].y;
}

const TCHAR *TUnk7F078F7C::GetExtra1Picture()
{
    return lbl_8013524C->m_pData->m_szExtra1;
}

const TCHAR *TUnk7F078F7C::GetExtra2Picture()
{
    return lbl_8013524C->m_pData->m_szExtra2;
}
