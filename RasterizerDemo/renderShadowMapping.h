#pragma once

#include <d3d11.h>
#include "ShaderD3D11.h"
#include "InputLayoutD3D11.h"
#include "MeshD3D11.h"
#include "SpotLightCollectionD3D11.h"
#include "SamplerD3D11.h"
#include "OBJ_Loader.h"
#include "constantBuffer.h"

void renderShadowMaping(ID3D11DeviceContext* immediateContext, InputLayoutD3D11* InputLayout,
    ShaderD3D11* shadowPshader, ShaderD3D11* shadowVshader, D3D11_VIEWPORT shadowViewport, SpotLightCollectionD3D11* lightSource,
    std::vector<MeshD3D11*>& mesh, SamplerD3D11* shadowSamplerState, std::vector<std::vector<objl::Mesh>> writingMesh,
    ConstantBufferD3D11* constantBuffer, ID3D11Device* device, CameraD3D11* cam, std::vector<DirectX::XMFLOAT3> translationLightChaninger,
    SpotLightCollectionD3D11* constantShadowMapping, ConstantBufferD3D11* constantbufferShadow, std::vector<CameraD3D11*>& camLight,
    float& lightRotationCamera);