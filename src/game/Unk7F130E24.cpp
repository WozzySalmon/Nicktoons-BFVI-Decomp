// Unit 0x7F130E24-0x7F1318C8: APropWalkTo, which makes the players walk along
// paths.
#include <new>
#include "toshi/TTextureNames.h"
#include "game/AAINavigator.h"
#include "game/AGameCamera.h"
#include "game/APathfindingComponent.h"
#include "game/APlayerBehaviour.h"
#include "game/APlayerEntity.h"
#include "game/APropWalkTo.h"
#include "game/TUnk7F069E78.h"
#include "game/TUnk80135098.h"
#include "game/TUnk80135134.h"
#include "game/TUnk80135554.h"
#include "game/TUnk80135580.h"
#include "game/TUnk8013558C.h"
#include "game/TUnkStateMgr.h"

extern TUnk80135098 *lbl_80135098 __asm__("lbl_80135098");
extern TUnkStateMgr *lbl_801351C8 __asm__("lbl_801351C8");
extern TUnk80135580 *lbl_80135580 __asm__("lbl_80135580");
// The camera manager. As an array (like g_apPoolBlocks): the compiler then
// keeps the read in Finish after the store before it, as in the original.
extern TUnk80135134 *g_apCameraManager[1] __asm__("lbl_80135134");
extern const TFLOAT g_fEpsilon __asm__("lbl_80136CD4");

TDEFINE_CLASS(APropWalkTo, APropTrigger, 0x10000, 16);

APropWalkTo::APropWalkTo()
    : m_bActive(TFALSE), m_bWalk(TTRUE), m_iNumCharacters(0), m_bBlackOnTrigger(TFALSE)
{
    for (TINT i = 0; i < MAX_CHARACTERS; i++) {
        m_apPlayers[i] = TNULL;
        m_aiStarts[i] = 0;
        m_apPaths[i] = TNULL;
        m_aiPoints[i] = 0;
        m_abDone[i] = TFALSE;
    }
}

APropWalkTo::~APropWalkTo() {}

void APropWalkTo::Unk7F0C23A4(TUnk7F069E78 *a_pProperties)
{
    APropTrigger::Unk7F0C23A4(a_pProperties);
    m_iNumCharacters = a_pProperties->m_iPairCount;
    a_pProperties->Unk7F0C8D90(&m_aiCharacters[0], "Character1");
    a_pProperties->Unk7F0C8D90(&m_aiCharacters[1], "Character2");
    a_pProperties->Unk7F0C8D90(&m_aiCharacters[2], "Character3");
    a_pProperties->Unk7F0C8D90(&m_aiCharacters[3], "Character4");
    a_pProperties->Unk7F0C8EF8(&m_bBlackOnTrigger, "BlackOnTrigger");
    for (TINT i = 0; i < m_iNumCharacters; i++) {
        m_apPaths[i] = &lbl_80135554->GetPath(a_pProperties->m_pPairs[i].m_iUnk0);
        m_aiPoints[i] = m_aiStarts[i] = a_pProperties->m_pPairs[i].m_iUnk4;
    }
}

void APropWalkTo::Unk7F0C27F4()
{
    APropTrigger::Unk7F0C27F4();
}

void APropWalkTo::Unk7F0C210C(TFLOAT a_fDeltaTime)
{
    APropTrigger::Unk7F0C210C(a_fDeltaTime);
    if (m_bActive) {
        TINT iNumDone = 0;
        for (TINT i = 0; i < m_iNumCharacters; i++) {
            if (m_abDone[i]) {
                iNumDone++;
            } else {
                m_afTimesLeft[i] -= a_fDeltaTime;
                if (m_afTimesLeft[i] <= 0.0f) {
                    m_aiPoints[i] = m_aiNextPoints[i];
                    StartPoint(i);
                    if (m_aiNextPoints[i] == -1) {
                        // The end of its path.
                        m_abDone[i] = TTRUE;
                        m_apPlayers[i]->Unk7F0FF9CC(4);
                        ((APlayerBehaviour *)m_apPlayers[i]->GetBehaviour())->Unk7F166AFC(4);
                        if (!m_apPlayers[i]->m_pEntry)
                            m_apPlayers[i]->Unk7F0C2928()->m_pNavigator->ClearGoal(TTRUE);
                        iNumDone++;
                        m_apPlayers[i]->StopMoved();
                        m_apPlayers[i]->Unk7F10B9E8();
                    } else {
                        MovePlayer(i);
                    }
                } else {
                    MovePlayer(i);
                }
            }
        }
        if (iNumDone == m_iNumCharacters)
            Finish();
    }
}

