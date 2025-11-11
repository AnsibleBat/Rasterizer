#include "RenderlightCalulation.h"

void LightPass(ID3D11DeviceContext* immediateContext, ID3D11DepthStencilView* dsView, std::vector<TextureSrvRtv*> gbuffer,
    ShaderD3D11* cshader, ID3D11UnorderedAccessView* backBufferUAV, SpotLightCollectionD3D11* LightSource, CameraD3D11* Cam,
    TextureSrvRtv* rtvBackBUffer, ShaderD3D11* pshader, D3D11_VIEWPORT& viewport, ConstantBufferD3D11* CameraPosition)
{
    //ID3D11ShaderResourceView* lightSourceStructuredBuffer = LightSource->GetLightBufferSRV();
    //ID3D11Buffer* cameraPosition = CameraPosition->GetBuffer();

    ComPtr<ID3D11ShaderResourceView> lightSourceStructuredBuffer = LightSource->GetLightBufferSRV();
    ComPtr<ID3D11Buffer> cameraPosition = CameraPosition->GetBuffer();

    //std::vector<ID3D11ShaderResourceView*> lightPassSRV;
    std::vector<ComPtr<ID3D11ShaderResourceView>> lightPassSRV;
    for (int x = 0; x < gbuffer.size(); x++)
    {
        lightPassSRV.push_back(gbuffer[x]->GetSRV());       
    }

    cshader->BindShader(immediateContext, ShaderType::COMPUTE_SHADER);
    // unbinda shader. is means the shader is not in use


    immediateContext->OMSetRenderTargets(0, nullptr, nullptr);
    //UAV is used for handle compute shader. read and write to it
    //src and rtv need be set to nullptr for uav be working or not it going get warnings.
    //before using it. The reason the compute shader will complain and saying the something is bound to it. 
    immediateContext->CSSetUnorderedAccessViews(0, 1, &backBufferUAV, nullptr);


    immediateContext->CSSetShaderResources(0, lightPassSRV.size(), reinterpret_cast<ID3D11ShaderResourceView* const*>(lightPassSRV.data()));
    immediateContext->CSSetShaderResources(5, 1, lightSourceStructuredBuffer.GetAddressOf());
    immediateContext->CSSetConstantBuffers(0, 1, cameraPosition.GetAddressOf());


    // size of the screen devided with the thread
    // 1024 / 8 = 128,
    // 576 / 8 = 72
    immediateContext->Dispatch(128, 72, 1);

    //std::vector<ID3D11RenderTargetView*> def_renNullptr(5, nullptr);
    //immediateContext->OMSetRenderTargets(def_renNullptr.size(), def_renNullptr.data(), dsView);

    std::vector<ID3D11ShaderResourceView*> def_shaNullptr(5, nullptr);
    immediateContext->CSSetShaderResources(0, def_shaNullptr.size(), def_shaNullptr.data());

    //ID3D11ShaderResourceView* unbindSrvLight = nullptr;
    //immediateContext->CSSetShaderResources(0, 1, &unbindSrvLight);

    ID3D11UnorderedAccessView* UAVnullptr = nullptr;
    immediateContext->CSSetUnorderedAccessViews(0, 1, &UAVnullptr, nullptr);
}

void renderLightCalulation(ID3D11DeviceContext* immediateContext,
    ID3D11DepthStencilView* dsView, D3D11_VIEWPORT& viewport, ShaderD3D11* pshader,
    ShaderD3D11* cshader, ID3D11UnorderedAccessView* backBufferUAV,ConstantBufferD3D11* ConstantBuffer,
    CameraD3D11* Cam, std::vector<TextureSrvRtv*> gbuffer,SpotLightCollectionD3D11* LightSource,
    ID3D11Device* device,ConstantBufferD3D11* CameraPosition,TextureSrvRtv* rtvBackBUffer)
{
    ComPtr<ID3DUserDefinedAnnotation> renderdocTracker;
    immediateContext->QueryInterface(__uuidof(ID3DUserDefinedAnnotation), (void**)renderdocTracker.GetAddressOf());

    renderdocTracker->BeginEvent(L"second pass for deferend rendering");
    LightPass(immediateContext, dsView, gbuffer, cshader, backBufferUAV,
        LightSource, Cam, rtvBackBUffer, pshader, viewport,
        CameraPosition);
    renderdocTracker->EndEvent();
}
