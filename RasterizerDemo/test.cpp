#include "cameraSetting.h"

bool ConstantBufferCubeMapping(ID3D11Device* device, std::vector<CameraD3D11*>& CamVector,
	std::vector<ConstantBufferD3D11*>& constantBufferCube)
{
	HRESULT hr = S_OK;
	viewPorojectionVectorMatrix V_VP;
	std::vector<DirectX::XMMATRIX> ViewProjectionVector(6);
	std::vector<DirectX::XMMATRIX> ProjektionTranspose(6);

	ZeroMemory(&hr, sizeof(hr));
	for (int x = 0; x < CamVector.size(); x++)
	{
		ViewProjectionVector[x] = CamVector[x]->GetViewProjectionMatrix(true, x);
		ProjektionTranspose[x] = DirectX::XMMatrixTranspose(ViewProjectionVector[x]);

		//CT_M.constant_view_projection = WorldTranspose;
		V_VP.CubeViewProjection[x] = ProjektionTranspose[x];
		//CamVector[x]->ConstantBufferforCamera(device, CameraBUfferCupeMapping, sizeof(ConstantMatrix), &CT_M);
        HRESULT hr = CamVector[x]->GetConstantBufferDynamic(device, constantBufferCube[x], sizeof(viewPorojectionVectorMatrix), &V_VP);

		if (FAILED(hr))
		{
			return !FAILED(hr);
		}
	}

	return !FAILED(hr);
}



bool updateCreateConstantBuffer(ID3D11DeviceContext* immediateContext, ConstantBufferD3D11* constant, CameraD3D11* Cam)
{
	D3D11_MAPPED_SUBRESOURCE mappedResource;
	ZeroMemory(&mappedResource, sizeof(D3D11_MAPPED_SUBRESOURCE));
	HRESULT hr = immediateContext->Map(constant->GetBuffer(), 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedResource);

	if (!FAILED(hr)) {
		//movement(Cam);

		DirectX::XMMATRIX ViewProjection = Cam->GetViewProjectionMatrix(false, 0);
		DirectX::XMMATRIX translation = DirectX::XMMatrixTranslation(0.0f, 0.0f, 4.0f);
		DirectX::XMMATRIX World_matrix = translation;
		DirectX::XMMATRIX Projekion = ViewProjection;
		ConstantMatrix CT_M;
		DirectX::XMMATRIX ProjektionTranspose = DirectX::XMMatrixTranspose(Projekion);
		DirectX::XMMATRIX WorldTranspose = DirectX::XMMatrixTranspose(World_matrix);
		CT_M.constant_world_matrix = WorldTranspose;
		CT_M.constant_view_projection = ProjektionTranspose;

		CopyMemory(mappedResource.pData, &CT_M, sizeof(CT_M));

		immediateContext->Unmap(constant->GetBuffer(), 0);

		return true;
	}
	else {
		return false;
	}
}