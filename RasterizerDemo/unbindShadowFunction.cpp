#include "unbindFunction.h"

void unbindRenderShadowMaping(ID3D11DeviceContext* immediateContext)
{
    ID3D11ShaderResourceView* nullsrv = nullptr; 
    ID3D11SamplerState* nullsampler = nullptr;


    immediateContext->CSSetShaderResources(6,1, &nullsrv);
    immediateContext->CSSetSamplers(1, 1, &nullsampler);
}

void unbindRtv(ID3D11DeviceContext* immediateContext)
{
    // unbind the rtv and dsv for creating a warnings 
      // 8 is the maximum amount that the hardware support
    const static int maxSimultaneousRTV = 8;
    ID3D11RenderTargetView* rtvArrays[maxSimultaneousRTV]{};
    immediateContext->OMSetRenderTargets(maxSimultaneousRTV, rtvArrays, nullptr);
}



void unbindFunction(ID3D11DeviceContext* immediateContext, std::string subject)
{
    if (subject == "shadowMapping")
    {
        unbindRenderShadowMaping(immediateContext);
    }

    if (subject == "relaseRTV")
    {
        unbindRtv(immediateContext);
    }

    
}

