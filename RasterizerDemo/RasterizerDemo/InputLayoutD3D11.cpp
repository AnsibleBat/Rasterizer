#include "InputLayoutD3D11.h"

void InputLayoutD3D11::AddInputElement(const std::string& semanticName, DXGI_FORMAT format, UINT num1, UINT num2)
{
	D3D11_INPUT_ELEMENT_DESC AddNewElement;
	AddNewElement.SemanticName = semanticName.c_str();
	AddNewElement.SemanticIndex = 0;
	AddNewElement.Format = format;
	AddNewElement.InputSlot = 0;
	AddNewElement.AlignedByteOffset = D3D11_APPEND_ALIGNED_ELEMENT;
	AddNewElement.InputSlotClass = D3D11_INPUT_PER_VERTEX_DATA;
	AddNewElement.InstanceDataStepRate = 0;
	elements.push_back(AddNewElement);
	semanticNames.push_back(semanticName);
}

bool InputLayoutD3D11::FinalizeInputLayout(ID3D11Device* device, const void* vsDataPtr, size_t vsDataSize)
{

	HRESULT hr = device->CreateInputLayout(elements.data(), elements.size(), vsDataPtr, vsDataSize, inputLayout.GetAddressOf());
	if (FAILED(hr)) {
		std::cerr << "InputLayout objekt FinalizeInputLayout function do not work" << std::endl;
		return false;
	}
	return true;
}

ID3D11InputLayout* InputLayoutD3D11::GetInputLayout() const
{
	return inputLayout.Get();
}
