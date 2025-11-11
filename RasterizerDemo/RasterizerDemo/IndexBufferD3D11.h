#pragma once
#ifndef HeaderGuardForIndex
#define HeaderGuardForIndex


#include <cstdint>
#include <iostream>

#include <d3d11_4.h>

#include <wrl/client.h>
using Microsoft::WRL::ComPtr;
class IndexBufferD3D11
{
private:
	//ID3D11Buffer* buffer = nullptr;
    ComPtr<ID3D11Buffer> buffer;
	size_t nrOfIndices = 0;

public:
	IndexBufferD3D11() = default;
	IndexBufferD3D11(ID3D11Device* device, size_t nrOfIndicesInBuffer, uint32_t* indexData);
	~IndexBufferD3D11();
	IndexBufferD3D11(const IndexBufferD3D11& other) = delete;
	IndexBufferD3D11& operator=(const IndexBufferD3D11& other) = delete;
	IndexBufferD3D11(IndexBufferD3D11&& other) = delete;
	IndexBufferD3D11& operator=(IndexBufferD3D11&& other) = delete;

	bool Initialize(ID3D11Device* device, size_t nrOfIndicesInBuffer, uint32_t* indexData);

	size_t GetNrOfIndices() const;
	ID3D11Buffer* GetBuffer() const;
};

#endif