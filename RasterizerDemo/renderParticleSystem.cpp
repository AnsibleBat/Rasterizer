//läs igen cockbook i nästan slutet, För att hänger inte med informationen. Pipeline setup and draw call
#include "renderParticleSystem.h"
void renderParticleSystem(ID3D11DeviceContext* immediateContext, ShaderD3D11* particleCshader,
	ParticleSystem* PS, ShaderD3D11* particleVshader, 
	ShaderD3D11* particlePshader,D3D11_VIEWPORT& viewport,
	ID3D11DepthStencilView* dsView, ShaderD3D11* particleGshader, ConstantBufferD3D11* constantBuffer,
	ConstantBufferD3D11* CameraBUfferParticle, InputLayoutD3D11* inputLayoutParticle,
	TextureSrvRtv* rtvBackBUffer)
{
#include <wrl/client.h>
    using Microsoft::WRL::ComPtr;

    float clearColour[4] = { 0, 0, 0, 0 };

    // Hämta COM-objekt via dina getter-funktioner
    ComPtr<ID3D11UnorderedAccessView> newUAV = PS->GetUAV();
    ComPtr<ID3D11ShaderResourceView> newSRV = PS->GetSRV();
    ComPtr<ID3D11Buffer> cameraBufferPosition = CameraBUfferParticle->GetBuffer();
    ComPtr<ID3D11Buffer> cameraBufferProjection = constantBuffer->GetBuffer();
    ComPtr<ID3D11RenderTargetView> newRTV = rtvBackBUffer->GetRTV();

    MeshD3D11 particleVertex;

    particleCshader->BindShader(immediateContext, ShaderType::COMPUTE_SHADER);
    {
        ID3D11UnorderedAccessView* uavRaw = newUAV.Get();
        immediateContext->CSSetUnorderedAccessViews(0, 1, &uavRaw, nullptr);

        UINT dispatchCount = static_cast<UINT>(std::ceil(PS->GetNrOfElements() / 32.0f));
        immediateContext->Dispatch(dispatchCount, 1, 1);

        ID3D11UnorderedAccessView* nullUAV = nullptr;
        immediateContext->CSSetUnorderedAccessViews(0, 1, &nullUAV, nullptr);
    }

    immediateContext->IASetInputLayout(inputLayoutParticle->GetInputLayout());
    immediateContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_POINTLIST);

    particleVshader->BindShader(immediateContext, ShaderType::VERTEX_SHADER);
    {
        ID3D11ShaderResourceView* srvRaw = newSRV.Get();
        immediateContext->VSSetShaderResources(0, 1, &srvRaw);
    }

    particleGshader->BindShader(immediateContext, ShaderType::GEOMETRY_SHADER);
    {
        ID3D11Buffer* cameraPosBuf = cameraBufferPosition.Get();
        immediateContext->GSSetConstantBuffers(0, 1, &cameraPosBuf);
    }
    immediateContext->RSSetViewports(1, &viewport);

    particlePshader->BindShader(immediateContext, ShaderType::PIXEL_SHADER);
    {
        ID3D11RenderTargetView* rtvRaw = newRTV.Get();
        immediateContext->OMSetRenderTargets(1, &rtvRaw, dsView);
    }

    particleVertex.BindMeshBuffers(immediateContext);
    immediateContext->Draw(PS->GetNrOfElements(), 0);

    immediateContext->GSSetShader(nullptr, nullptr, 0);
    {
        ID3D11ShaderResourceView* nullSRV = nullptr;
        immediateContext->VSSetShaderResources(0, 1, &nullSRV);
    }

}

