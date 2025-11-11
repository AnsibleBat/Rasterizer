#include "cameraSetting.h"
CameraD3D11::CameraD3D11(ID3D11Device* device, const ProjectionInfo& projectionInfo,
	const DirectX::XMFLOAT3& initialPosition,size_t size, void* data, bool Boolcamera)
{
	Initialize(device, projectionInfo, initialPosition, size, data, Boolcamera);
}

//amount is the how many movement some dication. 
void CameraD3D11::MoveInDirection(float amount, const DirectX::XMFLOAT3& direction)
{

	position.x = (direction.x * amount) + position.x;
	position.y = (direction.y * amount) + position.y;
	position.z = (direction.z * amount) + position.z;

}

void CameraD3D11::RotateAroundAxis(float amount, const DirectX::XMFLOAT3& axis)
{

	DirectX::XMVECTOR VectorForRotation = XMLoadFloat3(&axis);
	DirectX::XMMATRIX RotationXYZ = DirectX::XMMatrixRotationAxis(VectorForRotation, amount);

	DirectX::XMVECTOR Forward = XMLoadFloat3(&forward);
	DirectX::XMVECTOR Right = XMLoadFloat3(&right);
	DirectX::XMVECTOR Up = XMLoadFloat3(&up);

	DirectX::XMVECTOR NewForward = DirectX::XMVector3Transform(Forward, RotationXYZ);
	DirectX::XMVECTOR NewRight = DirectX::XMVector3Transform(Right, RotationXYZ);
	DirectX::XMVECTOR NewUp = DirectX::XMVector3Transform(Up, RotationXYZ);

	//update the roation. That makes save new position instead keep old position
	XMStoreFloat3(&forward, NewForward);
	XMStoreFloat3(&right, NewRight);
	XMStoreFloat3(&up, NewUp);
}

bool CameraD3D11::Initialize(ID3D11Device* device, const ProjectionInfo& projectionInfo,
	const DirectX::XMFLOAT3& initialPosition, float size, void* data ,bool Boolcamera)
{
	HRESULT hr;
	if (Boolcamera)
	{
		CameraPos CamPos;
		projInfo = projectionInfo;
		position = initialPosition;
		CamPos.CamPos = DirectX::XMFLOAT4(position.x, position.y, position.z, 1.0f);
		hr = cameraBuffer.Initialize(device, sizeof(CamPos), &CamPos,
			D3D11_USAGE_DYNAMIC, D3D11_BIND_CONSTANT_BUFFER, D3D11_CPU_ACCESS_WRITE);
		if (FAILED(hr)) {
			return false;
		}
	}
	else
	{
		hr = cameraBuffer.Initialize(device, size, data, D3D11_USAGE_DYNAMIC,
			D3D11_BIND_CONSTANT_BUFFER, D3D11_CPU_ACCESS_WRITE);
		if (FAILED(hr)) {
			return false;
		}
	}

	return true;
}

void CameraD3D11::MoveForward(float amount)
{
	MoveInDirection(amount, forward);

}

void CameraD3D11::MoveRight(float amount) {
	MoveInDirection(amount, right);

}

void CameraD3D11::MoveUp(float amount) {
	MoveInDirection(amount, up);
}

void CameraD3D11::RotateForward(float amount) {

	RotateAroundAxis(amount, forward);
}
void CameraD3D11::RotateRight(float amount) {
	RotateAroundAxis(amount, right);

}
void CameraD3D11::RotateUp(float amount) {
	RotateAroundAxis(amount, up);

}

const DirectX::XMFLOAT3& CameraD3D11::GetPosition() const {
	return position;
}
const DirectX::XMFLOAT3& CameraD3D11::GetForward() const {
	return forward;
}
const DirectX::XMFLOAT3& CameraD3D11::GetRight() const {
	return right;
}
const DirectX::XMFLOAT3& CameraD3D11::GetUp() const {
	return up;
}


void CameraD3D11::SetPosition(DirectX::XMFLOAT3 newPos) {
    position = newPos;
}

void CameraD3D11::SetForward(DirectX::XMFLOAT3 newfor) {
    forward = newfor;
}

void CameraD3D11::SetRight(DirectX::XMFLOAT3 newRi) {
    right = newRi;
}

void CameraD3D11::SetUp(DirectX::XMFLOAT3 newUP) {
    up = newUP;
}

//void CameraD3D11::UpdateInternalConstantBuffer(ID3D11DeviceContext* context) {
//
//	DirectX::XMFLOAT4 CamPos = DirectX::XMFLOAT4(position.x, position.y, position.z, 1.0f);
//	this->cameraBuffer.UpdateBuffer(context, &CamPos);
//}

ID3D11Buffer* CameraD3D11::GetConstantBuffer() const {
	return cameraBuffer.GetBuffer();
}

