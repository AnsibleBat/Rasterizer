#include "ShaderD3D11.h"

ShaderD3D11::~ShaderD3D11()
{
    switch (type)
    {
        case ShaderType::VERTEX_SHADER:
        {
            if (shader.vertex != nullptr)
                shader.vertex->Release();
            break;

        }
        case ShaderType::PIXEL_SHADER:
        {
            if (shader.pixel != nullptr)
                shader.pixel->Release();
            break;
        }
        case ShaderType::HULL_SHADER:
        {
            if (shader.hull != nullptr)
                shader.hull->Release();
            break;
        }
        case ShaderType::GEOMETRY_SHADER:
        {
            if (shader.geometry != nullptr)
                shader.geometry->Release();
            break;
        }
        case ShaderType::DOMAIN_SHADER:
        {
            if (shader.domain != nullptr)
                shader.domain->Release();
            break;
        }
        case ShaderType::COMPUTE_SHADER:
        {
            if (shader.compute != nullptr)
                shader.compute->Release();
            break;
        }
    }

    if (shaderBlob != nullptr)
        shaderBlob->Release();
}

ShaderD3D11::ShaderD3D11(ID3D11Device* device, ShaderType shaderType, const void* dataPtr, size_t dataSize)
{
	Initialize(device, shaderType, dataPtr, dataSize);
}

ShaderD3D11::ShaderD3D11(ID3D11Device* device, ShaderType shaderType, const char* csoPath, std::string& vShaderByteCode)
{
	Initialize(device, shaderType, csoPath, vShaderByteCode);
}

bool ShaderD3D11::Initialize(ID3D11Device* device, ShaderType shaderType, const void* dataPtr, size_t dataSize)
{
	switch (shaderType)
	{
		case ShaderType::VERTEX_SHADER:
		{
			HRESULT hr = device->CreateVertexShader(dataPtr, dataSize, nullptr, &shader.vertex);
			if (FAILED(hr))
			{
				std::cerr << "the VertaxShader do not work in the objekt" << std::endl;
				return false;
			}
			break;
		}
		case ShaderType::HULL_SHADER:
		{
			HRESULT hr = device->CreateHullShader(dataPtr, dataSize, nullptr, &shader.hull);
			if (FAILED(hr))
			{
				std::cerr << "the HullShader do not work in the objekt" << std::endl;
				return false;
			}
			break;
		}
		case ShaderType::DOMAIN_SHADER:
		{
			HRESULT hr = device->CreateDomainShader(dataPtr, dataSize, nullptr, &shader.domain);
			if (FAILED(hr))
			{
				std::cerr << "the DomainShader do not work in the objekt" << std::endl;
				return false;
			}
			break;
		}
		case ShaderType::GEOMETRY_SHADER:
		{
			HRESULT hr = device->CreateGeometryShader(dataPtr, dataSize, nullptr, &shader.geometry);
			if (FAILED(hr))
			{
				std::cerr << "the GeometryShader do not work in the objekt" << std::endl;
				return false;
			}
			break;
		}
		case ShaderType::PIXEL_SHADER:
		{
			HRESULT hr = device->CreatePixelShader(dataPtr, dataSize, nullptr, &shader.pixel);
			if (FAILED(hr))
			{
				std::cerr << "the PixelShader do not work in the objekt" << std::endl;
				return false;
			}
			break;
		}
		case ShaderType::COMPUTE_SHADER:
		{
			HRESULT hr = device->CreateComputeShader(dataPtr, dataSize, nullptr, &shader.compute);
			if (FAILED(hr))
			{
				std::cerr << "the ComputeShader do not work in the objekt" << std::endl;
				return false;
			}
			break;
		}
		default:
		{
			break;
		}
	}
	return true;
}

