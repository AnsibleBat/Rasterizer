#pragma once
#ifndef HeaderGuardForTexture
#define HeaderGuardForTexture
#include <d3d11.h>
#include <iostream>
#include <DirectXMath.h> 
#include <vector>
#include <algorithm>

#include "SamplerD3D11.h"
#include "TextureSrvRtv.h"
#include "ParticleSystemObjekt.h"
#include "SpotLightCollectionD3D11.h"


bool GbufferFunction(ID3D11Device* device, TextureSrvRtv* Gbuffer);

bool TheTextureVariabels(ID3D11Device* device, SamplerD3D11* samplerState,
	TextureSrvRtv* LoadPicture /*SpotLightCollectionD3D11* lightSource,
	TextureSrvRtv* shaderResourseView, ID3D11DeviceContext* immediateContext*/);

#endif