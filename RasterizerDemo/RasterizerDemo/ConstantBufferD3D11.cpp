#include "ConstantBufferD3D11.h"

ConstantBufferD3D11::ConstantBufferD3D11(ID3D11Device* device, size_t byteSize, void* initialData,
	D3D11_USAGE usage, UINT bindFlags, UINT cpuAccesFlags)
{

	Initialize(device, byteSize, initialData, usage, bindFlags,cpuAccesFlags);
}

//Destructor

//Move construktor
ConstantBufferD3D11::ConstantBufferD3D11(ConstantBufferD3D11&& other) noexcept
{

	if (buffer != nullptr) {
		buffer->Release();
	}
	buffer = other.buffer;
	bufferSize = other.bufferSize;

	other.buffer = nullptr;
	other.bufferSize = 0.0f;
}

//Move assigment
ConstantBufferD3D11& ConstantBufferD3D11::operator=(ConstantBufferD3D11&& other) noexcept
{
	if (this == &other) {
		return *this;
	}
	if (buffer != nullptr) {
		buffer->Release();
	}
	buffer = other.buffer;
	bufferSize = other.bufferSize;

	other.buffer = nullptr;
	other.bufferSize = 0.0f;
}


bool ConstantBufferD3D11::Initialize(ID3D11Device* device, size_t byteSize, void* initialData, 
	D3D11_USAGE usage, UINT bindFlags, UINT cpuAccesFlags)
{
	bufferSize = byteSize;
	D3D11_BUFFER_DESC ConstantBuffer;
	ZeroMemory(&ConstantBuffer, sizeof(ConstantBuffer));
	ConstantBuffer.ByteWidth = byteSize;
	ConstantBuffer.Usage = usage;
	ConstantBuffer.BindFlags = bindFlags;
	ConstantBuffer.CPUAccessFlags = cpuAccesFlags;
	ConstantBuffer.MiscFlags = 0,
	ConstantBuffer.StructureByteStride = 0;

	D3D11_SUBRESOURCE_DATA data;
	ZeroMemory(&data, sizeof(data));
	data.pSysMem = &initialData;
	data.SysMemPitch = 0;
	data.SysMemSlicePitch = 0;
	
	HRESULT hr = device->CreateBuffer(&ConstantBuffer, &data, &buffer);
	if (FAILED(hr))
	{
		std::cerr << "The constantbuffer objekt to not work" << std::endl;
		return false;
	}

	return true;
}

size_t ConstantBufferD3D11::GetSize() const
{
	return bufferSize;
}   


ID3D11Buffer* ConstantBufferD3D11::GetBuffer() const
{
	return buffer.Get();
}

void ConstantBufferD3D11::SetBuffer(ID3D11Buffer* newBuffer)
{
    buffer = newBuffer;
}


void ConstantBufferD3D11::UpdateBuffer(ID3D11DeviceContext* context, void* data)
{
	D3D11_MAPPED_SUBRESOURCE MR;
	ZeroMemory(&MR, sizeof(D3D11_MAPPED_SUBRESOURCE));
	HRESULT hr = context->Map(buffer.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &MR);
	if (!FAILED(hr)) {
		CopyMemory(MR.pData, data, bufferSize);
		context->Unmap(buffer.Get(), 0);
	}

}

