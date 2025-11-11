#pragma once
#ifndef HeaderGuardForlight
#define HeaderGuardForlight

#include <vector>

#include <d3d11_4.h>
#include <DirectXMath.h>


#include "ParticleSystemObjekt.h" 
#include "TextureSrvRtv.h"
#include "CameraD3D11.h"
#include "ConstantBufferD3D11.h"
#include "cameraSetting.h"


struct LightMatrix
{
	DirectX::XMMATRIX lightWorldMatrix;
	DirectX::XMMATRIX lightViewProjectionMatrix;
};

struct diffAmbiSpecPos
{
	DirectX::XMFLOAT4 light_specular; // specular color
	DirectX::XMFLOAT4 Light_ambient;  // Ambient color
	DirectX::XMFLOAT4 light_diffuse; // Diffuse color
	DirectX::XMFLOAT3 lighting_pos = {20.0f, 5.0f, 0.0f};
	float k; // konstant 
};


// detta ska skickas till initialize
struct SpotLightData
{
	struct ShadowMapInfo
	{
		UINT textureDimension = 0;
	} shadowMapInfo;

	//man ska l�gga detta in i man ska r�kna det v�rden i lightBuffer
	struct PerLightInfo
	{
		DirectX::XMFLOAT3 colour;
		float rotationX = 0.0f;
		float rotationY = 0.0f;
		float angle = 0.0f;
		float projectionNearZ = 0.0f;
		float projectionFarZ = 0.0f;
		DirectX::XMFLOAT3 initialPosition;

	};

	std::vector<PerLightInfo> perLightInfo;
};

class SpotLightCollectionD3D11
{
private:
	//detta ska skickas till strucktuered
	struct LightBuffer
	{
		DirectX::XMMATRIX vpMatrix;
		DirectX::XMFLOAT3 colour;
		DirectX::XMFLOAT3 direction;
		float angle = 0.0f;
		DirectX::XMFLOAT3 position;
	};

	//detta skickas i comuteshader
	std::vector<LightBuffer> bufferData;

	//DepthBufferD3D11 shadowMaps;
	TextureSrvRtv shadowMaps;
	ParticleSystem lightBuffer;
	//std::vector<CameraD3D11> shadowCameras;
    std::vector<ConstantBufferD3D11> shadowCameras;

private: 
//data i made by myself for creating the light working
    diffAmbiSpecPos lightInformation;

    DirectX::XMFLOAT3 forward{ 0.0,0.0f,-5.0};
    DirectX::XMFLOAT3 up{ 0.0f, 5.0f, 0.0f };

    float aspectRatio = 1.0f;
    // Values inspired by main camera initial settings
    float fovYLight = 0.4 * 3.14f;
    float nearZLight = 0.1f;
    float farZLight = 100.0f;
public:
    ConstantBufferD3D11 constantBuffer;
public:
	SpotLightCollectionD3D11() = default;
	~SpotLightCollectionD3D11() = default;
	SpotLightCollectionD3D11(const SpotLightCollectionD3D11& other) = delete;
	SpotLightCollectionD3D11& operator=(const SpotLightCollectionD3D11& other) = delete;
	SpotLightCollectionD3D11(SpotLightCollectionD3D11&& other) = delete;
	SpotLightCollectionD3D11& operator=(/*DepthBufferD3D11*/TextureSrvRtv&& other) = delete;

	bool Initialize(ID3D11Device* device, ID3D11DeviceContext* immediateContext,
        const SpotLightData& lightInfo, UINT index,
        std::vector<DirectX::XMFLOAT3> translationLightChaninger, CameraD3D11* lightCam);
	bool ShadowMappingTextureDsvSrv(ID3D11Device* device);
	void UpdateLightBuffers(ID3D11DeviceContext* context);
    bool creatingConstantbuffer(ID3D11Device* device, ID3D11DeviceContext* immediateContext,
        float& LightX, float& LightY, float& LightZ);
    bool creatingShadowConstantbuffer(ID3D11Device* device, ID3D11DeviceContext* immediateContext,
        DirectX::XMFLOAT3& Translation, ConstantBufferD3D11* constantbuffer, DirectX::XMFLOAT3& TranslationLight, 
        CameraD3D11* Cam, float& speed, int index, DirectX::XMFLOAT3& Scale);
    DirectX::XMMATRIX lightProjectionMatrix(DirectX::XMFLOAT3 TranslationLight = {0, 0, 0});
	UINT GetNrOfLights() const;
	ID3D11DepthStencilView* GetShadowMapDSV(UINT lightIndex) const;
	ID3D11ShaderResourceView* GetShadowMapsSRV() const;
	ID3D11ShaderResourceView* GetLightBufferSRV() const;
	ID3D11Buffer* GetLightCameraConstantBuffer(UINT lightIndex) const;
    ID3D11Buffer* GetShadowConstantBuffer() const;
};


#endif