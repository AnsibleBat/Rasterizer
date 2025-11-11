#include "ParticleSystemObjekt.h"

ParticleSystem::ParticleSystem(ID3D11Device* device, UINT sizeOfElement, size_t nrOfElementsInBuffer, void* bufferData, bool dynamic, bool HasUAV)
{
	Uploadstructured(device, sizeOfElement, nrOfElementsInBuffer, bufferData, dynamic, HasUAV);
	UploadSRV(device);
	UploadUAV(device);
}

bool ParticleSystem::Uploadstructured(ID3D11Device* device, UINT sizeOfElement, size_t nrOfElementsInBuffer, void* bufferData, bool dynamic, bool HasUAV)
{
	elementSize = sizeOfElement;
	nrOfElements = nrOfElementsInBuffer;

	D3D11_BUFFER_DESC StructuredBuffer;
	StructuredBuffer.ByteWidth = elementSize * nrOfElements;
	StructuredBuffer.Usage = HasUAV ? D3D11_USAGE_DEFAULT : dynamic ? D3D11_USAGE_DYNAMIC : D3D11_USAGE_IMMUTABLE;
	StructuredBuffer.BindFlags = D3D11_BIND_SHADER_RESOURCE;
	StructuredBuffer.BindFlags |= HasUAV ? D3D11_BIND_UNORDERED_ACCESS : 0;
	StructuredBuffer.CPUAccessFlags = HasUAV ? 0 : dynamic ? D3D11_CPU_ACCESS_WRITE : 0;
	StructuredBuffer.MiscFlags = D3D11_RESOURCE_MISC_BUFFER_STRUCTURED;
	StructuredBuffer.StructureByteStride = sizeOfElement;
	HRESULT hr = S_OK;

	D3D11_SUBRESOURCE_DATA data;
	data.pSysMem = bufferData;
	data.SysMemPitch = 0;
	data.SysMemSlicePitch = 0;
	hr = device->CreateBuffer(&StructuredBuffer, bufferData ? &data :nullptr, &buffer);
	if (FAILED(hr))
	{
		std::cerr << " The is a problem the structredbuffer in particleSystemObject" << std::endl;
		return false;
	}
	return true;
}

bool ParticleSystem::UploadSRV(ID3D11Device* device) {

	D3D11_SHADER_RESOURCE_VIEW_DESC Srv_Structured;
	Srv_Structured.Format = DXGI_FORMAT_UNKNOWN;
	Srv_Structured.ViewDimension = D3D11_SRV_DIMENSION_BUFFER;
	Srv_Structured.Buffer.FirstElement = 0;
	Srv_Structured.Buffer.NumElements = nrOfElements;

	HRESULT hr = device->CreateShaderResourceView(buffer.Get(), &Srv_Structured, &srv);
	return !FAILED(hr);
}

bool ParticleSystem::UploadUAV(ID3D11Device* device) {

		D3D11_UNORDERED_ACCESS_VIEW_DESC Uav_structured;
		Uav_structured.Format = DXGI_FORMAT_UNKNOWN;
		Uav_structured.ViewDimension = D3D11_UAV_DIMENSION_BUFFER;
		Uav_structured.Buffer.FirstElement = 0;
		Uav_structured.Buffer.NumElements = nrOfElements;
		Uav_structured.Buffer.Flags = 0;

		HRESULT hr = device->CreateUnorderedAccessView(buffer.Get(), &Uav_structured, &uav);
		return !FAILED(hr);
}

void ParticleSystem::UpdateBuffer(ID3D11DeviceContext* context, void* data)
{
	D3D11_MAPPED_SUBRESOURCE MR;
	ZeroMemory(&MR, sizeof(D3D11_MAPPED_SUBRESOURCE));
	HRESULT hr = context->Map(buffer.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &MR);
	if (!FAILED(hr)) {
		CopyMemory(MR.pData, data, elementSize);
		context->Unmap(buffer.Get(), 0);
	}
}

UINT ParticleSystem::GetElementSize() const
{
	return elementSize;
}

size_t ParticleSystem::GetNrOfElements() const
{
	return nrOfElements;
}

ID3D11ShaderResourceView* ParticleSystem::GetSRV() const
{
	return srv.Get();
}

ID3D11UnorderedAccessView* ParticleSystem::GetUAV() const
{
	return uav.Get();
}

