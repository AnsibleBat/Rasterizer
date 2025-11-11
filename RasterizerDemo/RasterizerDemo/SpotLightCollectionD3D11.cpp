#include "SpotLightCollectionD3D11.h"

bool SpotLightCollectionD3D11::Initialize(ID3D11Device* device, ID3D11DeviceContext* immediateContext,
    const SpotLightData& lightInfo, UINT index, std::vector<DirectX::XMFLOAT3> translationLightChaninger,
    CameraD3D11* lightCam)
{
    HRESULT hr;

    DirectX::XMMATRIX vpmatrix = lightCam->GetViewProjectionMatrix(true);

    //that makes sure that in render. the vector do not get out of range
    // DO TO 
    //see if it works with more then first index
    if (bufferData.size() == 4)
    {
        bufferData.clear();
    }
    //that gets the new data drom the fucntion above
    bufferData.push_back
    (
        {
            DirectX::XMMatrixTranspose(vpmatrix),
            lightInfo.perLightInfo[index].colour,
            { lightInfo.perLightInfo[index].rotationX,
            lightInfo.perLightInfo[index].rotationY, 0.0f },
            lightInfo.perLightInfo[index].angle,
            lightInfo.perLightInfo[index].initialPosition,
        }
    );

    hr = lightBuffer.Uploadstructured(device, sizeof(bufferData[index]), bufferData.size(), bufferData.data(),
        false, false);
    if (FAILED(hr)) {
        std::cerr << "Spotlight objekt do not work" << std::endl;
        return false;
    }

    ZeroMemory(&hr, sizeof(hr));

    hr = lightBuffer.UploadSRV(device);
    if (FAILED(hr)) {
        std::cerr << "Spotlight srv do not work" << std::endl;
        return false;
    }
    creatingConstantbuffer(device, immediateContext,
        translationLightChaninger[index].x, translationLightChaninger[index].y,
        translationLightChaninger[index].z);
}

bool SpotLightCollectionD3D11::ShadowMappingTextureDsvSrv(ID3D11Device* device)
{
	HRESULT hr;
	const int arrySize = 4;

	hr = shadowMaps.UploadingTexture(device, 1024, 1024, nullptr, DXGI_FORMAT_R32_TYPELESS,
		D3D11_USAGE_DEFAULT, D3D11_BIND_DEPTH_STENCIL | D3D11_BIND_SHADER_RESOURCE, arrySize, 0);

	if (FAILED(hr))
	{
		std::cerr << "Uploading the shadow mapping texture do not upload" << std::endl;
	}

	ZeroMemory(&hr, sizeof(hr));

	hr = shadowMaps.UploadingDSV(device, true, arrySize, DXGI_FORMAT_D32_FLOAT ,
		D3D11_DSV_DIMENSION_TEXTURE2DARRAY);
	if (FAILED(hr))
	{
		std::cerr << "Creating the depth stencil view failed" << std::endl;
		return false;
	}

	ZeroMemory(&hr, sizeof(hr));

	ID3D11ShaderResourceView* srvNullptr = nullptr;
	hr = shadowMaps.UploadingSRV(device, true, srvNullptr, DXGI_FORMAT_R32_FLOAT,
        D3D11_SRV_DIMENSION_TEXTURE2DARRAY, true, arrySize);
	if (FAILED(hr))
	{
		std::cerr << "Uploading the shadow mapping srv do not upload" << std::endl;
	}

	return true;

}

void SpotLightCollectionD3D11::UpdateLightBuffers(ID3D11DeviceContext* context)
{
	lightBuffer.UpdateBuffer(context, bufferData.data());
}

bool SpotLightCollectionD3D11::creatingConstantbuffer(ID3D11Device* device, ID3D11DeviceContext* immediateContext,
    float& LightX, float& LightY, float& LightZ) {
    LightMatrix LM;


    DirectX::XMMATRIX vpmatrix = lightProjectionMatrix();

    // For some reason updateCreateConstantBuffer() has the below value hardcoded, so we need to offset the in similar way for Object Space to World Space transform -> World_Matrix

    DirectX::XMMATRIX translation = DirectX::XMMatrixTranslation(LightX, LightY, LightZ);
    CameraD3D11 Cam;
    DirectX::XMMATRIX WM = Cam.GetWorldMatrix(translation);


    //DirectX::XMMATRIX translation = DirectX::XMMatrixTranslation(lightPosition.x, lightPosition.y, lightPosition.z);
    //DirectX::XMMATRIX World_matrix = translation;
    LM.lightViewProjectionMatrix = DirectX::XMMatrixTranspose(vpmatrix);
    LM.lightWorldMatrix = WM;

    HRESULT hr = constantBuffer.Initialize(device, sizeof(LightMatrix), &LM,
        D3D11_USAGE_DYNAMIC, D3D11_BIND_CONSTANT_BUFFER, D3D11_CPU_ACCESS_WRITE);

    constantBuffer.UpdateBuffer(immediateContext, &LM);
    //CameraConstantBuffer.cameraBuffer.UpdateBuffer(immediateContext, &LM);

    shadowCameras.push_back(std::move(constantBuffer));
    return !FAILED(hr);

}

