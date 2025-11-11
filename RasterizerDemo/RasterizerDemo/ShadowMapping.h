#pragma once
#include <d3d11.h>
#include "SpotLightCollectionD3D11.h"
#include "SamplerD3D11.h"
#include "ShaderD3D11.h"
#include "InputLayoutD3D11.h"
#include <iostream>


bool ShadowMapping(ID3D11Device* device, SpotLightCollectionD3D11* shadowTextureSrv,D3D11_VIEWPORT& shadowViewport,
	const UINT WIDTH , const UINT HEIGHT, SamplerD3D11* shadowSamplerState, ShaderD3D11* shadowPshader,
    ShaderD3D11* shadowVshader, InputLayoutD3D11* inputLayoutShadowMapping);
