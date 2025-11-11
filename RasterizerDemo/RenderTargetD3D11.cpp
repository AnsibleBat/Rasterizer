#include "RenderTargetD3D11.h"

RenderTargetD3D11::~RenderTargetD3D11()
{
	texture->Release();
	rtv->Release();
}

bool RenderTargetD3D11::Initialize(ID3D11Device* device, bool BoolRtv, UINT width, UINT height, void* textureData, DXGI_FORMAT format, D3D11_USAGE usage, UINT BindFlags)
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

	if (BoolRtv)
	{
		D3D11_RENDER_TARGET_VIEW_DESC  DRTVD;
		ZeroMemory(&DRTVD, sizeof(DRTVD));
		DRTVD.Format = DXGI_FORMAT_R32G32B32A32_FLOAT;
		DRTVD.ViewDimension = D3D11_RTV_DIMENSION_TEXTURE2D;
		DRTVD.Texture2DArray.MipSlice = 0;

		HRESULT hr = device->CreateRenderTargetView(texture, &DRTVD, &rtv);
		if (FAILED(hr)) {
			std::cerr << "can't not create RenderTargetView" << std::endl;
			return false;
		}
	}else
	{
		HRESULT hr = device->CreateRenderTargetView(texture, nullptr, &rtv);
		if (FAILED(hr)) {
			std::cerr << "can't not create RenderTargetView (else section)" << std::endl;
			return false;
		}
	}
	return true;

}

//bool RenderTargetD3D11::UploadTextureToRTV(ID3D11Device* device, UINT width, UINT height, DXGI_FORMAT format/*, bool hasSRV*/) {
//	this->srv.UploadingTexture(device, width, height, nullptr, DXGI_FORMAT_R8G8B8A8_UNORM, D3D11_USAGE_IMMUTABLE, D3D11_BIND_SHADER_RESOURCE);
//	Initialize(device, true);
//	return true;
//}


ID3D11RenderTargetView* RenderTargetD3D11::GetRTV() const
{
	return rtv;
}

ID3D11ShaderResourceView* RenderTargetD3D11::GetSRV() const
{
	return srv.GetSRV();
}
