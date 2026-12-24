// Unit 0x7F0A7C28-0x7F0A8194: TUnk7F0A7C60, a save file (its slots, settings and checksum).
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "toshi/TStringManager.h"
#include "toshi/TUtil.h"
#include "toshi/TVector2.h"
#include "toshi/TVector4.h"
#include "game/ACheatManager.h"
#include "game/AVibrationManager.h"
#include "game/SaveLoad.h"
#include "game/AInputManager2.h"
#include "toshi/TVector4.h"
#include "game/TUnk7F0A7C60.h"

extern AInputManager2 *lbl_80135098 __asm__("lbl_80135098");


void SetMusicVolume(TFLOAT a_fValue) __asm__("SetMusicVolume__Ff");

void SetEffectsVolume(TFLOAT a_fValue) __asm__("SetEffectsVolume__Ff");

void SetSpeechVolume(TFLOAT a_fValue) __asm__("SetSpeechVolume__Ff");

void SetSpeakerMode(TINT a_iValue) __asm__("SetSpeakerMode__Fi");

TINT fn_800194E8() __asm__("fn_800194E8");

TBOOL TUnk7F0A7C28Record::IsValid()
{
    if (m_iUnk0 != 0)
        return m_oUnk4.IsValid();
    return TTRUE;
}

TUnk7F0A7C60::TUnk7F0A7C60()
{
    m_uiUnk0 = 0x2474;
    m_uiUnk4 = 0x4000;
    m_pUnk8 = (TUINT8 *)TMemalign(0x20, 0x4000);
    TINT iSize = 0x434;
    TUtil::MemSet(m_pUnk8, 0, m_uiUnk4);
    m_pUnkC = (TUnk7F0A7D38 *)(m_pUnk8 + 0x2040);
    TUtil::MemCopy(m_pUnkC, "NT", 2);
    m_pUnkC->m_iUnk4 = iSize;
    ResetSettings();
}

TUnk7F0A7C60::~TUnk7F0A7C60()
{
    TFree(m_pUnk8);
}

void TUnk7F0A7D38::ResetSettings()
{
    m_oUnk420.Reset();
}

void TUnk7F0A7C60::ResetSettings()
{
    m_pUnkC->ResetSettings();
}

void TUnk7F0A7C60::ResetHeader()
{
    TUtil::MemSet(m_pUnkC, 0, 0xC);
    TUtil::MemCopy(m_pUnkC, "NT", 2);
    m_pUnkC->m_iUnk4 = 0x434;
    m_pUnkC->m_iUnk8 = 0;
}

void TUnk7F0A7C60::UpdateChecksum()
{
    m_pUnkC->m_iUnk8 = ComputeChecksum();
}

TBOOL TUnk7F0A7C60::IsValid()
{
    if (TStringManager::String8CompareNoCase(m_pUnkC->m_szMagic, "NT", 2) != 0)
        return TFALSE;

    if (m_pUnkC->m_iUnk4 != 0x434)
        return TFALSE;

    if (m_pUnkC->m_iUnk8 != ComputeChecksum())
        return TFALSE;

    if (!m_pUnkC->m_oUnk420.IsValid())
        return TFALSE;

    for (TINT i = 0; i < 3; i++) {
        if (!m_pUnkC->m_aoUnkC[i].IsValid())
            return TFALSE;
    }

    return TTRUE;
}

// The file's checksum, worked out with the checksum field set to 0.
TINT TUnk7F0A7C60::ComputeChecksum()
{
    TINT iOld = m_pUnkC->m_iUnk8;
    m_pUnkC->m_iUnk8 = 0;
    TINT iSum = TUtil::CRC32(m_pUnk8, m_uiUnk0);
    m_pUnkC->m_iUnk8 = iOld;
    return iSum;
}

void TUnk7F0A7C60::CopyFrom(TUnk7F0A7C60 *a_pSrc)
{
    TUtil::MemCopy(m_pUnk8, a_pSrc->m_pUnk8, m_uiUnk0);
}

void TUnk7F0A7F4C::Reset()
{
    m_fUnk0 = 1.0f;
    m_fUnk4 = 1.0f;
    m_fUnk8 = 0.7f;
    if (fn_800194E8() == 0)
        m_uiUnkC = 0;
    else
        m_uiUnkC = 1;
    m_uiUnkD = 0;
    m_uiUnkF = 2;
    m_uiUnkE = 0;
    m_uiUnk10 = 0;
}

void TUnk7F0A7F4C::Apply()
{
    ::SetEffectsVolume(m_fUnk0);
    ::SetSpeechVolume(m_fUnk4);
    ::SetMusicVolume(m_fUnk8);
    if (fn_800194E8() == 0)
        m_uiUnkC = 0;
    else
        m_uiUnkC = 1;
    ::SetSpeakerMode(GetSpeakerMode());
    TBOOL bHasManager = AVibrationManager::ms_pSingleton != TNULL;
    if (bHasManager) {
        AVibrationManager::ms_pSingleton->SetEnabled(m_uiUnkD == 1);
    }
    lbl_80135098->LoadDeviceButtonConfigFromSave(m_uiUnkE);
    lbl_801350EC->SetFoundFlags(m_uiUnk10);
}

TBOOL TUnk7F0A7F4C::IsValid()
{
    if (m_fUnk0 < 0.0f || m_fUnk0 > 1.0f)
        return TFALSE;
    if (m_fUnk4 < 0.0f || m_fUnk4 > 1.0f)
        return TFALSE;
    if (m_fUnk8 < 0.0f || m_fUnk8 > 1.0f)
        return TFALSE;
    if (m_uiUnkC > 1 || m_uiUnkD > 1 || m_uiUnkE > 1)
        return TFALSE;
    if (m_uiUnkF > 2)
        return TFALSE;
    return m_uiUnk10 <= 0x1F;
}

void TUnk7F0A7F4C::SetEffectsVolume(TFLOAT a_fValue)
{
    m_fUnk0 = a_fValue;
}

void TUnk7F0A7F4C::SetSpeechVolume(TFLOAT a_fValue)
{
    m_fUnk4 = a_fValue;
}

void TUnk7F0A7F4C::SetMusicVolume(TFLOAT a_fValue)
{
    m_fUnk8 = a_fValue;
}

void TUnk7F0A7F4C::SetSpeakerMode(TUINT8 a_uiValue)
{
    m_uiUnkC = a_uiValue;
}

void TUnk7F0A7F4C::SetVibration(void *a_pValue)
{
    if (a_pValue != TNULL)
        m_uiUnkD = 1;
    else
        m_uiUnkD = 0;
}

void TUnk7F0A7F4C::SetButtonConfig(TUINT8 a_uiValue)
{
    m_uiUnkE = a_uiValue;
}

void TUnk7F0A7F4C::SetSubtitles(TUINT8 a_uiValue)
{
    m_uiUnkF = a_uiValue;
}

void TUnk7F0A7F4C::SetFoundCheats(TUINT8 a_uiValue)
{
    m_uiUnk10 = a_uiValue;
}

TUINT8 TUnk7F0A7F4C::GetSpeakerMode()
{
    return m_uiUnkC;
}

TINT MakeMask(TINT a_iIndex)
{
    return 1 << a_iIndex;
}

TINT MakeMask(TINT a_iIndex1, TINT a_iIndex2)
{
    return (1 << a_iIndex1) | (1 << a_iIndex2);
}
