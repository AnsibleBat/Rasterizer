#pragma once
#ifndef HeaderGuardForConstant
#define HeaderGuardForConstant


#include <d3d11_4.h>
#include <iostream>

#include <wrl/client.h>
using Microsoft::WRL::ComPtr;

class ConstantBufferD3D11
{
private:
	//ID3D11Buffer* buffer = nullptr;
	size_t bufferSize = 0;

    ComPtr<ID3D11Buffer> buffer;

public:
	ConstantBufferD3D11() = default;
	ConstantBufferD3D11(ID3D11Device* device, size_t byteSize, void* initialData,
		D3D11_USAGE usage, UINT bindFlags, UINT cpuAccesFlags);
	~ConstantBufferD3D11() = default;
	ConstantBufferD3D11(const ConstantBufferD3D11& other) = delete;
	ConstantBufferD3D11& operator=(const ConstantBufferD3D11& other) = delete;
	ConstantBufferD3D11(ConstantBufferD3D11&& other) noexcept; // Move constructor
	ConstantBufferD3D11& operator=(ConstantBufferD3D11&& other) noexcept; // Move assignment operator

	bool Initialize(ID3D11Device* device, size_t byteSize, void* initialData, 
		D3D11_USAGE usage, UINT bindFlags, UINT cpuAccesFlags);

	size_t GetSize() const;
	ID3D11Buffer* GetBuffer() const;
    void SetBuffer(ID3D11Buffer* newBuffer);

	void UpdateBuffer(ID3D11DeviceContext* context, void* data);
};

#endif