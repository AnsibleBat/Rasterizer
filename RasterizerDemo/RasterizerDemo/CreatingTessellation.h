#pragma once

#include "ShaderD3D11.h"
#include "InputLayoutD3D11.h"
#include "ConstantBufferD3D11.h"

bool Tessellation(ID3D11Device* device, ShaderD3D11* tesseletationHshader,
    ShaderD3D11* tesseletationDshader,InputLayoutD3D11* inputLayoutTessellation,
    ID3D11RasterizerState*& rasterState);