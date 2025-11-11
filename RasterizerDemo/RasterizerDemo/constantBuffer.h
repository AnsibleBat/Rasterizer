#pragma once
#pragma once
#ifndef HeaderGuardconstant
#define HeaderGuardconstant

#include <vector>

#include "ConstantBufferD3D11.h"
#include "CameraD3D11.h"
#include "objObject.h"
#include "particleSystem.h"
#include "cameraSetting.h"
#include "SpotLightCollectionD3D11.h"
#include "objObject.h"

struct centerPositionStruct
{
    DirectX::XMFLOAT3 centerPosition;
    float padding;
};

struct WorldMatrix
{
    DirectX::XMMATRIX worldMatrix;
};


struct tessellation
{
    //float plane;
    //float ball;
    //float ball1;
    //float cylinder;
    //float cylinderLeg;
    //float cylinderLeg1;
    //float cylinderLeg2;
    //float cylinderLeg3;

    float values;
    float padding1;
    float padding2;
    float padding3;
};


struct gbufferTest
{
    float diffuseTest;
    float amibentTest;
    float specularTest;
    float padding;
};

bool updateCreateConstantBuffer(ID3D11DeviceContext* immediateContext, ConstantBufferD3D11* constant,
    CameraD3D11* Cam, float movement, float& speed, float& moveRotationY,
    bool toNotMoveCameraAndMesh, bool ChangeRotationWithMouse);

bool updateConstantBufferParticle(ID3D11DeviceContext* immediateContext, CameraD3D11* camParticle,
    ConstantBufferD3D11* CameraBUfferParticle, float movement, float& moveRotationX,
    float& speed,bool toNotMoveCameraAndMesh, bool ChangeRotationWithMouse);

void UpdateMateral(ID3D11DeviceContext* immediateContext, std::vector<ConstantBufferD3D11*> constantBufferMaterial,
    objObject* CreatingObj);

bool updateCube(std::vector<CameraD3D11*>& CamVector, std::vector<ConstantBufferD3D11*>& constantBufferCube,
    ID3D11DeviceContext* immediateContext, std::vector<ConstantBufferD3D11*>& constantBufferCubeCamera);

bool ConstantBuffer(ID3D11Device* device, ConstantBufferD3D11* constant,
    CameraD3D11* Cam, CameraD3D11* camParticle, ConstantBufferD3D11* CameraPos,
    std::vector<CameraD3D11*>& CamVector, std::vector<ConstantBufferD3D11*>& constantBufferCube, 
    std::vector<ConstantBufferD3D11*>& constantBufferCubeCamera);

bool ConstantBUfferTesselation(ID3D11Device* device, std::vector<ConstantBufferD3D11*> centerPosition,
    ID3D11DeviceContext* immediateContext, std::vector<std::string> StringObJ,
    std::vector<DirectX::XMFLOAT3> translationObject,
    std::vector<ConstantBufferD3D11*> constantBufferTessellationMesh,
    std::vector<float>& tessellationValues);

void ConstantBufferOBJ(ID3D11Device* device,
    ConstantBufferD3D11* constantOBJ, ID3D11DeviceContext* immediateContext,
    CameraD3D11* Cam, DirectX::XMFLOAT3 Translation, DirectX::XMFLOAT3 Scale);

void StructuredbufferLight(ID3D11Device* device, ID3D11DeviceContext* immediateContext,
    SpotLightCollectionD3D11* lightSource, UINT& selectingLight,
    std::vector<DirectX::XMFLOAT3>& translationLightChaninger, float& moveRotationLight,
    std::vector<CameraD3D11*> lightCam);

void UpdateSecondCamera(ID3D11Device* device, ID3D11DeviceContext* immediateContext, CameraD3D11* secondCam,
    ConstantBufferD3D11* constantbufferSecondCamera, DirectX::XMFLOAT3 Translation);

void constantbufferGbufferChangerTest(ID3D11Device* device, ConstantBufferD3D11* gBuffertestChanger,
    ID3D11DeviceContext* immediateContext, bool diffuseTest,bool amibentTest, bool specularTest);
#endif