// Unit 0x7F128AD0-0x7F129480: APropTrigger (OpenToshi's Entities/APropTrigger.cpp is a later version).
#include <new>
#include "game/ACharEntity.h"
#include "game/AEntityIOPacket.h"
#include "game/APropTrigger.h"
#include "game/AEntityParams.h"
#include "game/AWaypointData.h"
#include "toshi/T2GlobalAllocator.h"


TClass *APropTrigger::GetClass() const { return &ms_oClass; }
TObject *APropTrigger::CreateTObject() { return (TObject *)new APropTrigger(); }
TObject *APropTrigger::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropTrigger(); }
void APropTrigger::InitialiseClass() {}
void APropTrigger::DeinitialiseClass() {}
TClass APropTrigger::ms_oClass("APropTrigger", &AInvisibleEntity::ms_oClass, APropTrigger::CreateTObject, APropTrigger::CreateTObjectInPlace,
                       APropTrigger::InitialiseClass, APropTrigger::DeinitialiseClass, 0x10000,
                       sizeof(APropTrigger), 16);

APropTrigger::APropTrigger()
    : m_bDelayed(TFALSE), m_bTriggered(TFALSE), m_bTriggerOnce(TFALSE), m_fDelay(0.0f), m_fTimer(0.0f), m_oClasses(&g_oGlobalAllocator, 4, 4)
{
    m_iMessage = AEntityIOPacket::MESSAGE_Trigger;
    m_pTriggeredBy = TNULL;
    m_iNumWaypoints = 0;
    m_iDelayedMessage = 0;
}

APropTrigger::~APropTrigger() {}

void APropTrigger::ProcessParams(AEntityParams *a_pProperties)
{
    AInvisibleEntity::ProcessParams(a_pProperties);
    ATriggerUtil::ProcessParams(a_pProperties);
    a_pProperties->GetBoolValue(&m_bTriggerOnce, "TriggerOnce");
    a_pProperties->GetValue(&m_fDelay, "Delay");
    m_iNumWaypoints = a_pProperties->m_iPairCount;
    for (TINT i = 0; i < a_pProperties->m_iPairCount; i++) {
        Waypoint &rWaypoint = m_aWaypoints[i];
        rWaypoint.m_iPath = a_pProperties->m_pPairs[i].m_iPath;
        rWaypoint.m_iPoint = a_pProperties->m_pPairs[i].m_iPoint;
        rWaypoint.m_bToggled = TFALSE;
    }
    TINT iMessageID;
    if (a_pProperties->GetValue(&iMessageID, "MessageID") == TTRUE)
        SetMessageID(iMessageID);
}

void APropTrigger::SetMessageID(TINT a_iMessageID)
{
    switch (a_iMessageID) {
    case MESSAGEID_Trigger:
        m_iMessage = AEntityIOPacket::MESSAGE_Trigger;
        break;
    case MESSAGEID_TurnOff:
        m_iMessage = AEntityIOPacket::MESSAGE_TurnOff;
        break;
    case MESSAGEID_TurnOn:
        m_iMessage = AEntityIOPacket::MESSAGE_TurnOn;
        break;
    }
}

void APropTrigger::PostCreate() { ATriggerUtil::PostCreate(); }

void APropTrigger::Trigger()
{
    TriggerAllTargets(this);
    ToggleWaypoints();
}

void APropTrigger::Trigger(TINT a_iMessage)
{
    SendMessageToTargets(this, a_iMessage);
    ToggleWaypoints();
}

void APropTrigger::ToggleWaypoints()
{
    for (TINT i = 0; i < m_iNumWaypoints; i++) {
        Waypoint &rWaypoint = m_aWaypoints[i];
        if (!rWaypoint.m_bToggled) {
            g_pWaypointData->ToggleFlag(rWaypoint.m_iPoint, rWaypoint.m_iPath);
            rWaypoint.m_bToggled = TTRUE;
        }
    }
}

