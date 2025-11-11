#include "Box.h"

Box::Box(DirectX::XMFLOAT3 center, DirectX::XMFLOAT3 extend)
    : boundingBox(center, extend) {}

bool Box::CheckBoxEmpty( DirectX::XMFLOAT3 extend)
{
    
    if (0.0f == extend.x || 0.0f == extend.y|| 0.0f == extend.z)
    {
        return false;
    }
    else
    {
        return true;
    }
}

DirectX::BoundingBox Box::GetBox() const
{
    return boundingBox;
}

void Box::SetExtendandCenter(DirectX::XMFLOAT3& indexC, DirectX::XMFLOAT3& indexE)
{
    boundingBox.Center = indexC;
    boundingBox.Extents = indexE;
}

