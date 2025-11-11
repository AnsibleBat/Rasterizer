#include "TextureHelper.h"

//LOOK AT THIS. FOR SHADOW MAPPING
//DO TO


bool LoadTexture(ID3D11Device* device, TextureSrvRtv* LoadPicture) {
	HRESULT hr;
	hr = LoadPicture->loadPicture(device, "R.jpg");
	ZeroMemory(&hr, sizeof(hr));
	ID3D11ShaderResourceView* srv = nullptr;
	hr = LoadPicture->UploadingSRV(device, true, srv, DXGI_FORMAT_R8G8B8A8_UNORM,
        D3D11_SRV_DIMENSION_TEXTURE2D, false, 1);
    
	return !FAILED(hr);
}

bool CreatingSamPler(ID3D11Device* device, SamplerD3D11* samplerState) {

	std::array<float, 4> Colour = { 0.0f, 0.0f, 0.0f, 0.0f };

	HRESULT hr = samplerState->Initialize(device, D3D11_TEXTURE_ADDRESS_WRAP, Colour);
	return !FAILED(hr);
}

bool GbufferFunction(ID3D11Device* device, TextureSrvRtv* TSR) {

	UINT BindRTVanadSRV = D3D11_BIND_SHADER_RESOURCE | D3D11_BIND_RENDER_TARGET;

	HRESULT hr = TSR->UploadingTexture(device, 1024, 576, nullptr,
		DXGI_FORMAT_R32G32B32A32_FLOAT, D3D11_USAGE_DEFAULT, BindRTVanadSRV, 1,0);
	if (FAILED(hr))
	{
		return false;
	}

	ZeroMemory(&hr, sizeof(hr));
	hr = TSR->UploadingRTV(device, false, nullptr, 1, false, D3D11_RTV_DIMENSION_TEXTURE2D);
	if (FAILED(hr))
	{
		return false;
	}

	ZeroMemory(&hr, sizeof(hr));
	ID3D11ShaderResourceView* srvNullptr = nullptr;
	hr = TSR->UploadingSRV(device, false, srvNullptr, DXGI_FORMAT_R8G8B8A8_UNORM,
		D3D11_SRV_DIMENSION_TEXTURE2D, false, 1);
	if (FAILED(hr))
	{
		return false;
	}

	return !FAILED(hr);
}

//bool StructuredbufferLight(ID3D11Device* device, ID3D11DeviceContext* immediateContext, SpotLightCollectionD3D11* lightSource)
//{
//	SpotLightData SLD;
//	HRESULT hr;
//    for (int x = 0; x < 1; x++)
//    {
//        SLD.perLightInfo.push_back
//        (
//            {
//                {1.0f, 1.0f, 1.0f },
//                0.0f,
//                1.0f,
//                200.0f,
//                100.0f,
//                0.1f,
//                {0.0f, 5.0f, 0.0f},
//            }
//        );
//
//        hr = lightSource->Initialize(device, immediateContext, SLD, x);
//    }
//	return !FAILED(hr);
//}

bool TheTextureVariabels(ID3D11Device* device, SamplerD3D11* samplerState,TextureSrvRtv* LoadPicture)
{
	if (!LoadTexture(device, LoadPicture)) {
		std::cerr << "Error creating texture!" << std::endl;
		return false;
	}

	if (!CreatingSamPler(device, samplerState)) {
		std::cerr << "Error creating SamPler!" << std::endl;
		return false;
	}

	//if (!StructuredbufferLight(device, immediateContext, lightSource)) {
	//	std::cerr << "Error creating LightSource!" << std::endl;
	//	return false;
	//}

	return true;
}