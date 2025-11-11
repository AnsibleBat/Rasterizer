#include "SamplerD3D11.h"
SamplerD3D11::SamplerD3D11(ID3D11Device* device, D3D11_TEXTURE_ADDRESS_MODE adressMode, std::optional<std::array<float, 4>> borderColour)
{
	Initialize(device, adressMode, borderColour);
}

//SamplerD3D11::~SamplerD3D11()
//{
//    if(sampler != nullptr)
//	    sampler->Release();
//}

// for making the color be more realism and with detalj. 
bool SamplerD3D11::Initialize(ID3D11Device* device, D3D11_TEXTURE_ADDRESS_MODE adressMode, std::optional<std::array<float, 4>> borderColour)
{
	D3D11_SAMPLER_DESC Sa_D;
	Sa_D.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR;
	Sa_D.AddressU = adressMode;
	Sa_D.AddressV = adressMode;
	Sa_D.AddressW = adressMode;
	Sa_D.MipLODBias = 0.0f;
	Sa_D.MaxAnisotropy = 16;
	Sa_D.ComparisonFunc = D3D11_COMPARISON_ALWAYS;
	for (int x = 0; x < 4; x++)
	{
		if (borderColour.has_value()) {
			std::array<float, 4>& Color = borderColour.value();

			Sa_D.BorderColor[x] = Color[x];

		}
		else {
			Sa_D.BorderColor[x] = 0;
		}
	}
	Sa_D.MinLOD = 0;
	Sa_D.MaxLOD = D3D11_FLOAT32_MAX;

	HRESULT hr = device->CreateSamplerState(&Sa_D, &sampler);
	return !FAILED(hr);
}

ID3D11SamplerState* SamplerD3D11::GetSamplerState() const
{
	return sampler.Get();
}

