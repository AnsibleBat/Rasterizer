#pragma once
#include <d3d11.h>
#include "InputLayoutD3D11.h"
#include "ShaderD3D11.h"
#include "TextureSrvRtv.h"
#include "ConstantBufferD3D11.h"
#include "CameraD3D11.h"
#include "SamplerD3D11.h"
#include "MeshD3D11.h"
#include "SpotLightCollectionD3D11.h"
#include "frustumCulling.h"
#include "constantBuffer.h"
#include "objObject.h"

#include <vector>
#include <wrl/client.h>
using Microsoft::WRL::ComPtr;

void deferendRenderingRender(ID3D11DeviceContext* immediateContext, TextureSrvRtv* rtvBackBUffer,
	ID3D11DepthStencilView* dsView, D3D11_VIEWPORT& viewport, ShaderD3D11* vshader, ShaderD3D11* pshader,
	InputLayoutD3D11* InputLayout, SamplerD3D11* samplerState, 
	ID3D11UnorderedAccessView* backBufferUAV, ConstantBufferD3D11* ConstantBuffer, CameraD3D11* Cam,
	std::vector<MeshD3D11*>& mesh, std::vector<TextureSrvRtv*> gbuffer,
    TextureSrvRtv* LoadPicture, std::vector<std::vector<objl::Mesh>>& overPassingMesh, ID3D11Device* device,
    objObject* materialLoading, objObject* CreatingObj, ConstantBufferD3D11* gBuffertestChanger, UINT index,
    ConstantBufferD3D11* constantbufferSecondCamera, CameraD3D11* secondCam);

