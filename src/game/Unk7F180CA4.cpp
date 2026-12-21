#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TResource.h"

class TTextureResource;

class TTextureFactory {
public:
    void DeregisterTexture(TTextureResource *a_pTexture) __asm__("DeregisterTexture__15TTextureFactoryP16TTextureResource");
};

class TRenderInterface {
public:
    TResource *GetSystemResource(TINT a_eResource) __asm__("fn_7F17F1C0");
    static TRenderInterface *ms_pSingleton __asm__("lbl_80136944");
};

class TTextureResource : public TResource {
    TDECLARE_CLASS();

public:
    virtual ~TTextureResource();
    virtual TUINT GetWidth() = 0;
    virtual TUINT GetHeight() = 0;
    virtual TBOOL Lock(void *a_pLockState);
    virtual void Unlock();
    virtual void CreateFromT2Texture(void *a_pTexture) = 0;
    virtual TBOOL Create(const TCHAR *a_szFileName, TUINT a_eTextureFlags) = 0;
    virtual TBOOL CreateEx(void *a_pData, TUINT a_uiDataSize, TUINT a_uiWidth, TUINT a_uiHeight, TUINT a_uiMipLevels, TUINT a_eFormat, TUINT a_uiMipMapFlags);
    virtual TBOOL Create(void *a_pData, TUINT a_uiDataSize, TUINT a_eTextureFlags, TUINT a_uiWidth, TUINT a_uiHeight) = 0;

    TUINT32 m_eAddressing;
    TUINT32 m_eTextureFlags;
    void *m_pNameEntry;
};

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
