// Unit 0x7F1413B4-0x7F141604: moves all players to a place.
#include <new>
#include "game/ABaseEntity.h"
#include "game/APlayerEntity.h"
#include "game/APlayerManager.h"

TVector4 GetPlayerPlace(TINT a_iPlayer, const TVector4 &a_rcPosition);

void MovePlayersTo(const TVector4 &a_rcPosition)
{
    APlayerEntity *apPlayers[4];
    APlayerManager::ms_pSingleton->GetCharacters(apPlayers);
    for (TINT i = 0; i < APlayerManager::ms_pSingleton->m_oCharacters.Size(); i++) {
        if (apPlayers[i]->IsClimbState(apPlayers[i]->m_iEntityState))
            apPlayers[i]->StopMoving();
        apPlayers[i]->Teleport(GetPlayerPlace(i, a_rcPosition));
    }
}

void MovePlayersToEntity(ABaseEntity *a_pEntity)
{
    if (APlayerManager::ms_pSingleton->GetPlayerAt(APlayerManager::ms_pSingleton->m_iMainPlayer)->m_pPlayer && a_pEntity) {
        TVector4 vPosition = a_pEntity->GetPosition();
        vPosition.y -= 0.5f;
        MovePlayersTo(vPosition);
    }
}

// Beside a_rcPosition, so that they don't stand in each other.
TVector4 GetPlayerPlace(TINT a_iPlayer, const TVector4 &a_rcPosition)
{
    static const TFLOAT s_aafOffsets[4][4] = { { -0.5f, 0.0f, 0.0f, 1.0f }, { 0.5f, 0.0f, 0.0f, 1.0f }, { 0.0f, 0.0f, -0.5f, 1.0f }, { 0.0f, 0.0f, 0.5f, 1.0f } };
    return *(const TVector4 *)s_aafOffsets[a_iPlayer] + a_rcPosition;
}

// Stands in for a function the linker removed (TSTRIPPED). Only its constants
// are left.
static TSTRIPPED TFLOAT Unk7F1413B4_Stripped(TINT a_iIndex)
{
    static const TFLOAT s_afValues[4] = { -1.0f, 0.0f, 0.0f, 0.0f };
    return s_afValues[a_iIndex];
}