bool SpotLightCollectionD3D11::creatingShadowConstantbuffer(ID3D11Device* device, ID3D11DeviceContext* immediateContext,
    DirectX::XMFLOAT3& Translation, ConstantBufferD3D11* constantbuffer, DirectX::XMFLOAT3& TranslationLight, 
    CameraD3D11* Cam, float& lightRotationCamera, int index) {
    LightMatrix LM;

    MovementLight(Cam, lightRotationCamera, index);
    // For some reason updateCreateConstantBuffer() has the below value hardcoded, so we need to offset the in similar way for Object Space to World Space transform -> World_Matrix
    CameraD3D11 cam;
    DirectX::XMMATRIX translation = DirectX::XMMatrixTranslation(Translation.x, Translation.y, Translation.z);
    DirectX::XMMATRIX WM = cam.GetWorldMatrix(translation);
    DirectX::XMMATRIX vpmatrix = Cam->GetViewProjectionMatrix(true); 
    DirectX::XMMATRIX world_matrix = WM;

    //DirectX::XMMATRIX translation = DirectX::XMMatrixTranslation(lightPosition.x, lightPosition.y, lightPosition.z);
    //DirectX::XMMATRIX World_matrix = translation;
    LM.lightViewProjectionMatrix = DirectX::XMMatrixTranspose(vpmatrix);
    LM.lightWorldMatrix = world_matrix;

    HRESULT hr = constantbuffer->Initialize(device, sizeof(LightMatrix), &LM,
        D3D11_USAGE_DYNAMIC, D3D11_BIND_CONSTANT_BUFFER, D3D11_CPU_ACCESS_WRITE);

    constantbuffer->UpdateBuffer(immediateContext, &LM);

//    shadowCameras.push_back(std::move(constantBuffer));
    return !FAILED(hr);
}


DirectX::XMMATRIX SpotLightCollectionD3D11::lightProjectionMatrix(DirectX::XMFLOAT3 TranslationLight)
{
    DirectX::XMVECTOR FocusPoint = DirectX::XMVectorAdd(DirectX::XMLoadFloat3(&forward), DirectX::XMLoadFloat3(&TranslationLight));
    DirectX::XMMATRIX view = DirectX::XMMatrixLookAtLH(DirectX::XMLoadFloat3(&TranslationLight), FocusPoint, DirectX::XMLoadFloat3(&up));

    DirectX::XMMATRIX projection = DirectX::XMMatrixPerspectiveFovLH(fovYLight, aspectRatio, nearZLight, farZLight);
    DirectX::XMMATRIX vpmatrix = DirectX::XMMatrixTranspose(view * projection);

    return vpmatrix;
}

//used this pointer for security reason
UINT SpotLightCollectionD3D11::GetNrOfLights() const
{
	return lightBuffer.GetNrOfElements();
}

ID3D11DepthStencilView* SpotLightCollectionD3D11::GetShadowMapDSV(UINT lightIndex) const
{
	return shadowMaps.GetDSV(lightIndex);
}

ID3D11ShaderResourceView* SpotLightCollectionD3D11::GetShadowMapsSRV() const
{
	return shadowMaps.GetSRV();
}

ID3D11ShaderResourceView* SpotLightCollectionD3D11::GetLightBufferSRV() const
{
	return lightBuffer.GetSRV();
}

ID3D11Buffer* SpotLightCollectionD3D11::GetLightCameraConstantBuffer(UINT lightIndex) const
{
	//return shadowCameras[lightIndex].GetConstantBuffer();
    return shadowCameras[lightIndex].GetBuffer();
}

ID3D11Buffer* SpotLightCollectionD3D11::GetShadowConstantBuffer() const
{
    //return shadowCameras[lightIndex].GetConstantBuffer();
    return constantBuffer.GetBuffer();
}