#pragma once

#include <d3d11.h>
#include <ranges>
#include "ShaderD3D11.h"
#include "TextureSrvRtv.h"
#include "ConstantBufferD3D11.h"
#include "MeshD3D11.h"
#include "InputLayoutD3D11.h"
#include "OBJ_Loader.h"
#include "constantBuffer.h"

void RenderTesselation(ID3D11DeviceContext* immediateContext,
    InputLayoutD3D11* inputLayoutTessellation,ShaderD3D11* tesseletationHshader,
    ShaderD3D11* pshader,
    ShaderD3D11* tesseletationDshader,ConstantBufferD3D11* CameraPosition,
    TextureSrvRtv* particleTextureRtv,ID3D11DepthStencilView* dsView,
    std::vector<MeshD3D11*>& mesh,ID3D11RasterizerState*& rasterState,
    ConstantBufferD3D11* constantBuffer, std::vector<ConstantBufferD3D11*> centerPosition,
    std::vector<std::vector<objl::Mesh>> writingMesh, CameraD3D11* cam,
    ID3D11Device* device, std::vector<TextureSrvRtv*> gbuffer,
    std::vector<ConstantBufferD3D11*> constantBufferTessellationMesh, bool wireFrame,
    ConstantBufferD3D11* constantbufferSecondCamera, CameraD3D11* secondCam);