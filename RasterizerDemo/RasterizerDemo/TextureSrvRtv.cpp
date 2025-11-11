#include "TextureSrvRtv.h"
#define STB_IMAGE_IMPLEMENTATION
#include "stb-master/stb_image.h"


TextureSrvRtv::TextureSrvRtv(ID3D11Device* device, UINT width, UINT height, void* textureData,
	DXGI_FORMAT format, D3D11_USAGE usage, D3D11_BIND_FLAG BindFlags,UINT arraySize, UINT miscFlags)
{
	UploadingTexture(device, width, height, textureData, format, usage,
		BindFlags, arraySize, miscFlags);
}

TextureSrvRtv::TextureSrvRtv(ID3D11Device* device, bool boolcheckRtv, bool boolCheckandhasSrv, ID3D11Resource* resource,
    ID3D11ShaderResourceView*& ShaderResourceView, DXGI_FORMAT format, D3D11_SRV_DIMENSION dimensionSRV,
	D3D11_DSV_DIMENSION dimensionDSV, bool shadowMappingExist, UINT arrySize, UINT width, UINT height,
	UINT cupeArray, bool MoreOneCupe, D3D11_RTV_DIMENSION dimensionRTV)
{
	UploadingRTV(device, boolcheckRtv, resource, cupeArray, MoreOneCupe, dimensionRTV);
	UploadingSRV(device, boolCheckandhasSrv, ShaderResourceView, format, dimensionSRV,
		shadowMappingExist, arrySize);
	UploadingDSV(device, boolCheckandhasSrv, arrySize,format, dimensionDSV);
}


bool TextureSrvRtv::UploadingTexture(ID3D11Device* device, UINT width, UINT height,
	void* textureData, DXGI_FORMAT format, D3D11_USAGE usage, UINT bindFlags, UINT arraySize, 
	UINT miscFlags)
{
	HRESULT hr;
	//texture GPU
	D3D11_TEXTURE2D_DESC TextureDescription;
	ZeroMemory(&TextureDescription, sizeof(TextureDescription));
	TextureDescription.Width = width;
	TextureDescription.Height = height;
	TextureDescription.MipLevels = 1;
	TextureDescription.ArraySize = arraySize;
	TextureDescription.Format = format;
	TextureDescription.SampleDesc.Count = 1;
	TextureDescription.SampleDesc.Quality = 0;
	TextureDescription.Usage = usage;
	TextureDescription.BindFlags = bindFlags;
	TextureDescription.CPUAccessFlags = 0;
	TextureDescription.MiscFlags = miscFlags;

	if (nullptr != textureData)
	{
		D3D11_SUBRESOURCE_DATA data;
		data.pSysMem = textureData;
		data.SysMemPitch = width * 4;
		data.SysMemSlicePitch = 0;

		hr = device->CreateTexture2D(&TextureDescription, &data, &texture);
		if (FAILED(hr)) {
			std::cerr << "CreateTexture2D do not work ( objekt )" << std::endl;
			return false;
		}
	}
	else
	{
		hr = device->CreateTexture2D(&TextureDescription, nullptr, &texture);
		if (FAILED(hr)) {
			std::cerr << "CreateTexture2D do not work ( objekt ) nullptr" << std::endl;
			return false;
		}
	}
	return !FAILED(hr);
}

bool TextureSrvRtv::UploadingRTV(ID3D11Device* device, bool boolcheckRtv, ID3D11Resource* resource,
	UINT cubeArray, bool MoreOneCupe, D3D11_RTV_DIMENSION dimension)
{
	HRESULT hr;
	if (resource != nullptr) {
		hr = device->CreateRenderTargetView(resource, nullptr, rtv.GetAddressOf());
		if (FAILED(hr)) {
			std::cerr << "can't not create RenderTargetView (else section)" << std::endl;
			return false;
		}
	}
	else {
		if (boolcheckRtv)
		{
			D3D11_RENDER_TARGET_VIEW_DESC  DRTVD;
			ZeroMemory(&DRTVD, sizeof(DRTVD));
			DRTVD.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
			DRTVD.ViewDimension = dimension;
			DRTVD.Texture2DArray.ArraySize = 1;
			DRTVD.Texture2DArray.MipSlice = 0;
			if (MoreOneCupe)
			{
				for (int x = 0; x < cubeArray; x++)
				{
					DRTVD.Texture2DArray.FirstArraySlice = x;

					hr = device->CreateRenderTargetView(texture.Get(), &DRTVD, rtvVector[x].GetAddressOf());
					if (FAILED(hr)) {
						std::cerr << "can't not create RenderTargetView" << std::endl;
						return false;
					}
				}
			}
			else
			{
				hr = device->CreateRenderTargetView(texture.Get(), &DRTVD, rtv.GetAddressOf());
				if (FAILED(hr)) {
					std::cerr << "can't not create RenderTargetView" << std::endl;
					return false;
				}
			}
		}
		else
		{
			hr = device->CreateRenderTargetView(texture.Get(), nullptr, rtv.GetAddressOf());
			if (FAILED(hr)) {
				std::cerr << "can't not create RenderTargetView (else section)" << std::endl;
				return false;
			}
		}
	}
	return !FAILED(hr);
}

