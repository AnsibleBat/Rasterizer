#include "DepthBufferD3D11.h"

DepthBufferD3D11::DepthBufferD3D11(ID3D11Device* device, UINT width, UINT height, bool hasSRV)
{
	Initialize(device, width, height, hasSRV);
}

DepthBufferD3D11::~DepthBufferD3D11()
{
	texture->Release();
	srv->Release();
}

bool DepthBufferD3D11::Initialize(ID3D11Device* device, UINT width, UINT height, bool hasSRV, UINT arraySize)
{
	D3D11_TEXTURE2D_DESC textureDesc;
	textureDesc.Width = width;
	textureDesc.Height = height;
	textureDesc.MipLevels = 1;
	textureDesc.ArraySize = arraySize;
	textureDesc.Format = DXGI_FORMAT_D24_UNORM_S8_UINT;
	textureDesc.SampleDesc.Count = 1;
	textureDesc.SampleDesc.Quality = 0;
	textureDesc.Usage = D3D11_USAGE_DEFAULT;
	textureDesc.BindFlags = D3D11_BIND_DEPTH_STENCIL;
	textureDesc.BindFlags |= hasSRV ? D3D11_BIND_SHADER_RESOURCE : 0;
	textureDesc.CPUAccessFlags = 0;
	textureDesc.MiscFlags = 0;

	if (FAILED(device->CreateTexture2D(&textureDesc, nullptr, texture.GetAddressOf())))
	{
		std::cerr << "Failed to create depth stencil texture!" << std::endl;
		return false;
	}

	HRESULT hr = device->CreateDepthStencilView(texture.Get(), 0, depthStencilViews[0].GetAddressOf());
	return !(FAILED(hr));
}


// D3D11_TEX2D_ARRAY_DSV structure (d3d11.h). Fråga läraren om vi ska använda den istället
ID3D11DepthStencilView* DepthBufferD3D11::GetDSV(UINT arrayIndex) const
{
	for (int x = 0; x < depthStencilViews.size(); x++) {
		return depthStencilViews[arrayIndex].Get();
	}

}

ID3D11ShaderResourceView* DepthBufferD3D11::GetSRV() const
{
	return srv.Get();
}
