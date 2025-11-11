#pragma once
#ifndef HeaderGuardForBOX
#define HeaderGuardForBOX


#include <d3d11_4.h>
#include <DirectXMath.h>
#include <iostream>
#include <DirectXCollision.h>
#include <vector>
#include "OBJ_Loader.h"


class Box
{
private:
    DirectX::BoundingBox boundingBox;

public:

    Box() = default;
    Box(DirectX::XMFLOAT3 center, DirectX::XMFLOAT3 extend);
    ~Box() = default;

    bool CheckBoxEmpty(DirectX::XMFLOAT3 extend);
    DirectX::BoundingBox GetBox() const;

    void SetExtendandCenter(DirectX::XMFLOAT3& indexC, DirectX::XMFLOAT3& indexE);

};

#endif