bool TextureSrvRtv::UploadingSRV(ID3D11Device* device, bool boolCheckandhasSrv,
    ID3D11ShaderResourceView*& ShaderResourceView, DXGI_FORMAT format, D3D11_SRV_DIMENSION dimension,
	bool shadowMappingExist, UINT arrySize)
{
	HRESULT hr;
	if(ShaderResourceView != nullptr)
	{
		ShaderResourceView = nullptr;

		hr = device->CreateShaderResourceView(texture.Get(), nullptr, &ShaderResourceView);
		if (FAILED(hr)) {
			std::cerr << "ShaderRecourceView do not work ( objekt )" << std::endl;
			return false;
		}
	}
	else {
		if (boolCheckandhasSrv) {
			D3D11_SHADER_RESOURCE_VIEW_DESC ShadRes;
			ZeroMemory(&ShadRes, sizeof(ShadRes));
			ShadRes.Format = format;
			ShadRes.ViewDimension = dimension;
			if (shadowMappingExist)
			{
				ShadRes.Texture2DArray.MipLevels = 1;
				ShadRes.Texture2DArray.MostDetailedMip = 0;
				ShadRes.Texture2DArray.FirstArraySlice = 0;
				ShadRes.Texture2DArray.ArraySize = arrySize;
			}
			//fixa detta gör det till en array
			else {

				ShadRes.Texture2D.MipLevels = 1;
				ShadRes.Texture2D.MostDetailedMip = 0;
			}

			hr = device->CreateShaderResourceView(texture.Get(), &ShadRes, srv.GetAddressOf());
			if (FAILED(hr)) {
				std::cerr << "ShaderRecourceView do not work ( objekt )" << std::endl;
				return false;
			}
            //srv.Reset();
        }
		else {
			hr = device->CreateShaderResourceView(texture.Get(), nullptr, srv.GetAddressOf());
			if (FAILED(hr)) {
				std::cerr << "ShaderRecourceView do not work ( objekt )" << std::endl;
				return false;
			}
		}
	}
	return !FAILED(hr);
}

bool TextureSrvRtv::UploadingDSV(ID3D11Device* device, bool boolCheckandhasdsv, const UINT arraySize, 
	DXGI_FORMAT format, D3D11_DSV_DIMENSION dimension)
{

	//There is something wrong with this code vector is null for not reason.
	//Look at the spotlight object maybe there is something you can find. That maybe we can fix the problem 
	HRESULT hr;

	depthStencilViews.resize(arraySize);
	D3D11_DEPTH_STENCIL_VIEW_DESC dsvDesc{};
	dsvDesc.Format = format;
	dsvDesc.ViewDimension = dimension;
	dsvDesc.Texture2DArray.MipSlice = 0;
	dsvDesc.Texture2DArray.ArraySize = 1;
	for (UINT x = 0; x < arraySize; x++)
	{
	
		dsvDesc.Texture2DArray.FirstArraySlice = x;
		ID3D11DepthStencilView* firstTexture = nullptr;
		depthStencilViews[x] = firstTexture;
		
		hr = device->CreateDepthStencilView(texture.Get(), &dsvDesc, boolCheckandhasdsv ? &depthStencilViews[x] : &dsv);
		if (FAILED(hr))
		{
			std::cerr << "Uploading DSV failed in shadow mapping class" << std::endl;
			return false;
		}
	}
	return true;
}

ID3D11ShaderResourceView* TextureSrvRtv::GetSRV() const
{
	return srv.Get();
}

ID3D11RenderTargetView* TextureSrvRtv::GetRTV() const
{
	return rtv.Get();
}

ID3D11RenderTargetView* TextureSrvRtv::GetRTVCupeMapping(UINT index) const
{

	return rtvVector[index].Get();
	
}

ID3D11DepthStencilView* TextureSrvRtv::GetDSV(UINT arrayIndex) const
{
	return depthStencilViews[arrayIndex].Get();
}

ID3D11DepthStencilView* TextureSrvRtv::GetDSVOneElement() const
{
	return dsv.Get();
}

ID3D11Texture2D* TextureSrvRtv::GetTexture() const
{
    return texture.Get();
}

bool TextureSrvRtv::loadPicture(ID3D11Device* device, const char* pathToTextureFile)
{
	unsigned char* picture = nullptr;
	int width = 0, height = 0, channel = 0;
	picture = stbi_load(pathToTextureFile, &width, &height, &channel, 4);
	if (picture == nullptr) {
		std::cerr << "it can't load picture" << std::endl;
		return false;
	}
	if (!UploadingTexture(device, width, height, picture, DXGI_FORMAT_R8G8B8A8_UNORM,
		D3D11_USAGE_IMMUTABLE, D3D11_BIND_SHADER_RESOURCE, 1, false)) {
		std::cerr << "Creating uploadingTexture do not work in texturesrvrtv.cpp" << std::endl;
		return false;
	}
	stbi_image_free(picture);
	//ID3D11ShaderResourceView* srvNullptr = nullptr;
	//if (!UploadingSRV(device, true, srvNullptr, DXGI_FORMAT_R8G8B8A8_UNORM, D3D11_SRV_DIMENSION_TEXTURE2D, false, 1)) {
	//	std::cerr << "Creating UploadingSRV do not work in texturesrvrtv.cpp" << std::endl;
	//	return false;
	//}
	return true;
}
