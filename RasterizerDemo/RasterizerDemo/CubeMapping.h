#pragma once

#include <iostream>

#include "TextureSrvRtv.h"
#include "InputLayoutD3D11.h"
#include "ShaderD3D11.h"
#include "SamplerD3D11.h"
#include "SpotLightCollectionD3D11.h"

bool CubeMapping(ID3D11Device* device, TextureSrvRtv* textureSrvRtvCupeMapping,
	TextureSrvRtv* textureDsvCupeMapping, D3D11_VIEWPORT &cubeMappingViewport,
	InputLayoutD3D11* inputLayoutCupeMapping, ShaderD3D11* cubeMappingVshader, 
    ShaderD3D11* cubeMappingVshaderTwo,ShaderD3D11* cubeMappingPshader,
    SamplerD3D11* cubeMappingSampler, ShaderD3D11* cubeMappingPshaderTwo, 
    ConstantBufferD3D11* lightConstantCube,ID3D11DeviceContext* immediateContext);