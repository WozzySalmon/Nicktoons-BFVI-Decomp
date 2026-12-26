#ifndef TOSHI_TRENDERADAPTER_H
#define TOSHI_TRENDERADAPTER_H

#pragma interface

#include "toshi/TNodeList.h"

class TString8;

// A graphics card, its display modes and each mode's devices, as in
// OpenBarnyard: abstract classes for the PC's renderer. The GameCube one makes
// none of them. Code in toshi/TRenderAdapter.cpp.
class TRenderAdapter : public TNodeList<TRenderAdapter>::TNode {
public:
    class Mode : public TNodeList<Mode>::TNode {
    public:
        class Device;

        virtual ~Mode() {}
        virtual TRenderAdapter *GetAdapter() const = 0;
        virtual TUINT32 GetModeIndex() const = 0;
        virtual TUINT32 GetWidth() const = 0;
        virtual TUINT32 GetHeight() const = 0;
        virtual TBOOL Is32Bit() const = 0;
        virtual TBOOL Is16Bit() const = 0;
        virtual TUINT32 GetRefreshRate() const = 0;
        virtual Device *GetDevice(TUINT32 a_uiDevice) = 0;

        class Device : public TNodeList<Device>::TNode {
        public:
            virtual ~Device() {}
            virtual Mode *GetMode() const = 0;
            virtual TUINT32 GetDeviceIndex() const = 0;
            virtual const TCHAR *GetTypeString() const = 0;
            virtual TBOOL IsSoftware() const = 0;
            virtual TBOOL CanRenderWindowed() const = 0;
            virtual TBOOL SupportsHardwareTransfomations() const = 0;
            virtual TBOOL IsDepthStencilFormatSupported(TUINT32 a_uiIndex) const = 0;
        };
    };

    virtual ~TRenderAdapter() {}
    virtual TUINT32 GetAdapterIndex() const = 0;
    virtual const TString8 &GetDriver() const = 0;
    virtual const TString8 &GetDriverDescription() const = 0;
    virtual TUINT16 GetProductID() const = 0;
    virtual TUINT16 GetVersion() const = 0;
    virtual TUINT16 GetSubVersion() const = 0;
    virtual TUINT16 GetBuild() const = 0;
    virtual const void *GetDeviceIdentifier() const = 0;
    virtual TUINT32 GetNumSupportedDevices() const = 0;

    TNodeList<Mode> m_Modes; // 0xC
};

#endif
