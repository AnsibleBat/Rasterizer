#include "RenderTessellation.h"

void RenderTesselation(ID3D11DeviceContext* immediateContext,
	InputLayoutD3D11* inputLayoutTessellation, ShaderD3D11* tesseletationHshader,
    ShaderD3D11* tesseletationDshader, ShaderD3D11* pshader, 
    ConstantBufferD3D11* cameraPosition, TextureSrvRtv* rtvBackBUffer,
    ID3D11DepthStencilView* dsView, std::vector<MeshD3D11*>& mesh,
    ID3D11RasterizerState*& rasterState, ConstantBufferD3D11* constantBuffer,
    std::vector<ConstantBufferD3D11*> centerPosition,
    std::vector<std::vector<objl::Mesh>> writingMesh,
    CameraD3D11* cam, ID3D11Device* device, std::vector<TextureSrvRtv*> gbuffer,
    std::vector<ConstantBufferD3D11*> constantBufferTessellationMesh, bool wireFrame,
    ConstantBufferD3D11* constantbufferSecondCamera, CameraD3D11* secondCam)
{
    ComPtr<ID3D11RenderTargetView> backBufferTessellation = rtvBackBUffer->GetRTV();
    ComPtr<ID3D11Buffer> constantDomain = constantBuffer->GetBuffer();
    ComPtr<ID3D11Buffer> constantVertex = constantBuffer->GetBuffer();
    ComPtr<ID3D11Buffer> constantHull = constantBuffer->GetBuffer();
    ComPtr<ID3D11Buffer> secondCamBuffer = constantbufferSecondCamera->GetBuffer();


    std::vector<ComPtr<ID3D11Buffer>> centerPos;
    std::vector<ComPtr<ID3D11Buffer>> tessellationMesh;

    ComPtr<ID3D11Buffer> cameraTessellationDomain = cameraPosition->GetBuffer();
    ComPtr<ID3D11Buffer> cameraBufferHull = cameraPosition->GetBuffer();

    ComPtr<ID3D11ShaderResourceView> ambientLoadPicture;
    ComPtr<ID3D11ShaderResourceView> specularLoadPicture;
    ComPtr<ID3D11ShaderResourceView> diffuseLoadPicture;

    std::vector<ComPtr<ID3D11RenderTargetView>> gbufferVectorRTV;
    std::pair<MeshD3D11*, int> frustumPair;

    float clearColour[4] = { 0, 0, 0, 0 };

    // === Steg 2: H�mta render target views ===
    for (const auto& gbuf : gbuffer)
    {
        ComPtr<ID3D11RenderTargetView> rtv = gbuf->GetRTV();
        if (rtv)
        {
            gbufferVectorRTV.push_back(rtv);
            // immediateContext->ClearRenderTargetView(rtv.Get(), clearColour);
        }
    }

    // === Steg 3: Buffertar f�r tessellation ===
    for (size_t i = 0; i < centerPosition.size(); ++i)
    {
        centerPos.push_back(centerPosition[i]->GetBuffer());
        tessellationMesh.push_back(constantBufferTessellationMesh[i]->GetBuffer());
    }

    // === Steg 4: St�ll in pipeline state ===
    immediateContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_3_CONTROL_POINT_PATCHLIST);
    immediateContext->RSSetState(rasterState);

    tesseletationHshader->BindShader(immediateContext, ShaderType::HULL_SHADER);
    immediateContext->HSSetConstantBuffers(0, 1, cameraBufferHull.GetAddressOf());

    // === Steg 5: H�mta texturer (SRV) f�r material ===
    //if (!wireFrame)
    //{
    //    for (int x = 0; x < mesh[2]->GetNrOfSubMeshes(); x++)
    //    {
    //        ambientLoadPicture = mesh[2]->GetAmbientSRV(x);
    //        specularLoadPicture = mesh[2]->GetSpecularSRV(x);
    //        diffuseLoadPicture = mesh[2]->GetDiffuseSRV(x);
    //    }
    //}

    // === Steg 6: Bind pixel shader och render targets ===
    pshader->BindShader(immediateContext, ShaderType::PIXEL_SHADER);
    std::vector<ID3D11RenderTargetView*> rawRTVs;
    for (auto& rtv : gbufferVectorRTV)
        rawRTVs.push_back(rtv.Get());

    immediateContext->OMSetRenderTargets(static_cast<UINT>(rawRTVs.size()), rawRTVs.data(), dsView);

    immediateContext->PSSetShaderResources(1, 1, ambientLoadPicture.GetAddressOf());
    immediateContext->PSSetShaderResources(2, 1, specularLoadPicture.GetAddressOf());
    immediateContext->PSSetShaderResources(3, 1, diffuseLoadPicture.GetAddressOf());

    // === Steg 7: Domain shader ===
    tesseletationDshader->BindShader(immediateContext, ShaderType::DOMAIN_SHADER);
    immediateContext->DSSetConstantBuffers(0, 1, cameraTessellationDomain.GetAddressOf());
    immediateContext->DSSetConstantBuffers(1, 1, constantDomain.GetAddressOf());

    // === Steg 8: Rendera varje mesh ===
    for (size_t x = 0; x < 9; ++x)
    {

        immediateContext->HSSetConstantBuffers(1, 1, centerPos[x].GetAddressOf());
        immediateContext->HSSetConstantBuffers(2, 1, tessellationMesh.back().GetAddressOf());

        for (size_t z = 0; z < writingMesh[x].size(); ++z)
        {
            frustumPair = std::make_pair(mesh[x], static_cast<int>(z));
            frustumPair.first->BindMeshBuffers(immediateContext);

            ConstantBufferOBJ(device, constantBuffer, immediateContext,
                cam, mesh[x]->GetSubMesh(z).Translation, mesh[x]->GetSubMesh(z).scale);
            immediateContext->VSSetConstantBuffers(0, 1, constantVertex.GetAddressOf());

            frustumPair.first->PerformSubMeshDrawCall(immediateContext, frustumPair.second);
        }
    }

    // === Steg 9: �terst�ll state ===
    immediateContext->RSSetState(nullptr);
    immediateContext->DSSetShader(nullptr, nullptr, 0);
    immediateContext->HSSetShader(nullptr, nullptr, 0);
}
// Take the ball and tessalate that
