// The data for what a player has left.
#include <new>
#include "game/GUICommon.h"
#include "game/APlayerHud.h"
#include "game/APlayerHudCounter.h"

const TCHAR *APlayerHudCounter::GetPicture(TINT a_iIndex)
{
    const TCHAR *const *pszPictures = APlayerHud::ms_pSingleton->m_pData->m_aszPictures;
    return pszPictures[a_iIndex];
}

void APlayerHudCounter::GetPosition(TINT a_iIndex, TFLOAT &a_rfX, TFLOAT &a_rfY)
{
    const TVector2 *pPositions = APlayerHud::ms_pSingleton->m_pData->m_avPositions;
    a_rfX = pPositions[a_iIndex].x;
    a_rfY = pPositions[a_iIndex].y;
}

const TCHAR *APlayerHudCounter::GetExtra1Picture()
{
    return APlayerHud::ms_pSingleton->m_pData->m_szExtra1;
}

const TCHAR *APlayerHudCounter::GetExtra2Picture()
{
    return APlayerHud::ms_pSingleton->m_pData->m_szExtra2;
}
