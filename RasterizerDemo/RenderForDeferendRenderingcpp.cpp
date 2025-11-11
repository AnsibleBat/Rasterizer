#include "RenderDeferendRendering.h"

void GbufferPass(ID3D11DeviceContext* immediateContext, TextureSrvRtv* rtvBackBUffer,
	ID3D11DepthStencilView* dsView, D3D11_VIEWPORT& viewport, ShaderD3D11* vshader,
	ShaderD3D11* pshader, InputLayoutD3D11* InputLayout, SamplerD3D11* samplerState,
	ID3D11UnorderedAccessView* backBufferUAV, ConstantBufferD3D11* ConstantBuffer,
	CameraD3D11* cam, std::vector<MeshD3D11*>& mesh, std::vector<TextureSrvRtv*> gbuffer,
	TextureSrvRtv* LoadPicture, std::vector<std::vector<objl::Mesh>> writingMesh,
    ID3D11Device* device, objObject* materialLoading,
    objObject* CreatingObj, ConstantBufferD3D11* gBuffertestChanger, UINT index, 
    ConstantBufferD3D11* constantbufferSecondCamera, CameraD3D11* secondCam)
{
    float clearColour[4] = { 0, 0, 0, 0 };

    // G-buffer RTVs med ComPtr
    std::vector<ComPtr<ID3D11RenderTargetView>> gbufferVectorRTV;
    for (size_t x = 0; x < gbuffer.size(); x++)
    {
        ComPtr<ID3D11RenderTargetView> rtv = gbuffer[x]->GetRTV();
        gbufferVectorRTV.push_back(rtv);
        immediateContext->ClearRenderTargetView(gbufferVectorRTV[x].Get(), clearColour);
    }

    std::pair<MeshD3D11*, int> frustumPair;

    immediateContext->ClearRenderTargetView(rtvBackBUffer->GetRTV(), clearColour);
    immediateContext->ClearDepthStencilView(dsView, D3D11_CLEAR_DEPTH | D3D11_CLEAR_STENCIL, 1, 0);

    ComPtr<ID3D11Buffer> constBuffer = ConstantBuffer->GetBuffer();
    ComPtr<ID3D11Buffer> testGbuffer = gBuffertestChanger->GetBuffer();
    ComPtr<ID3D11Buffer> secondCamBuffer = constantbufferSecondCamera->GetBuffer();


    std::vector<ComPtr<ID3D11Buffer>> gMaterial;
    ComPtr<ID3D11SamplerState> sampler = samplerState->GetSamplerState();
    ComPtr<ID3D11ShaderResourceView> shaderResourceView = LoadPicture->GetSRV();
    ComPtr<ID3D11ShaderResourceView> ambientLoadPicture;
    ComPtr<ID3D11ShaderResourceView> specularLoadPicture;
    ComPtr<ID3D11ShaderResourceView> diffuseLoadPicture;

    pshader->BindShader(immediateContext, ShaderType::PIXEL_SHADER);
    ID3D11Buffer* testGbufferPtr = testGbuffer.Get();
    immediateContext->PSSetConstantBuffers(1, 1, &testGbufferPtr);

    ComPtr<ID3D11RenderTargetView> newRtv = rtvBackBUffer->GetRTV();
    ID3D11RenderTargetView* newRtvPtr = newRtv.Get();

    immediateContext->IASetInputLayout(InputLayout->GetInputLayout());
    immediateContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    immediateContext->RSSetViewports(1, &viewport);
    immediateContext->OMSetRenderTargets(1, &newRtvPtr, dsView);
    immediateContext->OMSetRenderTargets((UINT)gbufferVectorRTV.size(), reinterpret_cast<ID3D11RenderTargetView* const*>(gbufferVectorRTV.data()), dsView);

    vshader->BindShader(immediateContext, ShaderType::VERTEX_SHADER);

    ID3D11ShaderResourceView* srvPtr = shaderResourceView.Get();
    immediateContext->PSSetShaderResources(0, 1, &srvPtr);
    ID3D11SamplerState* samplerPtr = sampler.Get();
    immediateContext->PSSetSamplers(0, 1, &samplerPtr);


    for (int x = 0; x < writingMesh.size(); x++)
    {
        gMaterial.push_back(CreatingObj->constantMaterial[x].GetBuffer());
        ID3D11Buffer* materialPtr = gMaterial.back().Get();
        immediateContext->PSSetConstantBuffers(0, 1, &materialPtr);

        for (int z = 0; z < writingMesh[x].size(); z++)
        {
            ambientLoadPicture = mesh[x]->GetAmbientSRV(z);
            specularLoadPicture = mesh[x]->GetSpecularSRV(z);
            diffuseLoadPicture = mesh[x]->GetDiffuseSRV(z);

            ID3D11ShaderResourceView* ambPtr = ambientLoadPicture.Get();
            ID3D11ShaderResourceView* specPtr = specularLoadPicture.Get();
            ID3D11ShaderResourceView* diffPtr = diffuseLoadPicture.Get();

            immediateContext->PSSetShaderResources(1, 1, &ambPtr);
            immediateContext->PSSetShaderResources(2, 1, &specPtr);
            immediateContext->PSSetShaderResources(3, 1, &diffPtr);
                
            frustumPair = std::make_pair(mesh[x], z);
            frustumPair.first->BindMeshBuffers(immediateContext);

            ConstantBufferOBJ(device, ConstantBuffer, immediateContext, cam, mesh[x]->GetSubMesh(z).Translation,
                mesh[x]->GetSubMesh(z).scale);
            immediateContext->VSSetConstantBuffers(0, 1, constBuffer.GetAddressOf());

            //UpdateSecondCamera(device, immediateContext, secondCam, constantbufferSecondCamera,
            //    mesh[x]->GetSubMesh(z).Translation);
            //immediateContext->VSSetConstantBuffers(1, 1, secondCamBuffer.GetAddressOf());


            frustumPair.first->PerformSubMeshDrawCall(immediateContext, frustumPair.second);
        }
    }

    // Avregistrera SRVs
    ID3D11ShaderResourceView* shaderResourceViewNull = nullptr;
    immediateContext->PSSetShaderResources(0, 1, &shaderResourceViewNull);

    std::vector<ID3D11RenderTargetView*> def_renNullptr(5, nullptr);
    immediateContext->OMSetRenderTargets((UINT)def_renNullptr.size(), def_renNullptr.data(), dsView);
}

