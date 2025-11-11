#pragma once
#ifndef HeaderGuardForCamera
#define HeaderGuardForCamera


#include <d3d11_4.h>
#include <DirectXMath.h>
#include <vector>
#include <iostream>
#include "ConstantBufferD3D11.h"


//mine personal struct
struct ConstantMatrix
{
    DirectX::XMMATRIX constant_world_matrix{};
    DirectX::XMMATRIX constant_view_projection{};
};

struct viewPorojectionVectorMatrix
{
    DirectX::XMMATRIX CubeViewProjection{};
};


struct CameraPos
{
    DirectX::XMFLOAT4 CamPos{};
};

struct CameraPosCube
{
    DirectX::XMFLOAT3 camPosCube{};
    float padding;
};

//_______________________________________________

struct ProjectionInfo
{
	float fovAngleY = 0.0f;
	float aspectRatio = 0.0f;
	float nearZ = 0.0f;
	float farZ = 0.0f;
};

class CameraD3D11
{
private:
	DirectX::XMFLOAT3 position = { 0.0f, 0.0f, 0.0f };
	DirectX::XMFLOAT3 forward = { 0.0f, 0.0f, 1.0f };
	DirectX::XMFLOAT3 right = { 1.0f, 0.0f, 0.0f };
	DirectX::XMFLOAT3 up = { 0.0f, 1.0f, 0.0f };
	ProjectionInfo projInfo;


	void MoveInDirection(float amount, const DirectX::XMFLOAT3& direction);
	void RotateAroundAxis(float amount, const DirectX::XMFLOAT3& axis);

public:
	ConstantBufferD3D11 cameraBuffer;

	CameraD3D11() = default;
	CameraD3D11(ID3D11Device* device, const ProjectionInfo& projectionInfo,
		const DirectX::XMFLOAT3& initialPosition = DirectX::XMFLOAT3(0.0f, 0.0f, 0.0f),
		size_t size = 0, void* data = nullptr, bool Boolcamera = true);
	~CameraD3D11() = default;
	CameraD3D11(const CameraD3D11& other) = delete;
	CameraD3D11& operator=(const CameraD3D11& other) = delete;
	CameraD3D11(CameraD3D11&& other) = default;
	CameraD3D11& operator=(CameraD3D11&& other) = default;

	bool Initialize(ID3D11Device* device, const ProjectionInfo& projectionInfo,
		const DirectX::XMFLOAT3& initialPosition = DirectX::XMFLOAT3(0.0f, 0.0f, 0.0f),
		float size = 0, void* data = nullptr, bool Boolcamera = true);

	void MoveForward(float amount);
	void MoveRight(float amount);
	void MoveUp(float amount);

	void RotateForward(float amount);
	void RotateRight(float amount);
	void RotateUp(float amount);

	const DirectX::XMFLOAT3& GetPosition() const;
	const DirectX::XMFLOAT3& GetForward() const;
	const DirectX::XMFLOAT3& GetRight() const;
	const DirectX::XMFLOAT3& GetUp() const;

    void SetPosition(DirectX::XMFLOAT3 newPos);

    void SetForward(DirectX::XMFLOAT3 newfor);

    void SetRight(DirectX::XMFLOAT3 newRi);

    void SetUp(DirectX::XMFLOAT3 newUP);

	//void UpdateInternalConstantBuffer(ID3D11DeviceContext* context);
	ID3D11Buffer* GetConstantBuffer() const;

	bool GetConstantBufferDynamic(ID3D11Device* device, ConstantBufferD3D11* constant, UINT size, void* data);
    bool GetConstantBufferStatic(ID3D11Device* device, ConstantBufferD3D11* constant, UINT size, void* data);

	DirectX::XMMATRIX GetViewProjectionMatrix(bool cubeMappingBool, int x = 0) const;
    DirectX::XMMATRIX GetViewMatrix() const;
    DirectX::XMMATRIX GetWorldMatrix(DirectX::XMMATRIX& Translation);
    DirectX::XMMATRIX GetProjectionMatrix() const;
	void CameraPosition(CameraPos& CP);

};

#endif

