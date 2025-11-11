#include "PipelineHelper.h"
bool LoadShaders(ID3D11Device* device, std::string& vShaderByteCode, ShaderD3D11* vshader, ShaderD3D11* pshader, ShaderD3D11* cshader)
{
    HRESULT hr;

    hr = vshader->Initialize(device, ShaderType::VERTEX_SHADER, "VertexShader.cso", vShaderByteCode);
	if (FAILED(hr)) {
		std::cerr << "VertaxShader function calls" << std::endl;
		return false;
	}
    ZeroMemory(&hr, sizeof(hr));
	hr = pshader->Initialize(device, ShaderType::PIXEL_SHADER, "PixelShader.cso", vShaderByteCode);
	if (FAILED(hr)) {
		std::cerr << "PixelShader function calls" << std::endl;
		return false;
	}
    ZeroMemory(&hr, sizeof(hr));
	hr = cshader->Initialize(device, ShaderType::COMPUTE_SHADER, "ComputeDeferredRendering.cso", vShaderByteCode);
	if (FAILED(hr)) {
		std::cerr << "ComuteShader function calls" << std::endl;
		return false;
	}
	return true;
}

bool CreateInputLayout(ID3D11Device* device, InputLayoutD3D11* InputLayout, const std::string& vShaderByteCode)
{
	// The reason this done. For std::string do not get deletet from the memory. Beauase avoiding temporary calls 
	std::string pos = "POSITION";
	std::string nor = "NORMAL";
	std::string uv = "TEXCOORD";
    std::string instanceID = "InstanceID";
	InputLayout->AddInputElement(pos, DXGI_FORMAT_R32G32B32_FLOAT);
	InputLayout->AddInputElement(nor, DXGI_FORMAT_R32G32B32_FLOAT);
	InputLayout->AddInputElement(uv, DXGI_FORMAT_R32G32_FLOAT);

    InputLayout->AddInputElement(instanceID, DXGI_FORMAT_R32_UINT, 1, 1);

	HRESULT hr = InputLayout->FinalizeInputLayout(device, vShaderByteCode.c_str(), vShaderByteCode.length());
	return !FAILED(hr);
}

bool SetupPipeline(ID3D11Device* device, ShaderD3D11* vshader, ShaderD3D11* pshader,
	InputLayoutD3D11* inputLayout, ShaderD3D11* cshader)
{
	std::string vShaderByteCode;

	if (!LoadShaders(device, vShaderByteCode, vshader, pshader, cshader))
	{
		std::cerr << "Error loading shaders!" << std::endl;
		return false;
	}

	if (!CreateInputLayout(device, inputLayout, vShaderByteCode))
	{
		std::cerr << "Error creating input layout!" << std::endl;
		return false;
	}

	return true;
}