void deferendRenderingRender(ID3D11DeviceContext* immediateContext, TextureSrvRtv* rtvBackBUffer,
    ID3D11DepthStencilView* dsView, D3D11_VIEWPORT& viewport, ShaderD3D11* vshader, ShaderD3D11* pshader,
    InputLayoutD3D11* InputLayout, SamplerD3D11* samplerState, ID3D11UnorderedAccessView* backBufferUAV,
    ConstantBufferD3D11* ConstantBuffer, CameraD3D11* Cam, std::vector<MeshD3D11*>& mesh, 
    std::vector<TextureSrvRtv*> gbuffer, TextureSrvRtv* LoadPicture,
	std::vector<std::vector<objl::Mesh>>& overPassingMesh, ID3D11Device* device, objObject* materialLoading,
    objObject* CreatingObj, ConstantBufferD3D11* gBuffertestChanger, UINT index, 
    ConstantBufferD3D11* constantbufferSecondCamera, CameraD3D11* secondCam)
{
    ComPtr<ID3DUserDefinedAnnotation> renderdocTracker;
    immediateContext->QueryInterface(__uuidof(ID3DUserDefinedAnnotation), (void**)renderdocTracker.GetAddressOf());

    renderdocTracker->BeginEvent(L"first pass for deferend rendering");
    GbufferPass(immediateContext, rtvBackBUffer, dsView, viewport, vshader,
        pshader, InputLayout, samplerState, backBufferUAV, ConstantBuffer,
        Cam, mesh, gbuffer, LoadPicture, overPassingMesh,
        device, materialLoading, CreatingObj, gBuffertestChanger, index, 
        constantbufferSecondCamera, secondCam);
    renderdocTracker->EndEvent();
    
}