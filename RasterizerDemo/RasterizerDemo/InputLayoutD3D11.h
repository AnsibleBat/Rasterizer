#pragma once
#ifndef HeaderGuardForLayout
#define HeaderGuardForLayout

#include <string>
#include <vector>
#include <iostream>

#include <d3d11_4.h>

#include <wrl/client.h>
using Microsoft::WRL::ComPtr;

class InputLayoutD3D11
{
private:
	std::vector<std::string> semanticNames; // Needed to store the semantic names of the element descs
	std::vector<D3D11_INPUT_ELEMENT_DESC> elements;
	//ID3D11InputLayout* inputLayout = nullptr;
    ComPtr<ID3D11InputLayout> inputLayout;

public:
	InputLayoutD3D11() = default;
	~InputLayoutD3D11() = default;
	InputLayoutD3D11(const InputLayoutD3D11& other) = delete;
	InputLayoutD3D11& operator=(const InputLayoutD3D11& other) = delete;
	InputLayoutD3D11(InputLayoutD3D11&& other) = delete;
	InputLayoutD3D11& operator=(InputLayoutD3D11&& other) = delete;

    void AddInputElement(const std::string& semanticName, DXGI_FORMAT format, UINT num1 = 0, UINT num2 = 0);
	bool FinalizeInputLayout(ID3D11Device* device, const void* vsDataPtr, size_t vsDataSize);

	ID3D11InputLayout* GetInputLayout() const;
};

#endif