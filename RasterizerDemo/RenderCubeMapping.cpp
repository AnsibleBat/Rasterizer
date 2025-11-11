#include "RenderCubeMapping.h"

//reflective calulation 
void firstPass(ID3D11DeviceContext* immediateContext, TextureSrvRtv* textureSrvRtvCupeMapping,
    std::vector<CameraD3D11*>& cameraVector, TextureSrvRtv* textureDsvCupeMapping,
    D3D11_VIEWPORT cupeMappingViewport, InputLayoutD3D11* inputLayoutCupeMapping,
    SamplerD3D11* cubeMappingSampler,
    ConstantBufferD3D11* ConstantWorld, ConstantBufferD3D11* CameraPosition, std::vector<MeshD3D11*>& mesh,
    std::vector<ConstantBufferD3D11*>& constantBufferCube, ConstantBufferD3D11* lightConstantCube,
    ShaderD3D11* cupeMappingVshader, ShaderD3D11* cupeMappingPshaderTwo,
    std::vector<std::vector<objl::Mesh>> writingMesh, ID3D11Device* device, CameraD3D11* Cam,
    std::vector<ConstantBufferD3D11*>& constantBufferCubeCamera)
{
#include <wrl/client.h>
    using Microsoft::WRL::ComPtr;

    float clearColour[4] = { 0.5f, 0.5f, 0.5f, 0.5f };

    const int sideCube = 6;

    // ======== RENDER TARGETS (RTVs f�r cubemapens 6 sidor) ========
    std::vector<ComPtr<ID3D11RenderTargetView>> rtvArray = {
        textureSrvRtvCupeMapping->GetRTVCupeMapping(0),
        textureSrvRtvCupeMapping->GetRTVCupeMapping(1),
        textureSrvRtvCupeMapping->GetRTVCupeMapping(2),
        textureSrvRtvCupeMapping->GetRTVCupeMapping(3),
        textureSrvRtvCupeMapping->GetRTVCupeMapping(4),
        textureSrvRtvCupeMapping->GetRTVCupeMapping(5)
    };

    // Null array f�r att koppla bort vid slutet
    std::vector<ID3D11RenderTargetView*> rtvArrayNull(sideCube, nullptr);

    // ======== KONSTANTBUFFER F�R VARJE CUBE-FACE ========
    std::vector<ComPtr<ID3D11Buffer>> constantCubeShapping = {
        constantBufferCube[0]->GetBuffer(),
        constantBufferCube[1]->GetBuffer(),
        constantBufferCube[2]->GetBuffer(),
        constantBufferCube[3]->GetBuffer(),
        constantBufferCube[4]->GetBuffer(),
        constantBufferCube[5]->GetBuffer()
    };

    // ======== �VRIGA BUFFRAR OCH STATE ========
    ComPtr<ID3D11SamplerState> newSampler = cubeMappingSampler->GetSamplerState();
    ComPtr<ID3D11Buffer> cameraWMatrix = ConstantWorld->GetBuffer();
    ComPtr<ID3D11Buffer> lightCube = lightConstantCube->GetBuffer();

    // OBS: vi h�ller denna som nullptr tills en face-loop s�tter sin kamera-buffer
    ID3D11Buffer* cameraPositionRaw = nullptr;

    std::pair<MeshD3D11*, int> shadowPair;

    ID3D11ShaderResourceView* ambientLoadPicture = nullptr;
    ID3D11ShaderResourceView* specularLoadPicture = nullptr;
    ID3D11ShaderResourceView* diffuseLoadPicture = nullptr;

    cupeMappingVshader->BindShader(immediateContext, ShaderType::VERTEX_SHADER);
    {
        ID3D11Buffer* camWRaw = cameraWMatrix.Get();
        immediateContext->VSSetConstantBuffers(0, 1, &camWRaw);
    }
    immediateContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

    for (int x = 0; x < sideCube; x++)
    {
        ComPtr<ID3D11Buffer> cameraPosition = constantBufferCubeCamera[x]->GetBuffer();

        ID3D11Buffer* cubeConstRaw = constantCubeShapping[x].Get();
        immediateContext->VSSetConstantBuffers(1, 1, &cubeConstRaw);

        cupeMappingPshaderTwo->BindShader(immediateContext, ShaderType::PIXEL_SHADER);

        immediateContext->ClearRenderTargetView(rtvArray[x].Get(), clearColour);
        immediateContext->ClearDepthStencilView(
            textureDsvCupeMapping->GetDSVOneElement(),
            D3D11_CLEAR_DEPTH | D3D11_CLEAR_STENCIL,
            1.0f, 0
        );

        ID3D11SamplerState* samplerRaw = newSampler.Get();
        immediateContext->PSSetSamplers(0, 1, &samplerRaw);

        ID3D11Buffer* lightCubeRaw = lightCube.Get();
        immediateContext->PSSetConstantBuffers(0, 1, &lightCubeRaw);

        ID3D11Buffer* camPosRaw = cameraPosition.Get();
        immediateContext->PSSetConstantBuffers(1, 1, &camPosRaw);

        immediateContext->IASetInputLayout(inputLayoutCupeMapping->GetInputLayout());
        immediateContext->RSSetViewports(1, &cupeMappingViewport);

        ID3D11RenderTargetView* rtvRaw = rtvArray[x].Get();
        immediateContext->OMSetRenderTargets(1, &rtvRaw, textureDsvCupeMapping->GetDSVOneElement());

        for (int q = 0; q < writingMesh.size(); q++)
        {

            for (int z = 0; z < writingMesh[q].size(); z++)
            {
                shadowPair = std::make_pair(mesh[q], z);
                shadowPair.first->BindMeshBuffers(immediateContext);

                ambientLoadPicture = mesh[q]->GetAmbientSRV(z);
                specularLoadPicture = mesh[q]->GetSpecularSRV(z);
                diffuseLoadPicture = mesh[q]->GetDiffuseSRV(z);

                immediateContext->PSSetShaderResources(1, 1, &ambientLoadPicture);
                immediateContext->PSSetShaderResources(2, 1, &specularLoadPicture);
                immediateContext->PSSetShaderResources(3, 1, &diffuseLoadPicture);

                ConstantBufferOBJ(device, ConstantWorld, immediateContext, Cam,
                    mesh[q]->GetSubMesh(z).Translation, mesh[q]->GetSubMesh(z).scale);

                ID3D11Buffer* camWRaw = cameraWMatrix.Get();
                immediateContext->VSSetConstantBuffers(0, 1, &camWRaw);

                shadowPair.first->PerformSubMeshDrawCall(immediateContext, shadowPair.second);
            }
        }

        immediateContext->OMSetRenderTargets(1, &rtvArrayNull[x], nullptr);
    }

}

