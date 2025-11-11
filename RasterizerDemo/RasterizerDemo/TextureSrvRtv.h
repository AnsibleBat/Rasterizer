#pragma once
#ifndef HeaderGuardTextureSrvRtv
#define HeaderGuardTextureSrvRtv 

#include <iostream>
#include <d3d11_4.h>

#include <vector>

#include <wrl/client.h>
using Microsoft::WRL::ComPtr;

#define NumBuffer 2

class TextureSrvRtv
{
private:
    //ID3D11Texture2D* texture = nullptr;
    ComPtr<ID3D11Texture2D> texture;
    ComPtr<ID3D11ShaderResourceView> srv;
    ComPtr<ID3D11RenderTargetView> rtv;
    std::vector<ComPtr<ID3D11RenderTargetView>> rtvVector{ 6 };
    std::vector<ComPtr<ID3D11DepthStencilView>> depthStencilViews;
    ComPtr<ID3D11DepthStencilView> dsv;


	//ID3D11ShaderResourceView* srv = nullptr;
	//ID3D11RenderTargetView* rtv = nullptr;
	//std::vector<ID3D11RenderTargetView*> rtvVector{ nullptr, nullptr ,nullptr,
	//	nullptr,nullptr, nullptr };
	//std::vector<ID3D11DepthStencilView*> depthStencilViews;
	//ID3D11DepthStencilView* dsv;

public:

	TextureSrvRtv() = default;
	TextureSrvRtv(ID3D11Device* device, UINT width, UINT height, void* textureData,
		DXGI_FORMAT format, D3D11_USAGE usage, D3D11_BIND_FLAG BindFlags, UINT arraySize,
		UINT miscFlags);

	TextureSrvRtv(ID3D11Device* device, bool boolcheckRtv, bool boolCheckandhasSrv, ID3D11Resource* resource,
		ID3D11ShaderResourceView*& ShaderResourceView, DXGI_FORMAT format, D3D11_SRV_DIMENSION dimensionSRV,
		D3D11_DSV_DIMENSION dimensionDSV, bool shadowMappingExist, UINT arrySize, UINT width, UINT height,
		UINT cupeArray, bool MoreOneCupe, D3D11_RTV_DIMENSION dimensionRTV);

	~TextureSrvRtv() = default;
	TextureSrvRtv(const TextureSrvRtv& other) = delete;
	TextureSrvRtv& operator=(const TextureSrvRtv& other) = delete;
	TextureSrvRtv(TextureSrvRtv&& other) = delete;
	TextureSrvRtv& operator=(TextureSrvRtv&& other) = delete;

	//this was initialiser 
	bool UploadingTexture(ID3D11Device* device, UINT width, UINT height, void* textureData,
		DXGI_FORMAT format, D3D11_USAGE usage, UINT bindFlags, UINT arraySize, UINT miscFlags);

	bool UploadingRTV(ID3D11Device* device, bool BoolRtv, ID3D11Resource* resource,
		UINT cupeArray, bool MoreOneCupe, D3D11_RTV_DIMENSION dimension);

	bool UploadingSRV(ID3D11Device* device, bool ShaderRsvBool,
        ID3D11ShaderResourceView*& ShaderResourceView, DXGI_FORMAT format,
		D3D11_SRV_DIMENSION dimension, bool shadowMappingExist, UINT arrySize);

	bool UploadingDSV(ID3D11Device* device, bool hasSRV,
		UINT arraySize, DXGI_FORMAT format, D3D11_DSV_DIMENSION dimension);

	ID3D11ShaderResourceView* GetSRV() const;
	ID3D11RenderTargetView* GetRTV() const;
	ID3D11RenderTargetView* GetRTVCupeMapping(UINT index) const;
	ID3D11DepthStencilView* GetDSV(UINT arrayIndex) const;
	ID3D11DepthStencilView* GetDSVOneElement() const;

    ID3D11Texture2D* GetTexture() const;

	bool loadPicture(ID3D11Device* device, const char* pathToTextureFile);
};

#endif