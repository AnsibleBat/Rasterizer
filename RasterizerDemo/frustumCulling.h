#pragma once 
#ifndef HeaderGuardVis
#define HeaderGuardVis

#include <climits>
#include <sstream>

#include "MeshD3D11.h"
#include "objObject.h"
#include "QuadtreeClass.h"
#include "Box.h"


bool frustumCulling(ID3D11Device* device, ID3D11DeviceContext* context,
    std::vector<MeshD3D11*>& mesh, objObject* CreatingObj,
    CameraD3D11* Cam, std::vector<std::vector<objl::Mesh>>& overPassingMesh,
    QuadTree<DirectX::BoundingBox>* tree, int& countMeshes);


#endif