void secondPass(ID3D11DeviceContext* immediateContext,
    std::vector<MeshD3D11*>& mesh, TextureSrvRtv* textureSrvRtvCupeMapping,
    TextureSrvRtv* rtvBackBUffer, ID3D11DepthStencilView* dsView,
    InputLayoutD3D11* inputLayoutCupeMapping, ConstantBufferD3D11* CameraPosition,
    D3D11_VIEWPORT viewport, ConstantBufferD3D11* ConstantBuffer,
    ShaderD3D11* cubeMappingVshaderTwo, ShaderD3D11* cupeMappingPshader,
    SamplerD3D11* cubeMappingSampler, std::vector<std::vector<objl::Mesh>> writingMesh,
    ID3D11Device* device, CameraD3D11* Cam)
{
    float clearColour[4] = { 0, 0, 0, 0 };

    ComPtr<ID3D11RenderTargetView> newRTV = rtvBackBUffer->GetRTV();
    ComPtr<ID3D11Buffer> cameraPosition = CameraPosition->GetBuffer();
    ComPtr<ID3D11Buffer> vpwConstant = ConstantBuffer->GetBuffer();
    ComPtr<ID3D11ShaderResourceView> reflectionSRV = textureSrvRtvCupeMapping->GetSRV();
    ComPtr<ID3D11SamplerState> newSampler = cubeMappingSampler->GetSamplerState();

    std::pair<MeshD3D11*, int> shadowPair;

    cubeMappingVshaderTwo->BindShader(immediateContext, ShaderType::VERTEX_SHADER);
    {
        ID3D11Buffer* vpwRaw = vpwConstant.Get();
        immediateContext->VSSetConstantBuffers(0, 1, &vpwRaw);
    }

    cupeMappingPshader->BindShader(immediateContext, ShaderType::PIXEL_SHADER);
    {
        immediateContext->RSSetViewports(1, &viewport);

        ID3D11RenderTargetView* rtvRaw = newRTV.Get();
        immediateContext->OMSetRenderTargets(1, &rtvRaw, dsView);

        ID3D11ShaderResourceView* srvRaw = reflectionSRV.Get();
        immediateContext->PSSetShaderResources(0, 1, &srvRaw);

        ID3D11Buffer* camPosRaw = cameraPosition.Get();
        immediateContext->PSSetConstantBuffers(0, 1, &camPosRaw);

        ID3D11SamplerState* samplerRaw = newSampler.Get();
        immediateContext->PSSetSamplers(0, 1, &samplerRaw);
    }

    immediateContext->IASetInputLayout(inputLayoutCupeMapping->GetInputLayout());

    UINT reflectiveIndex = 2; // index f�r den reflekterande kuben

    for (int z = 0; z < writingMesh[reflectiveIndex].size(); z++)
    {
        shadowPair = std::make_pair(mesh[reflectiveIndex], z);
        shadowPair.first->BindMeshBuffers(immediateContext);

        // uppdatera konstantbuffert f�r transformation
        ConstantBufferOBJ(device, ConstantBuffer, immediateContext, Cam,
            mesh[reflectiveIndex]->GetSubMesh(z).Translation,
            mesh[reflectiveIndex]->GetSubMesh(z).scale);

        ID3D11Buffer* vpwRaw = vpwConstant.Get();
        immediateContext->VSSetConstantBuffers(0, 1, &vpwRaw);

        shadowPair.first->PerformSubMeshDrawCall(immediateContext, shadowPair.second);
    }

    {
        ID3D11ShaderResourceView* nullSRV = nullptr;
        immediateContext->PSSetShaderResources(0, 1, &nullSRV);
    }
}


