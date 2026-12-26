#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TResource.h"
#include "toshi/TRenderInterface.h"
#include "toshi/TTextureFactory.h"
#include "toshi/TTextureResource.h"

class TTextureResource;

TDEFINE_CLASS_NORUNTIME(TTextureResource, TResource, 0x10000, 1);

TTextureResource::~TTextureResource()
{
    TTextureFactory *pFactory = (TTextureFactory *)TRenderInterface::ms_pSingleton->GetSystemResource(0x1B);
    pFactory->DeregisterTexture(this);
}

TBOOL TTextureResource::CreateEx(void *a_pData, TUINT a_uiDataSize, TUINT a_uiWidth, TUINT a_uiHeight, TUINT a_uiMipLevels, TUINT a_eFormat, TUINT a_uiMipMapFlags)
{
    return TResource::Create();
}

TBOOL TTextureResource::Lock(void *a_pLockState)
{
    return TFALSE;
}

void TTextureResource::Unlock()
{
}
