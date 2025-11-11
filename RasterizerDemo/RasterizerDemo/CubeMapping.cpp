#include "CubeMapping.h"

bool textureSrvRrv(ID3D11Device* device, TextureSrvRtv* textureSrvRtvCupeMapping)
{
    HRESULT hr;
    ZeroMemory(&hr, sizeof(hr));
    int side = 6;
    hr = textureSrvRtvCupeMapping->UploadingTexture(device, 576, 576, nullptr,
        DXGI_FORMAT_R8G8B8A8_UNORM, D3D11_USAGE_DEFAULT, D3D11_BIND_RENDER_TARGET | D3D11_BIND_SHADER_RESOURCE, side,
        D3D11_RESOURCE_MISC_TEXTURECUBE);
    if (FAILED(hr))
    {
        std::cerr << "Texture cupeMapping do not upload" << std::endl;
        return false;
    }

    ZeroMemory(&hr, sizeof(hr));
    hr = textureSrvRtvCupeMapping->UploadingRTV(device, true, nullptr, side, true,
        D3D11_RTV_DIMENSION_TEXTURE2DARRAY);
    if (FAILED(hr))
    {
        std::cerr << "RTV cupeMapping do not upload" << std::endl;
        return false;
    }

    ZeroMemory(&hr, sizeof(hr));
    ID3D11ShaderResourceView* cupeMappingNUll = nullptr;
    hr = textureSrvRtvCupeMapping->UploadingSRV(device, true, cupeMappingNUll,
        DXGI_FORMAT_R8G8B8A8_UNORM,D3D11_SRV_DIMENSION_TEXTURECUBE, true, side);
    if (FAILED(hr))
    {
        std::cerr << "SRV cupeMapping do not upload" << std::endl;
        return false;
    }
    return true;
}

bool textureDsv(ID3D11Device* device, TextureSrvRtv* textureDsvCupeMapping)
{
    HRESULT hr;
    hr = textureDsvCupeMapping->UploadingTexture(device, 576, 576, nullptr, DXGI_FORMAT_D24_UNORM_S8_UINT,
        D3D11_USAGE_DEFAULT, D3D11_BIND_DEPTH_STENCIL, 1, 0);

    if (FAILED(hr))
    {
        std::cerr << "Uploading the shadow mapping texture do not upload" << std::endl;
    }

    ZeroMemory(&hr, sizeof(hr));

    hr = textureDsvCupeMapping->UploadingDSV(device, false, 1, DXGI_FORMAT_D24_UNORM_S8_UINT,
        D3D11_DSV_DIMENSION_TEXTURE2DARRAY);
    if (FAILED(hr))
    {
        std::cerr << "Creating the depth stencil view failed" << std::endl;
        return false;
    }

    return true;
}

void CreatingViewport(D3D11_VIEWPORT& cupeMappingViewport, UINT width, UINT height)
{
    cupeMappingViewport.TopLeftX = 0;
    cupeMappingViewport.TopLeftY = 0;
    cupeMappingViewport.Width = static_cast<float>(width);
    cupeMappingViewport.Height = static_cast<float>(height);
    cupeMappingViewport.MinDepth = 0;
    cupeMappingViewport.MaxDepth = 1;
}

static bool LoadShaders(ID3D11Device* device, std::string& vShaderByteCode, ShaderD3D11* cupeMappingVshader,
    ShaderD3D11* cupeMappingVshaderTwo,ShaderD3D11* cupeMappingPshader, ShaderD3D11* cupeMappingPshaderTwo)
{
    HRESULT hr;

    hr = cupeMappingVshader->Initialize(device, ShaderType::VERTEX_SHADER, "CubeMappingVertexShader.cso", vShaderByteCode);
    if (FAILED(hr)) {
        std::cerr << "VertaxShader function calls" << std::endl;
        return false;
    }

    ZeroMemory(&hr, sizeof(hr));
    hr = cupeMappingPshader->Initialize(device, ShaderType::PIXEL_SHADER, "CubeMappingPixelShader.cso", vShaderByteCode);
    if (FAILED(hr)) {
        std::cerr << "pixelshader function calls" << std::endl;
        return false;
    }

    ZeroMemory(&hr, sizeof(hr));
    hr = cupeMappingVshaderTwo->Initialize(device, ShaderType::VERTEX_SHADER, "mirrorCubeMappingVertex.cso", vShaderByteCode);
    if (FAILED(hr)) {
        std::cerr << "vertexshader function calls" << std::endl;
        return false;
    }

    ZeroMemory(&hr, sizeof(hr));
    hr = cupeMappingPshaderTwo->Initialize(device, ShaderType::PIXEL_SHADER, "lightingCalulationForCubePixel.cso", vShaderByteCode);
    if (FAILED(hr)) {
        std::cerr << "pixelshaderCube function calls" << std::endl;
        return false;
    }

    return true;
}

