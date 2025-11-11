#pragma once
#ifndef HeaderGuardForBufferHelper
#define HeaderGuardForBufferHelper

#include <d3d11.h>
#include <vector>
#include <chrono>     

#include "CameraD3D11.h"
#include "imgui.h"

void Movement(CameraD3D11* Cam, float& speed,float moveRotationX = 0.0f,
    float movement = 0.0f, bool toNotMoveCameraAndMesh = false,
    bool ChangeRotationWithMouse = false);

void MovementLight(CameraD3D11* Cam, float& lightRotation, int index);

void CameraInformationSecond(ID3D11Device* device, CameraD3D11* secondCam,
    DirectX::XMFLOAT3& secondCamPosition, float& speed, bool firstPersonCamera);

bool CameraSetting(ID3D11Device* device, 
	CameraD3D11* cam, std::vector<CameraD3D11*>& CamVector, 
    std::vector<DirectX::XMFLOAT3> translationObject,
    std::vector<CameraD3D11*>& camLight,
    std::vector<DirectX::XMFLOAT3> translationLightChaninger,
    CameraD3D11* secondCam);


#endif