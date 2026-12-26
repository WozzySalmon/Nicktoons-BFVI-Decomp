#ifndef TOSHI_TRENDERGCINTERFACE_H
#define TOSHI_TRENDERGCINTERFACE_H

#include "toshi/TDList.h"
#include "toshi/TRenderInterface.h"

class TOrderTable;
class TTextureFactoryHAL;

// The GameCube renderer. Code in toshi/TRenderGCInterface.cpp.
class TRenderGCInterface : public TRenderInterface {
    TDECLARE_CLASS();

public:
    static TRenderGCInterface *GetSingleton() TSTRIPPED;

    TRenderGCInterface();
    virtual ~TRenderGCInterface();

    virtual TINT CreateDisplay(const DisplayParams *a_pParams);
    virtual TINT DestroyDisplay();
    virtual TINT Update(TFLOAT a_fDeltaTime);
    virtual TINT BeginScene();
    virtual TINT EndScene();
    virtual TRenderAdapter::Mode::Device *GetCurrentDevice();
    virtual DisplayParams *GetCurrentDisplayParams();
    virtual TINT Create();
    virtual TINT Destroy();
    virtual TRenderContext *CreateRenderContext();
    virtual TRenderCapture *CreateCapture();
    virtual void DestroyCapture(TRenderCapture *a_pCapture);
    virtual void ConnectDefaultViewportHandlers(void *a_pViewport);
    virtual TModel *CreateModel(const TCHAR *a_szName, TINT a_iLoadImmediately);
    virtual TModel *CreateModel2(void *a_pTTMD, TINT a_iLoadImmediately);
    virtual TModel *CreateModelTRB(const TCHAR *a_szName, TINT a_iLoadImmediately);
    virtual void CreateDebugText();
    virtual void DestroyDebugText();
    // OpenToshi's WaitForEndOfRender, from its callers.
    void WaitForEndOfRender();
    void FlushOrderTables();

    DisplayParams m_oDisplayParams; // 0x690
    TTextureFactoryHAL *m_pTextureFactory;      // 0x6A4
    TPriList<TOrderTable> m_oOrderTables; // 0x6A8
};

inline TRenderGCInterface *TRenderGCInterface::GetSingleton()
{
    return static_cast<TRenderGCInterface *>(ms_pSingleton);
}

#endif
