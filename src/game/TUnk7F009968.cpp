// The buttons of one input device that somebody watches.
#include <new>
#include "game/TUnk7F009968.h"
#include "game/PoolBlocks.h"
#include "toshi/TInputDeviceKeyboard.h"
#include "toshi/TMemory.h"
#include "toshi/TUtil.h"

TUnk7F009968::TUnk7F009968()
{
    m_pEntries = TNULL;
    m_iCount = 0;
    m_iCapacity = 0;
    m_pDevice = TNULL;
}

TUnk7F009968::TUnk7F009968(TINT a_iCapacity, TInputDevice *a_pDevice)
{
    m_iCount = 0;
    m_iCapacity = a_iCapacity;
    m_pDevice = a_pDevice;
    m_pEntries = (Entry *)TMalloc(sizeof(Entry) * a_iCapacity, g_apPoolBlocks[0], TNULL, -1);
    TUtil::MemSet(m_pEntries, 0, sizeof(Entry) * a_iCapacity);
}

TUnk7F009968::~TUnk7F009968()
{
    TFree(m_pEntries);
}

void TUnk7F009968::Create(TINT a_iCapacity, TInputDevice *a_pDevice)
{
    m_iCapacity = a_iCapacity;
    m_pDevice = a_pDevice;
    m_pEntries = (Entry *)TMalloc(sizeof(Entry) * a_iCapacity, g_apPoolBlocks[0], TNULL, -1);
    TUtil::MemSet(m_pEntries, 0, sizeof(Entry) * a_iCapacity);
}

void TUnk7F009968::AddButton(TINT a_iDoodad)
{
    m_pEntries[m_iCount++].m_iDoodad = a_iDoodad;
}

void TUnk7F009968::Update()
{
    if (m_pDevice == TNULL)
        return;
    if (m_pDevice->IsA(&TInputDeviceKeyboard::ms_oClass) == TTRUE && !m_pDevice->IsEnabled())
        return;

    for (TINT i = 0; i < m_iCount; i++) {
        switch (m_pEntries[i].m_iState) {
        case STATE_Up:
            if (m_pDevice->IsDown(m_pEntries[i].m_iDoodad))
                m_pEntries[i].m_iState = STATE_Pressed;
            break;
        case STATE_Pressed:
            if (m_pDevice->IsDown(m_pEntries[i].m_iDoodad))
                m_pEntries[i].m_iState = STATE_Held;
            else
                m_pEntries[i].m_iState = STATE_Released;
            break;
        case STATE_Held:
            if (!m_pDevice->IsDown(m_pEntries[i].m_iDoodad))
                m_pEntries[i].m_iState = STATE_Released;
            break;
        case STATE_Released:
            m_pEntries[i].m_iState = STATE_Up;
            break;
        }
    }
}

TBOOL TUnk7F009968::IsButtonPressed(TINT a_iDoodad)
{
    for (TINT i = 0; i < m_iCount; i++) {
        if (m_pEntries[i].m_iDoodad == a_iDoodad)
            return m_pEntries[i].m_iState == STATE_Pressed;
    }
    return TFALSE;
}

TBOOL TUnk7F009968::IsButtonHeld(TINT a_iDoodad)
{
    for (TINT i = 0; i < m_iCount; i++) {
        if (m_pEntries[i].m_iDoodad == a_iDoodad)
            return m_pEntries[i].m_iState == STATE_Held;
    }
    return TFALSE;
}

TBOOL TUnk7F009968::IsButtonReleased(TINT a_iDoodad)
{
    for (TINT i = 0; i < m_iCount; i++) {
        if (m_pEntries[i].m_iDoodad == a_iDoodad)
            return m_pEntries[i].m_iState == STATE_Released;
    }
    return TFALSE;
}
