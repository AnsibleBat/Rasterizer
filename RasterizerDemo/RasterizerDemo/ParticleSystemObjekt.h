#pragma once
#ifndef HeaderGuardForParticleSystem
#define HeaderGuardForParticleSystem

#include <array>
#include <d3d11_4.h>
#include <iostream>
#include <vector>

#include <wrl/client.h>
using Microsoft::WRL::ComPtr;

struct particle {

    float position[3];
    float velocity[3];
    float time;
	float padding;
};


class ParticleSystem
{
private:
	//ID3D11Buffer* buffer = nullptr;
	//ID3D11ShaderResourceView* srv = nullptr;
	//ID3D11UnorderedAccessView* uav = nullptr;

    ComPtr< ID3D11Buffer> buffer;
    ComPtr< ID3D11ShaderResourceView> srv;
    ComPtr< ID3D11UnorderedAccessView> uav;

	UINT elementSize = 0;
	size_t nrOfElements = 0;
public:
	std::vector<particle>ParTicle;
public:
	ParticleSystem() = default;
	ParticleSystem(ID3D11Device* device, UINT sizeOfElement,
		size_t nrOfElementsInBuffer, void* bufferData = nullptr, bool dynamic = true, bool HasUAV = true);
	~ParticleSystem() = default;
	ParticleSystem(const ParticleSystem& other) = delete;
	ParticleSystem& operator=(const ParticleSystem& other) = delete;
	ParticleSystem(ParticleSystem&& other) = delete;
	ParticleSystem operator=(ParticleSystem&& other) = delete;


	bool Uploadstructured(ID3D11Device* device, UINT sizeOfElement,
		size_t nrOfElementsInBuffer, void* bufferData = nullptr, bool dynamic = true, bool HasUAV = true);

	bool UploadSRV(ID3D11Device* device);
	bool UploadUAV(ID3D11Device* device);
	void UpdateBuffer(ID3D11DeviceContext* context, void* data);

	UINT GetElementSize() const;
	size_t GetNrOfElements() const;

	ID3D11ShaderResourceView* GetSRV() const;
	ID3D11UnorderedAccessView* GetUAV() const;

};
#endif



