#ifndef HeaderGuardForVisualation
#define HeaderGuardForVisualation

#include "objObject.h"
#include "MeshD3D11.h"
#include "TextureSrvRtv.h"
#include "ImGuizmo.h"

#include <chrono>


void createOBJ(objObject* CreatingObj, ID3D11Device* device, std::vector<MeshD3D11*>& Mesh,
    TextureSrvRtv* sendColorInformation, std::vector<std::string>& StringObJ,
    /*std::vector<ConstantBufferD3D11*>& constantBufferMaterial,*/ UINT& INDEX, 
    std::vector<std::string> textureForMesh);

 
void Objposition(std::vector<MeshD3D11*>& mesh, UINT& counter,
    std::vector<DirectX::XMFLOAT3>& translationObject, objObject* gettingTranslation,
    std::vector<DirectX::XMFLOAT3>& translationChaninger, bool toNotMoveCameraAndMesh,
    bool ChangeRotationWithMouse);

void Arrows(static ImGuizmo::OPERATION mCurrentGizmoOperation, static ImGuizmo::MODE mCurrentGizmoMode,
    static bool useSnap, static float snap[], bool useWindow, float camDistance, int gizmoCount, CameraD3D11* Cam,
    int lastUsing, objObject* creatingObj, std::vector<std::string>& StringObJ, UINT& selectingMesh, const UINT WIDTH,
    const UINT HEIGHT);

bool visualization(objObject* CreatingObj, ID3D11Device* device, std::vector<MeshD3D11*>& Mesh,
    TextureSrvRtv* sendColorInformation, std::vector<std::string>& StringObJ,
    /*std::vector<ConstantBufferD3D11*>& constantBufferMaterial,*/ UINT& index, 
    std::vector<std::string> textureForMesh);

#endif

