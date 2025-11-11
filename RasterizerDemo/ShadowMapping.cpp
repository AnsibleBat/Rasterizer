#include "ShadowMapping.h"

bool ShadowMappingTextureDsvSrv(ID3D11Device* device, SpotLightCollectionD3D11* shadowTextureSrvDsv)
{
	HRESULT hr = shadowTextureSrvDsv->ShadowMappingTextureDsvSrv(device);
	if (FAILED(hr))
	{
		std::cerr << "Uploading the shadow mapping srv do not upload" << std::endl;
	}
	return true;
}

void ShadowSetViewport(D3D11_VIEWPORT& shadowViewport, UINT width, UINT height)
{
	shadowViewport.TopLeftX = 0;
	shadowViewport.TopLeftY = 0;
	shadowViewport.Width = 1024.0f;
	shadowViewport.Height = 1024.0f;
	shadowViewport.MinDepth = 0;
	shadowViewport.MaxDepth = 1;
}

bool ShadowSampler(ID3D11Device* device, SamplerD3D11* shadowSamplerState)
{
	std::array<float, 4> Colour = { 1.0f, 1.0f, 1.0f, 1.0f };

	HRESULT hr = shadowSamplerState->Initialize(device, D3D11_TEXTURE_ADDRESS_BORDER, Colour);
	return !FAILED(hr);
}

static bool LoadShaders(ID3D11Device* device, std::string& vShaderByteCode, ShaderD3D11* shadowPshader,
    ShaderD3D11* shadowVshader)
{
    HRESULT hr;

    hr = shadowPshader->Initialize(device, ShaderType::PIXEL_SHADER, "shadowPixel.cso", vShaderByteCode);
    if (FAILED(hr)) {
        std::cerr << "VertaxShader function calls" << std::endl;
        return false;
    }

    ZeroMemory(&hr, sizeof(hr));
    hr = shadowVshader->Initialize(device, ShaderType::VERTEX_SHADER, "shadowVertex.cso", vShaderByteCode);
    if (FAILED(hr)) {
        std::cerr << "vertexshader function calls" << std::endl;
        return false;
    }

    return true;
}

bool InputLayoutShadow(ID3D11Device* device, InputLayoutD3D11* shadowInputLayout, const std::string& vShaderByteCode)
{
    // The reason this done. For std::string do not get deletet from the memory. Beauase avoiding temporary calls 
    std::string pos = "POSITION";
    std::string nor = "NORMAL";
    std::string uv = "TEXCOORD";
    shadowInputLayout->AddInputElement(pos, DXGI_FORMAT_R32G32B32_FLOAT);
    shadowInputLayout->AddInputElement(nor, DXGI_FORMAT_R32G32B32_FLOAT);
    shadowInputLayout->AddInputElement(uv, DXGI_FORMAT_R32G32_FLOAT);

    HRESULT hr = shadowInputLayout->FinalizeInputLayout(device, vShaderByteCode.c_str(), vShaderByteCode.length());
    return !FAILED(hr);
}

bool ShadowMapping(ID3D11Device* device, SpotLightCollectionD3D11* shadowTextureSrvDsv,
	D3D11_VIEWPORT& shadowViewport, const UINT WIDTH, const UINT HEIGHT,
	SamplerD3D11* shadowSamplerState, ShaderD3D11* shadowPshader,
    ShaderD3D11* shadowVshader, InputLayoutD3D11* shadowInputLayout)
{
    std::string vShaderByteCode;
	if (!ShadowMappingTextureDsvSrv(device, shadowTextureSrvDsv))
	{
		std::cerr << " Shadow mapping ShadowMappingTextureDsvSrv have Failed" << std::endl;
		return false;
	}

	ShadowSetViewport(shadowViewport, WIDTH, HEIGHT);
	
	if(!ShadowSampler(device, shadowSamplerState))
	{
		std::cerr << "Error creating SamPler!" << std::endl;
		return false;
	}

    if (!LoadShaders(device, vShaderByteCode, shadowPshader, shadowVshader)) {
        std::cerr << "Error creating shaderloader for Particlesystem function" << std::endl;
        return false;
    }

    if (!InputLayoutShadow(device, shadowInputLayout, vShaderByteCode)) {
        std::cerr << "Error creating inputLayout particlesystem function" << std::endl;
        return false;
    }

	return true;
}