#pragma once
#include <d3d11.h>
#include <vector>
#include "CameraD3D11.h"
#include "TextureSrvRtv.h"
#include "ShaderD3D11.h"
#include "MeshD3D11.h"
#include "InputLayoutD3D11.h"
#include "SamplerD3D11.h" 
#include "OBJ_Loader.h"
#include "constantBuffer.h"

enum EnumSideCupe
{
    POSITIVE_X = 0,
    NEGATIVE_X = 1,
    POSITIVE_Y = 2,
    NEGATIVE_Y = 3,
    POSITIVE_Z = 4,
    NEGATIVE_Z = 5
};

// Function declaration
void RenderCubeMapping(ID3D11DeviceContext* immediateContext, TextureSrvRtv* textureSrvRtvCupeMapping,
    std::vector<CameraD3D11*>& cameraVector, TextureSrvRtv* textureDsvCupeMapping,
    D3D11_VIEWPORT cupeMappingViewport, InputLayoutD3D11* inputLayoutCupeMapping,
    ShaderD3D11* cupeMappingVshader,ShaderD3D11* cupeMappingPshader, SamplerD3D11* cubeMappingSampler,
    ConstantBufferD3D11* ConstantWorld, std::vector<MeshD3D11*>& mesh,
    std::vector<ConstantBufferD3D11*>& constantBufferCube, ConstantBufferD3D11* CameraPosition,
    TextureSrvRtv* rtvBackBUffer,ID3D11DepthStencilView* dsView, ShaderD3D11* cupeMappingPshaderTwo,
    ConstantBufferD3D11* lightConstantCube,D3D11_VIEWPORT viewport, ConstantBufferD3D11* ConstantBuffer, 
    ShaderD3D11* cupeMappingVshaderTwo, std::vector<std::vector<objl::Mesh>> writingMesh, ID3D11Device* device,
    CameraD3D11* Cam, std::vector<ConstantBufferD3D11*>& constantBufferCubeCamera);