void RenderCubeMapping(ID3D11DeviceContext* immediateContext, TextureSrvRtv* textureSrvRtvCupeMapping,
    std::vector<CameraD3D11*>& cameraVector, TextureSrvRtv* textureDsvCupeMapping,
    D3D11_VIEWPORT cupeMappingViewport, InputLayoutD3D11* inputLayoutCupeMapping,
    ShaderD3D11* cubeMappingVshader, ShaderD3D11* cupeMappingPshader, SamplerD3D11* cubeMappingSampler,
    ConstantBufferD3D11* ConstantWorld,std::vector<MeshD3D11*>& mesh,
    std::vector<ConstantBufferD3D11*>& constantBufferCube,ConstantBufferD3D11* CameraPosition,
    TextureSrvRtv* rtvBackBUffer,ID3D11DepthStencilView* dsView, ShaderD3D11* cupeMappingPshaderTwo,
    ConstantBufferD3D11* lightConstantCube,D3D11_VIEWPORT viewport, ConstantBufferD3D11* ConstantBuffer,
    ShaderD3D11* cubeMappingVshaderTwo, std::vector<std::vector<objl::Mesh>> writingMesh, ID3D11Device* device,
    CameraD3D11* Cam, std::vector<ConstantBufferD3D11*>& constantBufferCubeCamera)
{
    ComPtr<ID3DUserDefinedAnnotation> renderdocTracker;
    immediateContext->QueryInterface(__uuidof(ID3DUserDefinedAnnotation), (void**)renderdocTracker.GetAddressOf());

    renderdocTracker->BeginEvent(L"FirstPss cube mapping");
    firstPass(immediateContext,textureSrvRtvCupeMapping,cameraVector, textureDsvCupeMapping,
        cupeMappingViewport,  inputLayoutCupeMapping,
        cubeMappingSampler, ConstantWorld, CameraPosition,mesh, constantBufferCube,
        lightConstantCube, cubeMappingVshader, cupeMappingPshaderTwo,
        writingMesh, device, Cam, constantBufferCubeCamera);
    renderdocTracker->EndEvent();
    
    renderdocTracker->BeginEvent(L"second cube mapping");
    secondPass(immediateContext,mesh, textureSrvRtvCupeMapping,
        rtvBackBUffer, dsView,inputLayoutCupeMapping, CameraPosition,
        viewport, ConstantBuffer, cubeMappingVshaderTwo, cupeMappingPshader,
        cubeMappingSampler, writingMesh, device, Cam);
    renderdocTracker->EndEvent();
}


