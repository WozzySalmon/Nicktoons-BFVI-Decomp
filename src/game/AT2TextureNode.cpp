// A texture of a loaded library.
#include <new>
#include "toshi/TTextureNames.h"
#include "game/ATextureLibraryManager.h"
#include "toshi/TTextureResourceHAL.h"
#include "toshi/TDebug.h"
#include "toshi/TMemory.h"
#include "string.h"

void AT2TextureNode::Load(void *a_pDescription)
{
    m_pLoaded = new ATextureData();
    m_pLoaded->Create(a_pDescription);
    strcpy(m_szName, static_cast<TTextureDescription *>(a_pDescription)->m_szName);
    m_pTexture = m_pLoaded->m_pTexture;
    m_bShared = TFALSE;
}

void AT2TextureNode::Share(ATexture *a_pTexture)
{
    strcpy(m_szName, a_pTexture->m_oName.m_pBuffer);
    m_pLoaded = &a_pTexture->m_oData;
    m_pTexture = m_pLoaded->m_pTexture;
    m_bShared = TTRUE;
}

void AT2TextureNode::Unload()
{
    m_pTexture = TNULL;
    if (!m_bShared) {
        m_pLoaded->Destroy();
        delete m_pLoaded;
    }
    m_pLoaded = TNULL;
    m_szName[0] = '\0';
}

// The formats as Print names them.
enum TEXTUREFORMAT {
    FORMAT_RGB565,
    FORMAT_RGB5A3,
    FORMAT_RGBA8,
    FORMAT_CMPR,
    FORMAT_Z8,
    FORMAT_Z16,
    FORMAT_Z24X8,
    FORMAT_INDEX4,
    FORMAT_INDEX8,
    FORMAT_INDEX14X2,
    FORMAT_INTENSITY4,
    FORMAT_INTENSITY4A,
    FORMAT_INTENSITY8,
    FORMAT_INTENSITY8A
};

// Writes out what is known about the texture. The linker dropped it; only its
// texts are left.
void AT2TextureNode::Print()
{
    TDebug_FinalPrintf("Texture [%s]\n", m_szName);
    TDebug_FinalPrintf("\tSize (%d, %d)\n", m_pTexture->m_uiPaletteEntries, m_pTexture->m_iFormat);
    switch (m_pTexture->m_uiFlags) {
    case FORMAT_RGB565:
        TDebug_FinalPrintf("\tFormat: 'FORMAT_RGB565'\n");
        break;
    case FORMAT_RGB5A3:
        TDebug_FinalPrintf("\tFormat: 'FORMAT_RGB5A3'\n");
        break;
    case FORMAT_RGBA8:
        TDebug_FinalPrintf("\tFormat: 'FORMAT_RGBA8'\n");
        break;
    case FORMAT_CMPR:
        TDebug_FinalPrintf("\tFormat: 'FORMAT_CMPR'\n");
        break;
    case FORMAT_Z8:
        TDebug_FinalPrintf("\tFormat: 'FORMAT_Z8'\n");
        break;
    case FORMAT_Z16:
        TDebug_FinalPrintf("\tFormat: 'FORMAT_Z16'\n");
        break;
    case FORMAT_Z24X8:
        TDebug_FinalPrintf("\tFormat: 'FORMAT_Z24X8'\n");
        break;
    case FORMAT_INDEX4:
        TDebug_FinalPrintf("\tFormat: 'FORMAT_INDEX4'\n");
        break;
    case FORMAT_INDEX8:
        TDebug_FinalPrintf("\tFormat: 'FORMAT_INDEX8'\n");
        break;
    case FORMAT_INDEX14X2:
        TDebug_FinalPrintf("\tFormat: 'FORMAT_INDEX14X2'\n");
        break;
    case FORMAT_INTENSITY4:
        TDebug_FinalPrintf("\tFormat: 'FORMAT_INTENSITY4'\n");
        break;
    case FORMAT_INTENSITY4A:
        TDebug_FinalPrintf("\tFormat: 'FORMAT_INTENSITY4A'\n");
        break;
    case FORMAT_INTENSITY8:
        TDebug_FinalPrintf("\tFormat: 'FORMAT_INTENSITY8'\n");
        break;
    case FORMAT_INTENSITY8A:
        TDebug_FinalPrintf("\tFormat: 'FORMAT_INTENSITY8A'\n");
        break;
    default:
        TDebug_FinalPrintf("\tFormat Unknown!'\n");
        break;
    }
}
