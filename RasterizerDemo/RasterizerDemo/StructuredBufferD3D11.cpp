#include "StructuredBufferD3D11.h"

StructuredBufferD3D11::StructuredBufferD3D11(ID3D11Device* device, UINT sizeOfElement, size_t nrOfElementsInBuffer, void* bufferData, bool dynamic)
{
	Initialize(device, sizeOfElement, nrOfElementsInBuffer, bufferData, dynamic);
}

StructuredBufferD3D11::~StructuredBufferD3D11() {
	//buffer->Release();
	//srv->Release();
}

bool StructuredBufferD3D11::Initialize(ID3D11Device* device, UINT sizeOfElement, size_t nrOfElementsInBuffer, void* bufferData, bool dynamic)
{
	elementSize = sizeOfElement;
	nrOfElements = nrOfElementsInBuffer;

	D3D11_BUFFER_DESC StructuredBuffer;
	StructuredBuffer.ByteWidth = elementSize * nrOfElements;
	StructuredBuffer.Usage = dynamic ? D3D11_USAGE_DYNAMIC: D3D11_USAGE_IMMUTABLE;
	StructuredBuffer.BindFlags = D3D11_BIND_SHADER_RESOURCE | D3D11_BIND_UNORDERED_ACCESS; 
	StructuredBuffer.CPUAccessFlags = dynamic ? D3D11_CPU_ACCESS_WRITE: 0;
	StructuredBuffer.MiscFlags = D3D11_RESOURCE_MISC_BUFFER_STRUCTURED; 
	StructuredBuffer.StructureByteStride = sizeOfElement;
	HRESULT hr = S_OK;

	if (bufferData != nullptr)
	{
		D3D11_SUBRESOURCE_DATA data;
		data.pSysMem = bufferData;
		data.SysMemPitch = 0;
		data.SysMemSlicePitch = 0;
		hr = device->CreateBuffer(&StructuredBuffer, &data, &buffer);
	}
	else {
		hr = device->CreateBuffer(&StructuredBuffer, nullptr, &buffer);
	}

	if (FAILED(hr)) {
		throw std::runtime_error("StructuredBuffer can't get created");
	}
	return true;
}


void StructuredBufferD3D11::UpdateBuffer(ID3D11DeviceContext* context, void* data)
{
	D3D11_MAPPED_SUBRESOURCE MR;
	ZeroMemory(&MR, sizeof(D3D11_MAPPED_SUBRESOURCE));
	HRESULT hr = context->Map(buffer.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &MR);
	if (!FAILED(hr)) {
		CopyMemory(MR.pData, data, elementSize);
		context->Unmap(buffer.Get(), 0);
	}
}

UINT StructuredBufferD3D11::GetElementSize() const
{
	return elementSize;
}

size_t StructuredBufferD3D11::GetNrOfElements() const
{
	return nrOfElements;
}

ID3D11ShaderResourceView* StructuredBufferD3D11::GetSRV() const
{
	return srv.Get();
}


