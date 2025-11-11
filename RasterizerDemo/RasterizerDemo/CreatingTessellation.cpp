#include "CreatingTessellation.h"

bool LoadShaders(ID3D11Device* device, std::string& vShaderByteCode, ShaderD3D11* tesseletationHshader,
    ShaderD3D11* tesseletationDshader)
{
    HRESULT hr;


    hr = tesseletationHshader->Initialize(device, ShaderType::HULL_SHADER, "TessellationHullShader.cso", vShaderByteCode);
    if (FAILED(hr)) {
        std::cerr << "HullShader function calls" << std::endl;
        return false;
    }

    hr = tesseletationDshader->Initialize(device, ShaderType::DOMAIN_SHADER, "TessellationDomainShader.cso", vShaderByteCode);
    if (FAILED(hr)) {
        std::cerr << "DomainShader function calls" << std::endl;
        return false;
    }
    return !FAILED(hr);
}

//bool InputLayoutTessellation(ID3D11Device* device, InputLayoutD3D11* inputLayoutCupeMapping, const std::string& vShaderByteCode)
//{
//    // The reason this done. For std::string do not get deletet from the memory. Beauase avoiding temporary calls 
//    std::string pos = "POSITION";
//    std::string nor = "NORMAL";
//    std::string uv = "TEXCOORD";
//    inputLayoutCupeMapping->AddInputElement(pos, DXGI_FORMAT_R32G32B32_FLOAT);
//    inputLayoutCupeMapping->AddInputElement(nor, DXGI_FORMAT_R32G32B32_FLOAT);
//    inputLayoutCupeMapping->AddInputElement(uv, DXGI_FORMAT_R32G32_FLOAT);
//
//    HRESULT hr = inputLayoutCupeMapping->FinalizeInputLayout(device, vShaderByteCode.c_str(), vShaderByteCode.length());
//    return !FAILED(hr);
//}

bool rasterizerState(ID3D11Device* device, ID3D11RasterizerState*& rasterState)
{
    D3D11_RASTERIZER_DESC rs;
    rs.AntialiasedLineEnable = false;
    rs.CullMode = D3D11_CULL_BACK;
    rs.DepthClipEnable = true;
    rs.DepthBias = 0;
    rs.DepthBiasClamp = 0.0f;
    rs.FillMode = D3D11_FILL_WIREFRAME;
    rs.FrontCounterClockwise = false;
    rs.MultisampleEnable = false;
    rs.ScissorEnable = false;
    rs.SlopeScaledDepthBias = 0.0f;
    
    HRESULT hr = device->CreateRasterizerState(&rs,&rasterState);
    return !FAILED(hr);
}

bool Tessellation(ID3D11Device* device, ShaderD3D11* tesseletationHshader,
    ShaderD3D11* tesseletationDshader,InputLayoutD3D11* inputLayoutTessellation,
    ID3D11RasterizerState*& rasterState)
{
	std::string vShaderByteCode;

    if (!LoadShaders(device, vShaderByteCode, tesseletationHshader,
        tesseletationDshader))
    {
        std::cerr << "shader do not upload tesselation" << std::endl;
        return false;
    }

    //if (!InputLayoutTessellation(device, inputLayoutTessellation, vShaderByteCode))
    //{
    //    std::cerr << "layoutParticle do not upload tesselation" << std::endl;
    //    return false;
    //}

    if (!rasterizerState(device, rasterState))
    {
        std::cerr << "rasterizerState do not upload tesselation" << std::endl;
        return false;
    }
}