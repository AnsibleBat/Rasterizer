#include <d3d11.h>
#include "ShaderD3D11.h"
#include "CameraD3D11.h"
#include "SpotLightCollectionD3D11.h"

void renderLightCalulation(ID3D11DeviceContext* immediateContext, 
    ID3D11DepthStencilView* dsView, D3D11_VIEWPORT& viewport, ShaderD3D11* pshader,
     ShaderD3D11* cshader,
    ID3D11UnorderedAccessView* backBufferUAV, ConstantBufferD3D11* ConstantBuffer, CameraD3D11* Cam,
     std::vector<TextureSrvRtv*> gbuffer,
    SpotLightCollectionD3D11* LightSource, ID3D11Device* device,
    ConstantBufferD3D11* cameraPostion, TextureSrvRtv* rtvBackBUffer);

