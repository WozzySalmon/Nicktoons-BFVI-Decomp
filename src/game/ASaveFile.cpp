// Unit 0x7F0A7C28-0x7F0A8194: ASaveFile, a save file (its slots, settings and checksum).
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
#include "game/ASaveFile.h"

extern AInputManager2 *lbl_80135098 __asm__("lbl_80135098");


void SetMusicVolume(TFLOAT a_fValue) __asm__("SetMusicVolume__Ff");

void SetEffectsVolume(TFLOAT a_fValue) __asm__("SetEffectsVolume__Ff");

void SetSpeechVolume(TFLOAT a_fValue) __asm__("SetSpeechVolume__Ff");

void SetSpeakerMode(TINT a_iValue) __asm__("SetSpeakerMode__Fi");

TINT fn_800194E8() __asm__("fn_800194E8");

TBOOL ASaveSlot::IsValid()
{
    if (m_iUsed != 0)
        return m_oGame.IsValid();
    return TTRUE;
}

ASaveFile::ASaveFile()
{
    m_uiSize = 0x2474;
    m_uiBufferSize = 0x4000;
    m_pBuffer = (TUINT8 *)TMemalign(0x20, 0x4000);
    TINT iSize = 0x434;
    TUtil::MemSet(m_pBuffer, 0, m_uiBufferSize);
    m_pData = (ASaveFileData *)(m_pBuffer + 0x2040);
    TUtil::MemCopy(m_pData, "NT", 2);
    m_pData->m_iDataSize = iSize;
    ResetSettings();
}

ASaveFile::~ASaveFile()
{
    TFree(m_pBuffer);
}

void ASaveFileData::ResetSettings()
{
    m_oSettings.Reset();
}

void ASaveFile::ResetSettings()
{
    m_pData->ResetSettings();
}

void ASaveFile::ResetHeader()
{
    TUtil::MemSet(m_pData, 0, 0xC);
    TUtil::MemCopy(m_pData, "NT", 2);
    m_pData->m_iDataSize = 0x434;
    m_pData->m_iChecksum = 0;
}

void ASaveFile::UpdateChecksum()
{
    m_pData->m_iChecksum = ComputeChecksum();
}

TBOOL ASaveFile::IsValid()
{
    if (TStringManager::String8CompareNoCase(m_pData->m_szMagic, "NT", 2) != 0)
        return TFALSE;

    if (m_pData->m_iDataSize != 0x434)
        return TFALSE;

    if (m_pData->m_iChecksum != ComputeChecksum())
        return TFALSE;

    if (!m_pData->m_oSettings.IsValid())
        return TFALSE;

    for (TINT i = 0; i < 3; i++) {
        if (!m_pData->m_aoSlots[i].IsValid())
            return TFALSE;
    }

    return TTRUE;
}

// The file's checksum, worked out with the checksum field set to 0.
TINT ASaveFile::ComputeChecksum()
{
    TINT iOld = m_pData->m_iChecksum;
    m_pData->m_iChecksum = 0;
    TINT iSum = TUtil::CRC32(m_pBuffer, m_uiSize);
    m_pData->m_iChecksum = iOld;
    return iSum;
}

void ASaveFile::CopyFrom(ASaveFile *a_pSrc)
{
    TUtil::MemCopy(m_pBuffer, a_pSrc->m_pBuffer, m_uiSize);
}

void AGameSettings::Reset()
{
    m_fEffectsVolume = 1.0f;
    m_fSpeechVolume = 1.0f;
    m_fMusicVolume = 0.7f;
    if (fn_800194E8() == 0)
        m_uiSpeakerMode = 0;
    else
        m_uiSpeakerMode = 1;
    m_uiVibration = 0;
    m_uiSubtitles = 2;
    m_uiButtonConfig = 0;
    m_uiFoundCheats = 0;
}

void AGameSettings::Apply()
{
    ::SetEffectsVolume(m_fEffectsVolume);
    ::SetSpeechVolume(m_fSpeechVolume);
    ::SetMusicVolume(m_fMusicVolume);
    if (fn_800194E8() == 0)
        m_uiSpeakerMode = 0;
    else
        m_uiSpeakerMode = 1;
    ::SetSpeakerMode(GetSpeakerMode());
    TBOOL bHasManager = AVibrationManager::ms_pSingleton != TNULL;
    if (bHasManager) {
        AVibrationManager::ms_pSingleton->SetEnabled(m_uiVibration == 1);
    }
    lbl_80135098->LoadDeviceButtonConfigFromSave(m_uiButtonConfig);
    lbl_801350EC->SetFoundFlags(m_uiFoundCheats);
}

TBOOL AGameSettings::IsValid()
{
    if (m_fEffectsVolume < 0.0f || m_fEffectsVolume > 1.0f)
        return TFALSE;
    if (m_fSpeechVolume < 0.0f || m_fSpeechVolume > 1.0f)
        return TFALSE;
    if (m_fMusicVolume < 0.0f || m_fMusicVolume > 1.0f)
        return TFALSE;
    if (m_uiSpeakerMode > 1 || m_uiVibration > 1 || m_uiButtonConfig > 1)
        return TFALSE;
    if (m_uiSubtitles > 2)
        return TFALSE;
    return m_uiFoundCheats <= 0x1F;
}

void AGameSettings::SetEffectsVolume(TFLOAT a_fValue)
{
    m_fEffectsVolume = a_fValue;
}

void AGameSettings::SetSpeechVolume(TFLOAT a_fValue)
{
    m_fSpeechVolume = a_fValue;
}

void AGameSettings::SetMusicVolume(TFLOAT a_fValue)
{
    m_fMusicVolume = a_fValue;
}

void AGameSettings::SetSpeakerMode(TUINT8 a_uiValue)
{
    m_uiSpeakerMode = a_uiValue;
}

void AGameSettings::SetVibration(void *a_pValue)
{
    if (a_pValue != TNULL)
        m_uiVibration = 1;
    else
        m_uiVibration = 0;
}

void AGameSettings::SetButtonConfig(TUINT8 a_uiValue)
{
    m_uiButtonConfig = a_uiValue;
}

void AGameSettings::SetSubtitles(TUINT8 a_uiValue)
{
    m_uiSubtitles = a_uiValue;
}

void AGameSettings::SetFoundCheats(TUINT8 a_uiValue)
{
    m_uiFoundCheats = a_uiValue;
}

TUINT8 AGameSettings::GetSpeakerMode()
{
    return m_uiSpeakerMode;
}

TINT MakeMask(TINT a_iIndex)
{
    return 1 << a_iIndex;
}

TINT MakeMask(TINT a_iIndex1, TINT a_iIndex2)
{
    return (1 << a_iIndex1) | (1 << a_iIndex2);
}
