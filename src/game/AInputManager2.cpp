// The input manager.
#include <new>
#include "game/AInputManager2.h"
#include "game/AApplication.h"
#include "game/ASaveFile.h"
#include "toshi/TResetMonitor.h"
#include "toshi/TInputGCDeviceController.h"
#include "toshi/TInputInterface.h"
#include "toshi/TKernelInterface.h"
#include "toshi/TThread.h"
#include "toshi/TUtil.h"

typedef AInputMap::ActionMap ActionMap;
typedef AInputMap::Buttons Buttons;


TINT g_iUnusedInputManager = 0; // nothing uses it
AInputManager2 *AInputManager2::ms_pSingleton = TNULL;

template <> AInputDeviceList::Iterator AInputDeviceList::End();
template <> AInputDeviceList::Iterator AInputDeviceList::Begin();
template <> AInputDeviceList::Iterator AInputDeviceList::Find(const AInputDeviceHandle &a_rItem);
template <> void AInputDeviceList::PushBack(const AInputDeviceHandle &a_rItem);
template <> AInputDeviceList::Iterator AInputDeviceList::Erase(const Iterator &a_rIterator);
template <> void AInputDeviceList::Clear();
template <> ActionMap::Iterator ActionMap::End();
template <> Buttons::Iterator Buttons::Begin();
template <> Buttons::Iterator Buttons::End();

AInputDeviceHandle g_oNoController;

AInputManager2::AInputManager2() : m_iContext(MODE_None), m_oActiveDevice(), m_pLastController(TNULL), m_iVibration(0)
{
    TUtil::MemClear(m_aControllers, sizeof(m_aControllers[0]));

    TKernelInterface::GetSingleton()->LoadInterface(TString8("TInputGCInterface"));
    const TClass *pClass = TClass::Find("TInputGCInterface", TNULL);
    TObject *pInterface = pClass->CreateObject();
    if (pInterface)
        pInterface->IsA(&TInputInterface::ms_oClass);
    TInputInterface::GetSingleton()->Initialise();

    // The pads need a second before they are found.
    for (TINT i = 0; i < 5; i++) {
        Update(0.1f);
        TThread::Sleep(200);
        TResetMonitor::GetSingleton()->ExitOnReset(1);
    }
    Update(0.1f);
    GetNumPads();
}

AInputManager2::~AInputManager2()
{
    delete TInputInterface::GetSingleton();
}

void AInputManager2::Update(TFLOAT a_fDeltaTime)
{
    TInputInterface::GetSingleton()->AcquireAll();
    TInputInterface::GetSingleton()->ProcessEvents(a_fDeltaTime);
    UpdateControllers();
}

void AInputManager2::AddInGameController(const AInputDeviceHandle &a_rcController)
{
    if (m_oInGameControllers.End() == m_oInGameControllers.Find(a_rcController))
        m_oInGameControllers.PushBack(a_rcController);
}

void AInputManager2::RemoveInGameController(const AInputDeviceHandle &a_rcController)
{
    AInputDeviceList::Iterator it = m_oInGameControllers.Find(a_rcController);
    if (m_oInGameControllers.End() != it)
        m_oInGameControllers.Erase(AInputDeviceList::Iterator(it));
}

void AInputManager2::RemoveAllInGameControllers()
{
    m_oInGameControllers.Clear();
}

// The name of a controller, for messages.
TSTRIPPED const TCHAR *GetControllerName(TINT a_iController)
{
    switch (a_iController) {
    case 0:
        return "Input Device 1";
    case 1:
        return "Input Device 2";
    default:
        return "Invalid Device Name";
    }
}

TINT AInputManager2::GetNumPads()
{
    TInputInterface *pInterface = TInputInterface::GetSingleton();
    const TClass *pClass = &TInputGCDeviceController::ms_oClass;
    if (pClass == TNULL)
        return 1;

    TINT iDevice = 0;
    TINT iCount = 0;
    TInputDevice *pDevice;
    while ((pDevice = pInterface->GetDeviceByIndex(pClass, iDevice++)) != TNULL) {
        if (pDevice->IsEnabled())
            iCount++;
    }
    return iCount;
}