void APropWalkTo::Trigger()
{
    APropTrigger::Trigger();
    if (m_bBlackOnTrigger) {
        lbl_801351C8->Unk7F046638(1.0f);
        ((AGameCamera *)lbl_80135134->m_apCameras[TUnk80135134::CAMERA_Game])->m_iUnk300 = 1;
    }
    FindPlayers();
    lbl_80135098->Unk7F00A374(3);
    for (TINT i = 0; i < m_iNumCharacters; i++) {
        if (!m_apPlayers[i]) {
            m_abDone[i] = TTRUE;
        } else {
            m_abDone[i] = TFALSE;
            m_aiPoints[i] = m_aiStarts[i];
            m_apPlayers[i]->Unk7F10B9E8();
            if (m_apPlayers[i]->m_pEntry) {
                if (m_bWalk)
                    m_apPlayers[i]->Unk7F0FF9CC(1);
                else
                    m_apPlayers[i]->Unk7F0FF9CC(2);
            }
            m_apPlayers[i]->StartMoved(m_bWalk);
            TUnk80135554Path *pPath = m_apPaths[i];
            TVector4 vPosition = pPath->GetPoint(m_aiPoints[i]).m_pUnk08->m_vUnk30;
            m_apPlayers[i]->Unk7F0C2838(vPosition);
            StartPoint(i);
        }
    }
    m_bActive = TTRUE;
    m_pFlags->m_uFlags |= 0x100;
}

TBOOL APropWalkTo::CanObjectTrigger(TObject *a_pObject)
{
    if (m_bActive)
        return TFALSE;
    return APropTrigger::CanObjectTrigger(a_pObject);
}

TUnk80135554Point *APropWalkTo::GetNextPoint(TINT a_iCharacter, TINT a_iPoint, TINT *a_piNext)
{
    TUnk80135554Point &rPoint = m_apPaths[a_iCharacter]->GetPoint(a_iPoint);
    TUnk80135554Point *pNext = TNULL;
    TUnk80135554Point *pSecond = TNULL;
    TINT iNext = -1;
    for (TINT i = 0; i < rPoint.m_iNumNext; i++) {
        if (rPoint.m_pNext[i].m_iUnk02 & 1) {
            if (!pNext) {
                iNext = rPoint.m_pNext[i].m_iPoint;
                pNext = m_apPaths[a_iCharacter]->Unk7F126654(iNext);
            } else if (!pSecond) {
                pSecond = m_apPaths[a_iCharacter]->Unk7F126654(rPoint.m_pNext[i].m_iPoint);
            }
        }
    }
    *a_piNext = iNext;
    return pNext;
}

void APropWalkTo::FindPlayers()
{
    for (TINT i = 0; i < m_iNumCharacters; i++)
        m_apPlayers[i] = lbl_8013558C->Unk7F10E378(m_aiCharacters[i]);
}

void APropWalkTo::Finish()
{
    m_bActive = TFALSE;
    m_pFlags->m_uFlags &= ~0x100;
    if (g_apCameraManager[0]->m_iUnk04 != TUnk80135134::CAMERA_Scripted)
        lbl_80135098->Unk7F00A374(2);
}

void APropWalkTo::StartPoint(TINT a_iCharacter)
{
    TUnk80135554Point &rPoint = m_apPaths[a_iCharacter]->GetPoint(m_aiPoints[a_iCharacter]);
    TUnk80135554Point *pNext = GetNextPoint(a_iCharacter, m_aiPoints[a_iCharacter], &m_aiNextPoints[a_iCharacter]);
    if (pNext) {
        TVector4 vFrom = rPoint.m_pUnk08->m_vUnk30;
        TVector4 vTo = pNext->m_pUnk08->m_vUnk30;
        TFLOAT fDistance = TVector4::Distance(vFrom, vTo);
        if (m_bWalk)
            m_afTimes[a_iCharacter] = fDistance / lbl_80135580->m_fUnk10;
        else
            m_afTimes[a_iCharacter] = fDistance / lbl_80135580->m_fUnk18;
        m_afTimesLeft[a_iCharacter] = m_afTimes[a_iCharacter];
    }
}

void APropWalkTo::MovePlayer(TINT a_iCharacter)
{
    TUnk80135554Path *pPath = m_apPaths[a_iCharacter];
    TUnk80135554Point &rFrom = pPath->GetPoint(m_aiPoints[a_iCharacter]);
    TUnk80135554Point &rTo = pPath->GetPoint(m_aiNextPoints[a_iCharacter]);
    TVector4 vFrom = rFrom.m_pUnk08->m_vUnk30;
    TVector4 vTo = rTo.m_pUnk08->m_vUnk30;
    TVector4::Lerp3(vTo, vTo, vFrom, m_afTimesLeft[a_iCharacter] / m_afTimes[a_iCharacter]);
    m_apPlayers[a_iCharacter]->Unk7F0C2838(vTo);
    m_apPlayers[a_iCharacter]->Unk7F1019BC();
    vTo -= vFrom;
    if (vTo.MagnitudeSq() > g_fEpsilon) {
        vTo.y = 0.0f;
        vTo.NormaliseXZ();
        m_apPlayers[a_iCharacter]->Unk7F0C2870(vTo);
    }
}

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT APropWalkTo_Stripped()
{
    return -1.0f;
}
