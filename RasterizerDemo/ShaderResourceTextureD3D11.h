#pragma once
#ifndef HeaderGuardShaderRescource 
#define HeaderGuardShaderRescource 

#include <iostream>
#include <d3d11_4.h>

class ShaderResourceTextureD3D11
{
private:
	ID3D11Texture2D* texture = nullptr;
	ID3D11ShaderResourceView* srv = nullptr;

public:
	ShaderResourceTextureD3D11() = default;
	ShaderResourceTextureD3D11(ID3D11Device* device, UINT width, UINT height, void* textureData,
		DXGI_FORMAT format, D3D11_USAGE usage, D3D11_BIND_FLAG BindFlags);

	ShaderResourceTextureD3D11(ID3D11Device* device, bool ShaderRsvBool);
	~ShaderResourceTextureD3D11();
	

	ShaderResourceTextureD3D11(const ShaderResourceTextureD3D11& other) = delete;
	ShaderResourceTextureD3D11& operator=(const ShaderResourceTextureD3D11& other) = delete;
	ShaderResourceTextureD3D11(ShaderResourceTextureD3D11&& other) = delete;
	ShaderResourceTextureD3D11& operator=(ShaderResourceTextureD3D11&& other) = delete;

	bool UploadingTexture(ID3D11Device* device, UINT width, UINT height, void* textureData, DXGI_FORMAT format, D3D11_USAGE usage, UINT BindFlags);
	bool Initialize(ID3D11Device* device, bool ShaderRsvBool);

	ID3D11ShaderResourceView* GetSRV() const;
	ID3D11Texture2D* GetTexture() const;

	bool loadPicture(ID3D11Device* device, const char* pathToTextureFile);
};


#endif 