TINT AInputManager2::GetConnectedDeviceCount()
{
    TINT iCount = 0;
    for (TINT i = 0; i < NUM_CONTROLLERS; i++) {
        if (m_aControllers[i].IsUsed() == TTRUE)
            iCount++;
    }
    return iCount;
}

TBOOL AInputManager2::GetButtonDown(TINT a_iAction, ActionMap *a_pActions, void *a_pController)
{
    ActionMap::Iterator it = a_pActions->Find(a_iAction);
    if (it != a_pActions->End()) {
        Buttons oButtons = it->GetSecond();
        Buttons::Iterator itButton = oButtons.Begin();
        Buttons::Iterator itEnd = oButtons.End();
        for (; itButton != itEnd; ++itButton) {
            if (((TInputDevice *)a_pController)->IsDown(itButton.Value()) == TTRUE) {
                m_pLastController = a_pController;
                return TTRUE;
            }
        }
    }
    return TFALSE;
}

void AInputManager2::SetContext(TINT a_iContext)
{
    m_iContext = a_iContext;
}

TBOOL AInputManager2::CheckIfValidDevice(const AInputDeviceHandle *a_pController)
{
    TBOOL bOnlyOne = m_oActiveDevice.GetPointer() != TNULL;
    if (!bOnlyOne)
        return TTRUE;
    return a_pController->GetPointer() == m_oActiveDevice.GetPointer();
}

void AInputManager2::LoadDeviceButtonConfigFromSave(TINT a_iValue)
{
    SetDeviceButtonConfig(a_iValue ? TTRUE : TFALSE);
}

void AInputManager2::SetDeviceButtonConfig(TINT a_iValue)
{
    g_oTheApp.m_pSaveFile->m_pData->m_oSettings.SetButtonConfig(a_iValue);
    m_iVibration = a_iValue;
    for (TINT i = 0; i < NUM_CONTROLLERS; i++)
        m_aiVibration[i] = a_iValue;
}

void AInputManager2::SetPerDeviceButtonConfig(TINT a_iIndex, TINT a_iValue)
{
    m_aiVibration[a_iIndex] = a_iValue;
}

TINT AInputManager2::GetPerDeviceButtonConfig(TINT a_iIndex)
{
    return m_aiVibration[a_iIndex];
}

void AInputManager2::ResetPerDeviceButtonConfig()
{
    for (TINT i = 0; i < NUM_CONTROLLERS; i++)
        m_aiVibration[i] = m_iVibration;
}

AInputDeviceHandle *AInputManager2::GetDeviceHandle(void *a_pDevice)
{
    AInputDeviceHandle *pController = m_aControllers;
    for (TINT i = 0; i < NUM_CONTROLLERS; i++, pController++) {
        if (a_pDevice == pController->GetPointer())
            return pController;
    }
    return TNULL;
}

AInputDeviceHandle *AInputManager2::GetDeviceHandle(TINT a_iIndex)
{
    return &m_aControllers[a_iIndex];
}

template <> AInputDeviceList::Iterator AInputDeviceList::End()
{
    return Iterator(m_iNumElements, this);
}

template <> AInputDeviceList::Iterator AInputDeviceList::Begin()
{
    return Iterator(0, this);
}

template <> AInputDeviceList::Iterator AInputDeviceList::Find(const AInputDeviceHandle &a_rItem)
{
    Iterator it;
    for (it = Begin(); it != End(); ++it) {
        if (it.Value() == a_rItem)
            return it;
    }
    return End();
}

template <> void AInputDeviceList::PushBack(const AInputDeviceHandle &a_rItem)
{
    m_aItems[m_iNumElements] = a_rItem;
    m_iNumElements++;
}

template <> AInputDeviceList::Iterator AInputDeviceList::Erase(const Iterator &a_rIterator)
{
    for (TINT i = a_rIterator.m_iIndex; i < m_iNumElements - 1; i++)
        m_aItems[i] = m_aItems[i + 1];

    m_aItems[m_iNumElements - 1] = AInputDeviceHandle();
    m_iNumElements--;
    return Iterator(a_rIterator.m_iIndex, this);
}

template <> void AInputDeviceList::Clear()
{
    for (TINT i = 0; i < m_iNumElements; i++)
        m_aItems[i] = AInputDeviceHandle();

    m_iNumElements = 0;
}
