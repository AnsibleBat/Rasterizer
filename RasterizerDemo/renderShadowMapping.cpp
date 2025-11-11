#include "renderShadowMapping.h"

void firstPassShadowMapping(ID3D11DeviceContext* immediateContext, InputLayoutD3D11* InputLayout, ShaderD3D11* shadowPshader,
	ShaderD3D11* shadowVshader, D3D11_VIEWPORT shadowViewport, SpotLightCollectionD3D11* lightSource, std::vector<MeshD3D11*>& mesh,
    std::vector<std::vector<objl::Mesh>> writingMesh, ConstantBufferD3D11* constantBuffer, ID3D11Device* device, CameraD3D11* cam,
    std::vector<DirectX::XMFLOAT3> translationLightChaninger, SpotLightCollectionD3D11* constantShadowMapping,
    ConstantBufferD3D11* constantbufferShadow, std::vector<CameraD3D11*>& camLight, float& lightRotationCamera)
{
	//ID3D11InputLayout* shadowInputLayout = InputLayout->GetInputLayout();
    ComPtr<ID3D11InputLayout> shadowInputLayout = InputLayout->GetInputLayout(); // Returnerar ComPtr
    std::pair<MeshD3D11*, int> shadowPair;

	immediateContext->IASetInputLayout(shadowInputLayout.Get());
	immediateContext->RSSetViewports(1, &shadowViewport); 
	for (UINT lightIndex = 0; lightIndex < lightSource->GetNrOfLights(); ++lightIndex)
	{
        immediateContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
        immediateContext->PSSetShader(nullptr, nullptr, 0);

        shadowVshader->BindShader(immediateContext, ShaderType::VERTEX_SHADER);
        ID3D11DepthStencilView* dsView = lightSource->GetShadowMapDSV(lightIndex);
        immediateContext->ClearDepthStencilView(dsView, D3D11_CLEAR_DEPTH, 1, 0);
		immediateContext->OMSetRenderTargets(0, nullptr, dsView);


        ComPtr<ID3D11Buffer> constantBufferObj = constantBuffer->GetBuffer();

        for (int x = 0; x < writingMesh.size(); x++)
        {
            for (int z = 0; z < writingMesh[x].size(); z++)
            {
                shadowPair = std::make_pair(mesh[x], z);
                shadowPair.first->BindMeshBuffers(immediateContext);
                //immediateContext->VSSetConstantBuffers(1, 1, &constBuffer);

                constantShadowMapping->creatingShadowConstantbuffer(device, immediateContext,
                    mesh[x]->GetSubMesh(z).Translation, constantbufferShadow, translationLightChaninger[lightIndex],
                    camLight[lightIndex], lightRotationCamera, lightIndex, mesh[x]->GetSubMesh(z).scale);
                //ComPtr<ID3D11Buffer> cameraConstantBuffer = constantShadowMapping->GetShadowConstantBuffer();
                ID3D11Buffer* shadowBuffer = constantbufferShadow->GetBuffer();
                immediateContext->VSSetConstantBuffers(0, 1, &shadowBuffer);

                shadowPair.first->PerformSubMeshDrawCall(immediateContext, shadowPair.second);

            }
        }
	}

	immediateContext->OMSetRenderTargets(0, nullptr, nullptr);
}

void bindShadowMappingResource(ID3D11DeviceContext* immediateContext, SpotLightCollectionD3D11* shadowSource,
	SamplerD3D11* shadowSamplerState)
{

    ID3D11ShaderResourceView* shadowSrv = shadowSource->GetShadowMapsSRV();
    ID3D11SamplerState* shadowSampler = shadowSamplerState->GetSamplerState();

	immediateContext->CSSetShaderResources(6,1,&shadowSrv);
	immediateContext->CSSetSamplers(1, 1, &shadowSampler);
}

void renderShadowMaping(ID3D11DeviceContext* immediateContext, InputLayoutD3D11* InputLayout,
	ShaderD3D11* shadowPshader, ShaderD3D11* shadowVshader, D3D11_VIEWPORT shadowViewport, SpotLightCollectionD3D11* lightSource,
	std::vector<MeshD3D11*>& mesh, SamplerD3D11* shadowSamplerState, std::vector<std::vector<objl::Mesh>> writingMesh,
    ConstantBufferD3D11* constantBuffer, ID3D11Device* device, CameraD3D11* cam, std::vector<DirectX::XMFLOAT3> translationLightChaninger,
    SpotLightCollectionD3D11* constantShadowMapping, ConstantBufferD3D11* constantbufferShadow, std::vector<CameraD3D11*>& camLight,
    float& lightRotationCamera)
{
    //ID3DUserDefinedAnnotation* renderdocTracker;
    ComPtr <ID3DUserDefinedAnnotation> renderdocTracker;
    immediateContext->QueryInterface(__uuidof(ID3DUserDefinedAnnotation), (void**)renderdocTracker.GetAddressOf());
    renderdocTracker->BeginEvent(L"first pass for shadow");
	firstPassShadowMapping(immediateContext, InputLayout, shadowPshader, shadowVshader, shadowViewport, lightSource,
		mesh, writingMesh, constantBuffer, device, cam, translationLightChaninger, constantShadowMapping,
        constantbufferShadow, camLight, lightRotationCamera);
    renderdocTracker->EndEvent();

    renderdocTracker->BeginEvent(L"second pass for shadow");
    bindShadowMappingResource(immediateContext, lightSource, shadowSamplerState);
    renderdocTracker->EndEvent();
}

