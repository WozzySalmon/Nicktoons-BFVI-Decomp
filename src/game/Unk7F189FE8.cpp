#include <new>
#include "toshi/TInputInterface.h"

typedef TNodeList<TInputDevice>::Iterator DeviceIterator;

TDEFINE_CLASS_NORUNTIME(TInputInterface, TObject, 0x10000, 1);

TInputInterface::DeviceStatusEvent::DeviceStatusEvent(TInputDevice *a_pDevice, DEVICESTATUS a_eStatus)
{
    pDevice = a_pDevice;
    eStatus = a_eStatus;
}

TInputInterface::InputEvent::InputEvent(TInputDevice *a_pDevice, TINT a_iDoodad, EVENT_TYPE a_eEventType)
{
    m_pSource = a_pDevice;
    m_iDoodad = a_iDoodad;
    m_eEventType = a_eEventType;
    m_iAxisCount = 0;
    m_bIsMagnitudeFloat = TFALSE;
    m_wszString[0] = 0;
}

TInputInterface::InputEvent::InputEvent(TInputDevice *a_pDevice, TINT a_iDoodad, EVENT_TYPE a_eEventType,
                                        TFLOAT a_fMagnitude1, TFLOAT a_fMagnitude2)
{
    m_pSource = a_pDevice;
    m_iDoodad = a_iDoodad;
    m_eEventType = a_eEventType;
    m_Magnitude.Floats[0] = a_fMagnitude1;
    m_Magnitude.Floats[1] = a_fMagnitude2;
    m_iAxisCount = 2;
    m_bIsMagnitudeFloat = TTRUE;
    m_wszString[0] = 0;
}

TInputInterface::TInputInterface()
    : m_bIsExclusiveMode(TFALSE), m_InputEventEmitter(this), m_DeviceStatusEmitter(this)
{
}

TBOOL TInputInterface::AcquireAll()
{
    TBOOL bResult = TTRUE;
    for (DeviceIterator it = m_DeviceList.Begin(), end = m_DeviceList.End(); it != end; it++)
        bResult = (bResult != TFALSE) & (it->Acquire() != TFALSE);
    return bResult;
}

TBOOL TInputInterface::UnacquireAll()
{
    TBOOL bResult = TTRUE;
    for (DeviceIterator it = m_DeviceList.Begin(), end = m_DeviceList.End(); it != end; it++)
        bResult = (bResult != TFALSE) & (it->Unacquire() != TFALSE);
    return bResult;
}

void TInputInterface::StopAllRepeats()
{
    for (DeviceIterator it = m_DeviceList.Begin(), end = m_DeviceList.End(); it != end; it++)
        it->StopAllRepeats();
}

void TInputInterface::SetExclusiveMode(TBOOL a_bIsExclusive)
{
    m_bIsExclusiveMode = a_bIsExclusive;
}

TBOOL TInputInterface::GetExclusiveMode() const
{
    return m_bIsExclusiveMode;
}

void TInputInterface::AddDevice(TInputDevice *a_pDevice)
{
    if (a_pDevice != TNULL) {
        m_DeviceList.InsertTail(a_pDevice);
        a_pDevice->SetInputInterface(this);
    }
}
