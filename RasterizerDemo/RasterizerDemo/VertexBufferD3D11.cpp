#include "VertexBufferD3D11.h"
VertexBufferD3D11::VertexBufferD3D11(ID3D11Device* device, UINT sizeOfVertex, UINT nrOfVerticesInBuffer, void* vertexData)
{
	Initialize(device, sizeOfVertex, nrOfVerticesInBuffer, vertexData);
}

VertexBufferD3D11::~VertexBufferD3D11()
{
    //if (nullptr != buffer)
    //{
	   // buffer->Release();
    //}
}

bool VertexBufferD3D11::Initialize(ID3D11Device* device, UINT sizeOfVertex, UINT nrOfVerticesInBuffer, void* vertexData)
{
	nrOfVertices = nrOfVerticesInBuffer;
	vertexSize = sizeOfVertex;

	D3D11_BUFFER_DESC bufferDesc;
	bufferDesc.ByteWidth = vertexSize * nrOfVerticesInBuffer;
	bufferDesc.Usage = D3D11_USAGE_IMMUTABLE;
	bufferDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
	bufferDesc.CPUAccessFlags = 0;
	bufferDesc.MiscFlags = 0;
	bufferDesc.StructureByteStride = 0;

	D3D11_SUBRESOURCE_DATA data;
	data.pSysMem = vertexData;
	data.SysMemPitch = 0;
	data.SysMemSlicePitch = 0;

	HRESULT hr = device->CreateBuffer(&bufferDesc, &data, buffer.GetAddressOf());
	if (FAILED(hr))
	{
		std::cerr << "the vertax objekt do not work" << std::endl;
		return false;
	}

	return true;

}

UINT VertexBufferD3D11::GetNrOfVertices() const
{
	return nrOfVertices;
}

UINT VertexBufferD3D11::GetVertexSize() const
{
	return vertexSize;
}

ID3D11Buffer* VertexBufferD3D11::GetBuffer() const
{
	return buffer.Get();
}



