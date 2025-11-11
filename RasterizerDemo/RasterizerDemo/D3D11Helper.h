#pragma once
#ifndef HeaderGuardD3D11Helper
#define HeaderGuardD3D11Helper

#include <d3d11.h>
#include "TextureSrvRtv.h"
#include "objObject.h"

bool SetupD3D11(UINT width, UINT height, HWND window, ID3D11Device*& device,
	ID3D11DeviceContext*& immediateContext, IDXGISwapChain*& swapChain,
	TextureSrvRtv* rtvBackBUffer, ID3D11Texture2D*& dsTexture,
	ID3D11DepthStencilView*& dsView, D3D11_VIEWPORT& viewport,
	ID3D11UnorderedAccessView*& backBufferUAV);

#endif