#include "ShaderResourceTextureD3D11.h"
#define STB_IMAGE_IMPLEMENTATION
#include "stb-master/stb_image.h"

//need a name changed. Find out what did class do. then change the name 
ShaderResourceTextureD3D11::ShaderResourceTextureD3D11(ID3D11Device* device, UINT width, UINT height, void* textureData,
	DXGI_FORMAT format, D3D11_USAGE usage, D3D11_BIND_FLAG BindFlags)
{
	UploadingTexture(device, width, height, textureData, format, usage, BindFlags);
	
}

ShaderResourceTextureD3D11::ShaderResourceTextureD3D11(ID3D11Device* device, bool ShaderRsvBool)
{
	Initialize(device, ShaderRsvBool);

}

ShaderResourceTextureD3D11::~ShaderResourceTextureD3D11()
{
	texture->Release();
	srv->Release();
}
//old name was intialize
bool ShaderResourceTextureD3D11::UploadingTexture(ID3D11Device* device, UINT width, UINT height, void* textureData, DXGI_FORMAT format, D3D11_USAGE usage, UINT BindFlags)
{

	//texture GPU
	D3D11_TEXTURE2D_DESC TextureDescription;
	ZeroMemory(&TextureDescription, sizeof(TextureDescription));
	TextureDescription.Width = width;
	TextureDescription.Height = height;
	TextureDescription.MipLevels = 1;
	TextureDescription.ArraySize = 1;
	TextureDescription.Format = format;
	TextureDescription.SampleDesc.Count = 1;
	TextureDescription.SampleDesc.Quality = 0;
	TextureDescription.Usage = usage;
	TextureDescription.BindFlags = BindFlags;
	TextureDescription.CPUAccessFlags = 0;
	TextureDescription.MiscFlags = 0;

	if (nullptr != textureData)
	{
		D3D11_SUBRESOURCE_DATA data;
		data.pSysMem = textureData;
		data.SysMemPitch = width * 4;
		data.SysMemSlicePitch = 0;

		HRESULT hr = device->CreateTexture2D(&TextureDescription, &data, &texture);
		if (FAILED(hr)) {
			std::cerr << "CreateTexture2D do not work ( objekt )" << std::endl;
			return false;
		}
	}
	else
	{
		HRESULT hr = device->CreateTexture2D(&TextureDescription, nullptr, &texture);
		if (FAILED(hr)) {
			std::cerr << "CreateTexture2D do not work ( objekt ) nullptr" << std::endl;
			return false;
		}
	}
	return true;
}


bool ShaderResourceTextureD3D11::Initialize(ID3D11Device* device, bool ShaderRsvBool)
{

	if (ShaderRsvBool) {
		D3D11_SHADER_RESOURCE_VIEW_DESC ShadRes;
		ZeroMemory(&ShadRes, sizeof(ShadRes));
		ShadRes.Format = DXGI_FORMAT_R32G32B32A32_FLOAT;
		ShadRes.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
		ShadRes.Texture2D.MipLevels = 1;
		ShadRes.Texture2D.MostDetailedMip = 0;

		HRESULT hr = device->CreateShaderResourceView(texture, &ShadRes, &srv);
		if (FAILED(hr)) {
			std::cerr << "ShaderRecourceView do not work ( objekt )" << std::endl;
			return false;
		}
	}

	HRESULT hr = device->CreateShaderResourceView(texture, nullptr, &srv);
	if (FAILED(hr)) {
		std::cerr << "ShaderRecourceView do not work ( objekt )" << std::endl;
		return false;
	}
	
}

ID3D11ShaderResourceView* ShaderResourceTextureD3D11::GetSRV() const
{
	return srv;
}

ID3D11Texture2D* ShaderResourceTextureD3D11::GetTexture() const
{
	return texture;
}

bool ShaderResourceTextureD3D11::loadPicture(ID3D11Device* device, const char* pathToTextureFile)
{
	int width = 0, height = 0, channel = 0;
	unsigned char* picture = stbi_load(pathToTextureFile, &width, &height, &channel, 4);
	UploadingTexture(device, width, height, picture, DXGI_FORMAT_R8G8B8A8_UNORM, D3D11_USAGE_IMMUTABLE, D3D11_BIND_SHADER_RESOURCE);
	stbi_image_free(picture);
	Initialize(device, true);

	//maybe needed
	//Initialize(device, DXGI_FORMAT_R8G8B8A8_UNORM, D3D11_SRV_DIMENSION_TEXTURE2D);

	return true;
}

