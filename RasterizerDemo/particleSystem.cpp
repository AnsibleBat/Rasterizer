#include "particleSystem.h"
bool particleSystemFunction(ID3D11Device* device, ParticleSystem* particleStruduredSrvUav,
    ID3D11DeviceContext* context)
{
    HRESULT hr;


    srand(time(0));
    float x = -10.0f;
    float y = -2.0f;
    float z = -30.0f;
    for (int q = 0; q <= 100; q++)
    {
        particleStruduredSrvUav->ParTicle.push_back({ { x, y, z}, { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f });
        
        x += 5.0f;
        y += 1.0f;
        if (x == 10 && y == 2)
        {
            z += 1.0f;
            x = -10.0f;
            y = -2.0f;
        }
    }


	hr = particleStruduredSrvUav->Uploadstructured(device, sizeof(particleStruduredSrvUav->ParTicle[0]),
	particleStruduredSrvUav->ParTicle.size(), particleStruduredSrvUav->ParTicle.data(), true, true);
	if (FAILED(hr)) {
		std::cerr << "stuctured do not work inside TextureHelper" << std::endl;
		return false;
	}

	ZeroMemory(&hr, sizeof(hr));
	hr = particleStruduredSrvUav->UploadSRV(device);
	if (FAILED(hr)) {
		std::cerr << "SRV do not work inside TextureHelper" << std::endl;
		return false;
	}

	ZeroMemory(&hr, sizeof(hr));
	hr = particleStruduredSrvUav->UploadUAV(device);
	if (FAILED(hr)) {
		std::cerr << "UAV do not work inside TextureHelper" << std::endl;
		return false;
	}
	return (!FAILED(hr));
}

bool LoadShaders(ID3D11Device* device, std::string& vShaderByteCode, ShaderD3D11* vshaderParticle,
	ShaderD3D11* pshaderParticle, ShaderD3D11* cshaderParticle, ShaderD3D11* gshaderParticle)
{
	HRESULT hr;

	hr = vshaderParticle->Initialize(device, ShaderType::VERTEX_SHADER, "ParticleSystemVertax.cso", vShaderByteCode);
	if (FAILED(hr)) {
		std::cerr << "VertaxShader function calls" << std::endl;
		return false;
	}

	ZeroMemory(&hr, sizeof(hr));
	hr = gshaderParticle->Initialize(device, ShaderType::GEOMETRY_SHADER, "ParticleSystemGeometryShader.cso", vShaderByteCode);
	if (FAILED(hr)) {
		std::cerr << "ComuteShader function calls" << std::endl;
		return false;
	}

	ZeroMemory(&hr, sizeof(hr));
	hr = pshaderParticle->Initialize(device, ShaderType::PIXEL_SHADER, "particleSystemPixelShader.cso", vShaderByteCode);
	if (FAILED(hr)) {
		std::cerr << "PixelShader function calls" << std::endl;
		return false;
	}

	ZeroMemory(&hr, sizeof(hr));
	hr = cshaderParticle->Initialize(device, ShaderType::COMPUTE_SHADER, "ParticleSystemConstant.cso", vShaderByteCode);
	if (FAILED(hr)) {
		std::cerr << "ComuteShader function calls" << std::endl;
		return false;
	}
	return true;
}

bool InputLayoutParticle(ID3D11Device* device, InputLayoutD3D11* inputLayoutParticle, const std::string& vShaderByteCode)
{
	// The reason this done. For std::string do not get deletet from the memory. Beauase avoiding temporary calls 
	std::string pos = "POSITION";
	std::string nor = "NORMAL";
	std::string uv = "TEXCOORD";
	inputLayoutParticle->AddInputElement(pos, DXGI_FORMAT_R32G32B32_FLOAT);
	inputLayoutParticle->AddInputElement(nor, DXGI_FORMAT_R32G32B32_FLOAT);
	inputLayoutParticle->AddInputElement(uv, DXGI_FORMAT_R32G32_FLOAT);


	HRESULT hr = inputLayoutParticle->FinalizeInputLayout(device, vShaderByteCode.c_str(), vShaderByteCode.length());
	return !FAILED(hr);
}



bool particleSystem(ID3D11Device* device, ParticleSystem* particleStruduredSrvUav,
	ShaderD3D11* vshaderParticle, ShaderD3D11* pshaderParticle,ShaderD3D11* cshaderParticle,
	ShaderD3D11* gshaderParticle, TextureSrvRtv* particleTextureRtv, 
	InputLayoutD3D11* inputLayoutParticle, ID3D11DeviceContext* context)
{
	std::string vShaderByteCode;
	if (!particleSystemFunction(device, particleStruduredSrvUav, context)) {
		std::cerr << "Error creating Particlesystem function" << std::endl;
		return false;
	}

	//CameraConstantBuffers(device, camParticle, CameraBUfferParticle);

	if (!LoadShaders(device, vShaderByteCode, vshaderParticle,pshaderParticle,
		cshaderParticle, gshaderParticle)) {
		std::cerr << "Error creating shaderloader for Particlesystem function" << std::endl;
		return false;
	}

	if (!InputLayoutParticle(device, inputLayoutParticle, vShaderByteCode)) {
		std::cerr << "Error creating inputLayout particlesystem function" << std::endl;
		return false;
	}

}

