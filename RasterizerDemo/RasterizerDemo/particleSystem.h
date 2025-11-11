#pragma once

#include <iostream>
#include <d3d11.h>

#include "ParticleSystemObjekt.h"
#include "ShaderD3D11.h"
#include "TextureSrvRtv.h"
#include "CameraD3D11.h"
#include "InputLayoutD3D11.h"


bool particleSystem(ID3D11Device* device, ParticleSystem* particleStruduredSrvUav, 
	ShaderD3D11* particleVshader, ShaderD3D11* particlePshader,
	ShaderD3D11* particleCshader, ShaderD3D11* particleGshader, 
	TextureSrvRtv* particleTextureRtv,  InputLayoutD3D11* inputLayoutParticle,
	ID3D11DeviceContext* context);
