#include "IndexBufferD3D11.h"

IndexBufferD3D11::IndexBufferD3D11(ID3D11Device* device, size_t nrOfIndicesInBuffer, uint32_t* indexData)
{
	Initialize(device, nrOfIndicesInBuffer, indexData);
}

IndexBufferD3D11::~IndexBufferD3D11()
{
    //if (buffer != nullptr)
    //{
	   // buffer->Release();
    //}
}

bool IndexBufferD3D11::Initialize(ID3D11Device* device, size_t nrOfIndicesInBuffer, uint32_t* indexData)
{
	nrOfIndices = nrOfIndicesInBuffer;
	D3D11_BUFFER_DESC BufferDesc;
	BufferDesc.Usage = D3D11_USAGE_DEFAULT;
	BufferDesc.ByteWidth = sizeof(int32_t) * nrOfIndicesInBuffer;
	BufferDesc.BindFlags = D3D11_BIND_INDEX_BUFFER;
	BufferDesc.StructureByteStride = 0;
	BufferDesc.CPUAccessFlags = 0;
	BufferDesc.MiscFlags = 0;

	D3D11_SUBRESOURCE_DATA data;
	data.pSysMem = indexData;
	data.SysMemPitch = 0;
	data.SysMemSlicePitch = 0;

	HRESULT hr = device->CreateBuffer(&BufferDesc, &data, buffer.GetAddressOf());
	if(FAILED(hr))
	{
		std::cerr << "the index buffer do not work in the objekt" << std::endl;
		return false;
	}
	return true;

}

size_t IndexBufferD3D11::GetNrOfIndices() const
{
	return nrOfIndices;
}

ID3D11Buffer* IndexBufferD3D11::GetBuffer() const
{
	return buffer.Get();
}