bool InputLayoutCupeMapping(ID3D11Device* device, InputLayoutD3D11* inputLayoutCupeMapping, const std::string& vShaderByteCode)
{
    // The reason this done. For std::string do not get deletet from the memory. Beauase avoiding temporary calls 
    std::string pos = "POSITION";
    std::string nor = "NORMAL";
    std::string uv = "TEXCOORD";
    inputLayoutCupeMapping->AddInputElement(pos, DXGI_FORMAT_R32G32B32_FLOAT);
    inputLayoutCupeMapping->AddInputElement(nor, DXGI_FORMAT_R32G32B32_FLOAT);
    inputLayoutCupeMapping->AddInputElement(uv, DXGI_FORMAT_R32G32_FLOAT);

    HRESULT hr = inputLayoutCupeMapping->FinalizeInputLayout(device, vShaderByteCode.c_str(), vShaderByteCode.length());
    return !FAILED(hr);
}

bool samplerCubeSampler(ID3D11Device* device, SamplerD3D11* cubeMappingSampler)
{
    std::array<float, 4> Colour = { 0.0f, 0.0f, 0.0f, 0.0f };

    HRESULT hr = cubeMappingSampler->Initialize(device, D3D11_TEXTURE_ADDRESS_WRAP, Colour);
    return !FAILED(hr);
}

bool lightForCube(ID3D11Device* device, ConstantBufferD3D11* lightConstantCube, 
    ID3D11DeviceContext* immediateContext)
{
    HRESULT hr = S_OK;
    diffAmbiSpecPos lightInformation
    {
        {0.0f, 0.0f, 0.0f, 0.0f}, // specular color
        {0.0f, 0.0f, 0.0f, 0.0f}, // Ambient color
        {0.0f, 0.0f, 0.0f, 0.0f}, // Diffuse color
        lightInformation.lighting_pos, // position //same postion light calulcation 
        0.2f //k konstant
    };

    hr = lightConstantCube->Initialize(device, sizeof(diffAmbiSpecPos), &lightInformation,
        D3D11_USAGE_DYNAMIC, D3D11_BIND_CONSTANT_BUFFER, D3D11_CPU_ACCESS_WRITE);
    ZeroMemory(&hr, sizeof(hr));
    lightConstantCube->UpdateBuffer(immediateContext, &lightInformation);
    return !FAILED(hr);
}

bool CubeMapping(ID3D11Device* device, TextureSrvRtv* textureSrvRtvCupeMapping,
    TextureSrvRtv* textureDsvCupeMapping, D3D11_VIEWPORT& cupeMappingViewport,
    InputLayoutD3D11* inputLayoutCupeMapping, ShaderD3D11* cupeMappingVshader,
    ShaderD3D11* cupeMappingVshaderTwo, ShaderD3D11* cupeMappingPshader,
    SamplerD3D11* cubeMappingSampler,ShaderD3D11* cupeMappingPshaderTwo,
    ConstantBufferD3D11* lightConstantCube, ID3D11DeviceContext* immediateContext)
{
    std::string vShaderByteCode;

    if (!textureSrvRrv(device, textureSrvRtvCupeMapping))
    {
        std::cerr << "textureSrvRrv do not upload" << std::endl;
        return false;
    }
    if (!textureDsv(device, textureDsvCupeMapping))
    {
        std::cerr << "textureSrvRrv do not upload" << std::endl;
        return false;
    }

    CreatingViewport(cupeMappingViewport, 576, 576);

 
    if(!LoadShaders(device, vShaderByteCode, cupeMappingVshader,
        cupeMappingVshaderTwo,cupeMappingPshader, cupeMappingPshaderTwo))
    {
        std::cerr << "shader do not upload cubemapping" << std::endl;
        return false;
    }

    if (!InputLayoutCupeMapping(device, inputLayoutCupeMapping, vShaderByteCode))
    {
        std::cerr << "layoutParticle do not upload cubemapping" << std::endl;
        return false;
    }

    if(!samplerCubeSampler(device, cubeMappingSampler))
    {
        std::cerr << "sampler do not upload cubemapping" << std::endl;
        return false;
    }

    if (!lightForCube(device, lightConstantCube, immediateContext))
    {
        std::cerr << "lightConstant do not upload cubemapping" << std::endl;
        return false;
    }
}
