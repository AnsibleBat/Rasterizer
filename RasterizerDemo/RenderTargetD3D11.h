#pragma once
#ifndef HeaderGuardForRenderTargetView
#define HeaderGuardForRenderTargetView
#include <iostream>

#include <d3d11_4.h>
#include "ShaderResourceTextureD3D11.h"

class RenderTargetD3D11
{
private:
	ID3D11Texture2D* texture = nullptr;
	ID3D11RenderTargetView* rtv = nullptr;
	ShaderResourceTextureD3D11 srv;

public:
	RenderTargetD3D11() = default;
	~RenderTargetD3D11();
	RenderTargetD3D11(const RenderTargetD3D11& other) = delete;
	RenderTargetD3D11& operator=(const RenderTargetD3D11& other) = delete;
	RenderTargetD3D11(RenderTargetD3D11&& other) = delete;
	RenderTargetD3D11& operator=(RenderTargetD3D11&& other) = delete;

	//bool Initialize(ID3D11Device* device, bool BoolRtv);
	bool Initialize(ID3D11Device* device, bool BoolRtv, UINT width, UINT height, void* textureData, DXGI_FORMAT format, D3D11_USAGE usage, UINT BindFlags);

	bool UploadTextureToRTV(ID3D11Device* device, UINT width, UINT height,
		DXGI_FORMAT format = DXGI_FORMAT_R8G8B8A8_UNORM/*, bool hasSR*/);

	ID3D11RenderTargetView* GetRTV() const;
	ID3D11ShaderResourceView* GetSRV() const;
};

#endif