void APropTrigger::Untrigger()
{
    SendReset(this);
    for (TINT i = 0; i < m_iNumWaypoints; i++) {
        Waypoint &rWaypoint = m_aWaypoints[i];
        if (rWaypoint.m_bToggled) {
            g_pWaypointData->ToggleFlag(rWaypoint.m_iPoint, rWaypoint.m_iPath);
            rWaypoint.m_bToggled = TFALSE;
        }
    }
}

void APropTrigger::Tick(TFLOAT a_fDelta)
{
    AInvisibleEntity::Tick(a_fDelta);
    if (m_bDelayed) {
        m_fTimer -= a_fDelta;
        if (m_fTimer < 0.0f) {
            if (m_iDelayedMessage == 8 || m_iDelayedMessage == 9) {
                Trigger(m_iDelayedMessage);
                m_iDelayedMessage = 0;
            } else {
                Trigger();
            }
            m_bDelayed = TFALSE;
            m_pFlags->m_uFlags &= ~AEntityFlags::FLAG_AlwaysUpdate;
        }
    }
}

// It uses m_fDelay, not a_fDelay.
void APropTrigger::StartDelay(TFLOAT a_fDelay)
{
    m_fTimer = m_fDelay;
    m_bDelayed = TTRUE;
    m_pFlags->m_uFlags |= AEntityFlags::FLAG_AlwaysUpdate;
}

void APropTrigger::StartDelay(TINT a_iMessage, TFLOAT a_fDelay)
{
    m_iDelayedMessage = a_iMessage;
    StartDelay(a_fDelay);
}

void APropTrigger::HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket)
{
    if (a_rcPacket.m_iMessage == AEntityIOPacket::MESSAGE_Touched || a_rcPacket.m_iMessage == AEntityIOPacket::MESSAGE_Trigger) {
        if ((!m_bTriggered || !m_bTriggerOnce) && CanObjectTrigger(a_pCaller)) {
            if (HasUnlockEvent()) {
                DoLevelEvent();
            } else if (m_fDelay <= 0.0f) {
                m_pTriggeredBy = a_pCaller;
                Trigger();
                m_bTriggered = TTRUE;
            } else {
                StartDelay(m_fDelay);
                m_bTriggered = TTRUE;
            }
        }
    } else if (a_rcPacket.m_iMessage == AEntityIOPacket::MESSAGE_EventStarted || a_rcPacket.m_iMessage == AEntityIOPacket::MESSAGE_EventDone) {
        if (m_fDelay <= 0.0f) {
            m_pTriggeredBy = a_pCaller;
            if (a_rcPacket.m_iMessage == AEntityIOPacket::MESSAGE_EventDone)
                Trigger(9);
            else
                Trigger();
            m_bTriggered = TTRUE;
        } else {
            if (a_rcPacket.m_iMessage == AEntityIOPacket::MESSAGE_EventDone)
                StartDelay(9, m_fDelay);
            else
                StartDelay(m_fDelay);
            m_bTriggered = TTRUE;
        }
    } else if (a_rcPacket.m_iMessage == AEntityIOPacket::MESSAGE_Reset) {
        Untrigger();
        m_bTriggered = TFALSE;
    }
}

TBOOL APropTrigger::CanObjectTrigger(TObject *a_pObject)
{
    TBOOL bResult = TFALSE;
    if (a_pObject->IsA(&ACharEntity::ms_oClass)) {
        ACharEntity *pEntity = (ACharEntity *)a_pObject;
        if ((pEntity->GetFlags() & AEntityFlags::FLAG_Player) && !pEntity->m_bHuman)
            return TFALSE;
        if (pEntity->IsFlagged(AEntityFlags::FLAG_Enemy))
            return TFALSE;
    }
    if (m_oClasses.IsEmpty()) {
        bResult = TTRUE;
    } else {
        for (TINT i = 0; i < m_oClasses.Size(); i++) {
            if (a_pObject->IsExactly(m_oClasses.At(i))) {
                bResult = TTRUE;
                break;
            }
        }
    }
    return bResult;
}

TFLOAT APropTrigger::UnkStripped() { return -1.0f; }