bool ShaderD3D11::Initialize(ID3D11Device* device, ShaderType shaderType, const char* csoPath, std::string& vShaderByteCode)
{
	std::string ShaderData;
	std::ifstream Reader;
	//read in binary. open and seek directly after end opening
	Reader.open(csoPath, std::ios::binary | std::ios::ate);
	if (!Reader.is_open()) {
		std::cerr << "the file could not be open" << std::endl;
		return false;
	}

	//find the length of the file
	Reader.seekg(0, std::ios::end);
	ShaderData.reserve(static_cast<unsigned int>(Reader.tellg()));
	Reader.seekg(0, std::ios::beg);

	//read the file 
	ShaderData.assign((std::istreambuf_iterator<char>(Reader)),
		std::istreambuf_iterator<char>());


	switch (shaderType)
	{
		case ShaderType::VERTEX_SHADER:
		{
			HRESULT hr = Initialize(device, shaderType, ShaderData.c_str(), ShaderData.length());
			if (FAILED(hr))
			{
				std::cerr << "the VertaxShader ( Initialize ) do not work in the objekt" << std::endl;
				return false;
			}
			vShaderByteCode = ShaderData;
			ShaderData.clear();
			Reader.close();
			break;
		}
		case ShaderType::HULL_SHADER:
		{
			HRESULT hr = Initialize(device, shaderType, ShaderData.c_str(), ShaderData.length());
			if (FAILED(hr))
			{
				std::cerr << "the HullShader ( Initialize ) do not work in the objekt" << std::endl;
				return false;
			}
			ShaderData.clear();
			Reader.close();
			break;
		}
		case ShaderType::DOMAIN_SHADER:
		{
			HRESULT hr = Initialize(device, shaderType, ShaderData.c_str(), ShaderData.length());
			if (FAILED(hr))
			{
				std::cerr << "the DomainShader ( Initialize ) do not work in the objekt" << std::endl;
				return false;
			}
			break;
		}
		case ShaderType::GEOMETRY_SHADER:
		{
			HRESULT hr = Initialize(device, shaderType, ShaderData.c_str(), ShaderData.length());
			if (FAILED(hr))
			{
				std::cerr << "the GeometryShader ( Initialize ) do not work in the objekt" << std::endl;
				return false;
			}
			ShaderData.clear();
			Reader.close();
			break;
		}
		case ShaderType::PIXEL_SHADER:
		{
			HRESULT hr = Initialize(device, shaderType, ShaderData.c_str(), ShaderData.length());
			if (FAILED(hr))
			{
				std::cerr << "the PixelShader ( Initialize ) do not work in the objekt" << std::endl;
				return false;
			}
			ShaderData.clear();
			Reader.close();
			break;
		}
		case ShaderType::COMPUTE_SHADER:
		{
			HRESULT hr = Initialize(device, shaderType, ShaderData.c_str(), ShaderData.length());
			if (FAILED(hr))
			{
				std::cerr << "the ComputeShader ( Initialize ) do not work in the objekt" << std::endl;
				return false;
			}
			ShaderData.clear();
			Reader.close();
			break;
		}
		default:
		{
			break;
		}
	}
	return true;
}

//const void* ShaderD3D11::GetShaderByteData() const
//{
//	
//	return shaderBlob->GetBufferPointer();
//}
//
//size_t ShaderD3D11::GetShaderByteSize() const
//{
//	return shaderBlob->GetBufferSize();
//}

void ShaderD3D11::BindShader(ID3D11DeviceContext* context, ShaderType shaderType) const
{
	switch (shaderType)
	{
		case ShaderType::VERTEX_SHADER:
		{
			context->VSSetShader(shader.vertex, nullptr, 0);
			break;
		}
		case ShaderType::HULL_SHADER:
		{
			context->HSSetShader(shader.hull, nullptr, 0);
			break;
		}
		case ShaderType::DOMAIN_SHADER:
		{
			context->DSSetShader(shader.domain, nullptr, 0);
			break;
		}
		case ShaderType::GEOMETRY_SHADER:
		{
			context->GSSetShader(shader.geometry, nullptr, 0);
			break;
		}
		case ShaderType::PIXEL_SHADER:
		{
			context->PSSetShader(shader.pixel, nullptr, 0);
			break;
		}
		case ShaderType::COMPUTE_SHADER:
		{
			context->CSSetShader(shader.compute, nullptr, 0);
			break;
		}
		default:
		{
			break;
		}
	}
}