//camera
bool CameraD3D11::GetConstantBufferDynamic(ID3D11Device* device, ConstantBufferD3D11* constant, UINT size, void* data)
{

	HRESULT hr = constant->Initialize(device, size, data,
		D3D11_USAGE_DYNAMIC, D3D11_BIND_CONSTANT_BUFFER, D3D11_CPU_ACCESS_WRITE);
	return !FAILED(hr);

}

bool CameraD3D11::GetConstantBufferStatic(ID3D11Device* device, ConstantBufferD3D11* constant, UINT size, void* data)
{

    HRESULT hr = constant->Initialize(device, size, data,
        D3D11_USAGE_IMMUTABLE, D3D11_BIND_CONSTANT_BUFFER, 0);
    return !FAILED(hr);

}

DirectX::XMMATRIX CameraD3D11::GetViewProjectionMatrix(bool cubeMappingBool, int x) const {
	if(!cubeMappingBool)
	{
		DirectX::XMVECTOR FocusPoint = DirectX::XMVectorAdd(XMLoadFloat3(&forward), XMLoadFloat3(&position));
		DirectX::XMMATRIX View = DirectX::XMMatrixLookAtLH(DirectX::XMLoadFloat3(&position), FocusPoint, DirectX::XMLoadFloat3(&up));
		DirectX::XMMATRIX projection;
		if (projInfo.fovAngleY <= 0.0f)
		{
			projection = DirectX::XMMatrixOrthographicLH(30.0f, 30.0f, projInfo.nearZ, projInfo.farZ);
		}
		else
		{
			projection = DirectX::XMMatrixPerspectiveFovLH(projInfo.fovAngleY, projInfo.aspectRatio, projInfo.nearZ, projInfo.farZ);
		}
		DirectX::XMMATRIX ViewProj = View * projection;
		return ViewProj;
	}
	else
	{
		std::vector<DirectX::XMMATRIX> ViewVector;
		std::vector<DirectX::XMMATRIX> ViewProjVector;
		ViewVector.resize(6);
		ViewProjVector.resize(6);
		DirectX::XMVECTOR FocusPoint = DirectX::XMVectorAdd(XMLoadFloat3(&forward), XMLoadFloat3(&position));
		ViewVector[x] = DirectX::XMMatrixLookAtLH(DirectX::XMLoadFloat3(&position), FocusPoint, DirectX::XMLoadFloat3(&up));
		DirectX::XMMATRIX projection;
		if (projInfo.fovAngleY <= 0.0f)
		{
			projection = DirectX::XMMatrixOrthographicLH(30.0f, 30.0f, projInfo.nearZ, projInfo.farZ);
		}
		else
		{
			projection = DirectX::XMMatrixPerspectiveFovLH(projInfo.fovAngleY, projInfo.aspectRatio, projInfo.nearZ, projInfo.farZ);
		}
		ViewProjVector[x] = ViewVector[x] * projection;
		
		return ViewProjVector[x];
	}
}


DirectX::XMMATRIX CameraD3D11::GetWorldMatrix(DirectX::XMMATRIX& Translation) {
    DirectX::XMMATRIX World_matrix = Translation;
    DirectX::XMMATRIX WorldTranspose = DirectX::XMMatrixTranspose(World_matrix);
    return WorldTranspose;
}

DirectX::XMMATRIX CameraD3D11::GetViewMatrix() const {

    DirectX::XMVECTOR FocusPoint = DirectX::XMVectorAdd(XMLoadFloat3(&forward), XMLoadFloat3(&position));
    DirectX::XMMATRIX View = DirectX::XMMatrixLookAtLH(DirectX::XMLoadFloat3(&position), FocusPoint, DirectX::XMLoadFloat3(&up)); // Camera position 
    return View;
}

DirectX::XMMATRIX CameraD3D11::GetProjectionMatrix() const
{
    DirectX::XMMATRIX projection;
    if (projInfo.fovAngleY <= 0.0f)
    {
        projection = DirectX::XMMatrixOrthographicLH(30.0f, 30.0f, projInfo.nearZ, projInfo.farZ);
    }
    else
    {
        projection = DirectX::XMMatrixPerspectiveFovLH(projInfo.fovAngleY, projInfo.aspectRatio, projInfo.nearZ, projInfo.farZ);
    }
    return projection;
}

void CameraD3D11::CameraPosition(CameraPos& CP)
{
	DirectX::XMFLOAT4 Position = { position.x, position.y, position.z, 0.0f };
	CP.CamPos = Position;

    //std::wstringstream print;
    //print << L" " << CP.CamPos.x << L" " << CP.CamPos.y << L" " << CP.CamPos.z << L" " << CP.CamPos.w << std::endl;
    //OutputDebugStringW(print.str().c_str());
}





