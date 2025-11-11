#pragma once
#ifndef HeaderGuardrenderParticleSystem
#define HeaderGuardrenderParticleSystem
#include <d3d11.h>
#include "TextureSrvRtv.h"
#include "particleSystem.h"
#include "MeshD3D11.h"


void renderParticleSystem(ID3D11DeviceContext* immediateContext, ShaderD3D11* particleCshader,
	ParticleSystem* paricleStructuredSrvUav, ShaderD3D11* particleVshader , ShaderD3D11* particlePshader,
	D3D11_VIEWPORT& viewport, ID3D11DepthStencilView* dsView, ShaderD3D11* particleGshader,
	ConstantBufferD3D11* constantBuffer, ConstantBufferD3D11* CameraBUfferParticle, InputLayoutD3D11* inputLayoutParticle,
	TextureSrvRtv* rtvBackBUffer);
#endif