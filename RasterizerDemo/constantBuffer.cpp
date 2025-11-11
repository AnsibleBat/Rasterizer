    #include "constantBuffer.h"

//camera 
bool updateCreateConstantBuffer(ID3D11DeviceContext* immediateContext, ConstantBufferD3D11* constant, CameraD3D11* Cam,
    float movement, float& moveRotationX, float& speed, bool toNotMoveCameraAndMesh,
    bool ChangeRotationWithMouse)
{
    D3D11_MAPPED_SUBRESOURCE mappedResource;
    ZeroMemory(&mappedResource, sizeof(D3D11_MAPPED_SUBRESOURCE));
    HRESULT hr = immediateContext->Map(constant->GetBuffer(), 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedResource);

    if (!FAILED(hr)) {
        //check the pos for the camera. Then could be used in render 
        //moveRotationY == speed
        Movement(Cam, speed);

        DirectX::XMMATRIX ViewProjection = Cam->GetViewProjectionMatrix(false, 0);
        //DirectX::XMMATRIX translation = DirectX::XMMatrixTranslation(0.0f, 0.0f, 4.0f);
        DirectX::XMMATRIX translation = DirectX::XMMatrixTranslation(0.0f, 0.0f, 0.0f);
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

//find the camera position
bool updateConstantBufferParticle(ID3D11DeviceContext* immediateContext, CameraD3D11* camParticle,
    ConstantBufferD3D11* CameraBUfferParticle, float movement, float& moveRotationX,
    float& speed,bool toNotMoveCameraAndMesh, bool ChangeRotationWithMouse)
{
    D3D11_MAPPED_SUBRESOURCE mappedResource;
    ZeroMemory(&mappedResource, sizeof(D3D11_MAPPED_SUBRESOURCE));
    HRESULT hr = immediateContext->Map(CameraBUfferParticle->GetBuffer(), 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedResource);

    if (!FAILED(hr)) {
        CameraPos CP;

        Movement(camParticle, speed);

        camParticle->CameraPosition(CP);

        CopyMemory(mappedResource.pData, &CP, sizeof(CP));

        immediateContext->Unmap(CameraBUfferParticle->GetBuffer(), 0);

        return true;
    }
    else {
        return false;
    }
}

void UpdateMateral(ID3D11DeviceContext* immediateContext, std::vector<ConstantBufferD3D11*> constantBufferMaterial,
    objObject* CreatingObj)
{
    for (int x = 0; x < CreatingObj->constantMaterial.size(); x++)
    {
        CreatingObj->constantMaterial[x].UpdateBuffer(immediateContext, &CreatingObj->CM[x]);
    }
}

//cubemapping
bool updateCube(std::vector<CameraD3D11*>& CamVector,
    std::vector<ConstantBufferD3D11*>& constantBufferCube,
    ID3D11DeviceContext* immediateContext, std::vector<ConstantBufferD3D11*>& constantBufferCubeCamera)
{
    HRESULT hr = S_OK;
    viewPorojectionVectorMatrix V_VP;
    CameraPosCube CPC;


    DirectX::XMMATRIX ViewProjectionVector;
    DirectX::XMMATRIX ProjektionTranspose;

    for (int x = 0; x < CamVector.size(); x++)
    {
        D3D11_MAPPED_SUBRESOURCE mappedResource;
        ZeroMemory(&mappedResource, sizeof(D3D11_MAPPED_SUBRESOURCE));
        hr = immediateContext->Map(constantBufferCube[x]->GetBuffer(), 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedResource);
        ZeroMemory(&hr, sizeof(hr));

        ViewProjectionVector = CamVector[x]->GetViewProjectionMatrix(true, x);
        ProjektionTranspose = DirectX::XMMatrixTranspose(ViewProjectionVector);

        V_VP.CubeViewProjection = ProjektionTranspose;

        CopyMemory(mappedResource.pData, &V_VP, sizeof(V_VP));

        immediateContext->Unmap(constantBufferCube[x]->GetBuffer(), 0);
    

        ZeroMemory(&mappedResource, sizeof(mappedResource));

        ZeroMemory(&mappedResource, sizeof(D3D11_MAPPED_SUBRESOURCE));
        hr = immediateContext->Map(constantBufferCubeCamera[x]->GetBuffer(), 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedResource);

        CPC.camPosCube = CamVector[x]->GetPosition();
        CopyMemory(mappedResource.pData, &CPC, sizeof(CPC));

        immediateContext->Unmap(constantBufferCubeCamera[x]->GetBuffer(), 0);
    }

    return !FAILED(hr);
}

bool ConstantBufferParticle(ID3D11Device* device, CameraD3D11* camParticle, ConstantBufferD3D11* cameraPos)
{
    CameraPos CP;
    camParticle->CameraPosition(CP);
    HRESULT hr = camParticle->GetConstantBufferDynamic(device, cameraPos, sizeof(CameraPos), &CP);
    return !FAILED(hr);
}

bool ConstantBuffer(ID3D11Device* device, ConstantBufferD3D11* constant,
    CameraD3D11* Cam) {
    ConstantMatrix CT_M;

    HRESULT hr = Cam->GetConstantBufferDynamic(device, constant, sizeof(ConstantMatrix), &CT_M);

    return !FAILED(hr);
}

bool ConstantBufferCube(ID3D11Device* device, std::vector<CameraD3D11*>& CamVector,
    std::vector<ConstantBufferD3D11*>& constantBufferCube, 
    std::vector<ConstantBufferD3D11*>& constantBufferCubeCamera)
{
    viewPorojectionVectorMatrix V_VP;
    CameraPosCube CPC;
    HRESULT hr = S_OK;

    for (int x = 0; x < CamVector.size(); x++)
    {
        hr = CamVector[x]->GetConstantBufferDynamic(device, constantBufferCube[x], sizeof(viewPorojectionVectorMatrix), &V_VP);
        if (FAILED(hr))
        {
            return !FAILED(hr);
        }

        hr = CamVector[x]->GetConstantBufferDynamic(device, constantBufferCubeCamera[x], sizeof(CameraPosCube), &CPC);
        if (FAILED(hr))
        {
            return !FAILED(hr);
        }
    }
}

//Finding object center for tesselation worldmatrix
bool ConstantBUfferTesselation(ID3D11Device* device, std::vector<ConstantBufferD3D11*> centerPosition,
    /*objObject* CreatingObj, */ID3D11DeviceContext* immediateContext, std::vector<std::string> StringObJ,
    std::vector<DirectX::XMFLOAT3> translationObject, std::vector<ConstantBufferD3D11*> constantBufferTessellationMesh,
    std::vector<float>& tessellationValues)
{

    //objl::Loader loadingobj{};
    //std::vector<objl::Mesh> FrustumVertex;
    HRESULT hr = S_OK;
    centerPositionStruct cp;
    ////ballMesh
    //CreatingObj->GetloaderObj(1, loadingobj);
    //CreatingObj->GetVertexElementOBJ(FrustumVertex, 0, loadingobj);
    //float MX = 0, MY = 0, MZ = 0;
    //float MAXX = 0, MAXY = 0, MAXZ = 0;
    //float MINX = 0, MINY = 0, MINZ = 0;
    //std::vector<DirectX::XMFLOAT3> pos;
    //for (const auto& VertexMesh : FrustumVertex)
    //{
    //    std::vector<DirectX::XMFLOAT3> pos;
    //    float MAXX = VertexMesh.Vertices[0].Position.X;
    //    float MAXY = VertexMesh.Vertices[0].Position.Y;
    //    float MAXZ = VertexMesh.Vertices[0].Position.Z;

    //    float MINX = VertexMesh.Vertices[0].Position.X;
    //    float MINY = VertexMesh.Vertices[0].Position.Y;
    //    float MINZ = VertexMesh.Vertices[0].Position.Z;
    //    //For making sure only pos go thru
    //    for (const auto& VertexPos : VertexMesh.Vertices)
    //    {
    //        MAXX = max(MAXX, VertexPos.Position.X);
    //        MAXY = max(MAXY, VertexPos.Position.Y);
    //        MAXZ = max(MAXZ, VertexPos.Position.Z);

    //        MINX = min(MINX, VertexPos.Position.X);
    //        MINY = min(MINY, VertexPos.Position.Y);
    //        MINZ = min(MINZ, VertexPos.Position.Z);
    //    }
    //    MX = (MINX + MAXX) / 2.0f;
    //    MY = (MINY + MAXY) / 2.0f;
    //    MZ = (MINZ + MAXZ) / 2.0f;
    //   cp.centerPosition = { MX ,MY, MZ };
    //    cp.padding = 0.0f;
    //}
    
    //for (int x = 0; x < StringObJ.size(); x++)
    //{

    //}

    for (int x = 0; x < centerPosition.size(); x++)
    {
        cp.centerPosition = translationObject[x];
        cp.padding = 0.0f;

        hr = centerPosition[x]->Initialize(device, sizeof(centerPositionStruct), &cp,
            D3D11_USAGE_DYNAMIC, D3D11_BIND_CONSTANT_BUFFER, D3D11_CPU_ACCESS_WRITE);
        centerPosition[x]->UpdateBuffer(immediateContext, &cp);

        // Initiera tessellationOfMesh med vektorn
        tessellation tessellationOfMesh;
        tessellationOfMesh.values = tessellationValues[x];

        hr = constantBufferTessellationMesh[x]->Initialize(device, sizeof(tessellation), &tessellationOfMesh,
            D3D11_USAGE_DYNAMIC, D3D11_BIND_CONSTANT_BUFFER, D3D11_CPU_ACCESS_WRITE);
        constantBufferTessellationMesh[x]->UpdateBuffer(immediateContext, &tessellationOfMesh);
    }

    return !FAILED(hr);

}


//void ConstantBufferOBJ(ID3D11Device* device,
//    objObject* CreatingObj, ID3D11DeviceContext* immediateContext,
//    std::vector<std::vector<std::vector<DirectX::XMMATRIX>>>& WMOBJ, ParticleSystem* structuredBufferOBJ)
//{

void ConstantBufferOBJ(ID3D11Device* device, 
    ConstantBufferD3D11* constantOBJ, ID3D11DeviceContext* immediateContext,
    CameraD3D11* cam, DirectX::XMFLOAT3 Translation, DirectX::XMFLOAT3 Scale)
{
    D3D11_MAPPED_SUBRESOURCE mappedResource;
    ZeroMemory(&mappedResource, sizeof(D3D11_MAPPED_SUBRESOURCE));
    HRESULT hr = immediateContext->Map(constantOBJ->GetBuffer(), 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedResource);

    if (!FAILED(hr)) {

        DirectX::XMMATRIX ViewProjection = cam->GetViewProjectionMatrix(false, 0);
        DirectX::XMMATRIX translation = DirectX::XMMatrixTranslation(Translation.x, Translation.y, Translation.z);
        DirectX::XMMATRIX scale = DirectX::XMMatrixScaling(Scale.x, Scale.y, Scale.z);
        //DirectX::XMMATRIX rotation = DirectX::XMMatrixTranslation(1.0f, 1.0f, 1.0f);

        DirectX::XMMATRIX World_matrix = scale */* rotation **/ translation;
        DirectX::XMMATRIX Projekion = ViewProjection;
        ConstantMatrix CT_M;
        DirectX::XMMATRIX ProjektionTranspose = DirectX::XMMatrixTranspose(Projekion);
        DirectX::XMMATRIX WorldTranspose = DirectX::XMMatrixTranspose(World_matrix);
        CT_M.constant_world_matrix = WorldTranspose;
        CT_M.constant_view_projection = ProjektionTranspose;

        CopyMemory(mappedResource.pData, &CT_M, sizeof(CT_M));

        immediateContext->Unmap(constantOBJ->GetBuffer(), 0);
    }
}


//do to
// find out what what this function do and why
void ConstantForShadow(ID3D11Device* device,
    ConstantBufferD3D11* constantOBJ, ID3D11DeviceContext* immediateContext,
    CameraD3D11* Cam, DirectX::XMFLOAT3 Translation, SpotLightCollectionD3D11* lightSource,
    std::vector<DirectX::XMFLOAT3>& translationLightChaninger)
{
    D3D11_MAPPED_SUBRESOURCE mappedResource;
    ZeroMemory(&mappedResource, sizeof(D3D11_MAPPED_SUBRESOURCE));
    HRESULT hr = immediateContext->Map(constantOBJ->GetBuffer(), 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedResource);

    if (!FAILED(hr)) {

        DirectX::XMMATRIX translation = DirectX::XMMatrixTranslation(Translation.x, Translation.y, Translation.z);
        DirectX::XMMATRIX WM = Cam->GetWorldMatrix(translation);
        DirectX::XMMATRIX PM = lightSource->lightProjectionMatrix();
        DirectX::XMMATRIX world_matrix = WM;
        DirectX::XMMATRIX projection_matrix = PM;

        ConstantMatrix CT_M;

        CopyMemory(mappedResource.pData, &CT_M, sizeof(CT_M));

        immediateContext->Unmap(constantOBJ->GetBuffer(), 0);
    }
}

void UpdateSecondCamera(ID3D11Device* device, ID3D11DeviceContext* immediateContext, CameraD3D11* secondCam,
    ConstantBufferD3D11* constantbufferSecondCamera, DirectX::XMFLOAT3 Translation)
{

    ConstantMatrix CT_M;

    DirectX::XMMATRIX ViewProjection = secondCam->GetViewProjectionMatrix(false, 0);
    DirectX::XMMATRIX translation = DirectX::XMMatrixTranslation(Translation.x, Translation.y, Translation.z);

    DirectX::XMMATRIX ProjektionTranspose = DirectX::XMMatrixTranspose(ViewProjection);
    DirectX::XMMATRIX WorldTranspose = DirectX::XMMatrixTranspose(translation);
    CT_M.constant_world_matrix = WorldTranspose;
    CT_M.constant_view_projection = ProjektionTranspose;


    secondCam->GetConstantBufferDynamic(device, constantbufferSecondCamera,
        sizeof(ConstantMatrix), &CT_M);

    constantbufferSecondCamera->UpdateBuffer(immediateContext, &CT_M);
}


void StructuredbufferLight(ID3D11Device* device, ID3D11DeviceContext* immediateContext, SpotLightCollectionD3D11* lightSource,
    UINT& selectingLight, std::vector<DirectX::XMFLOAT3>& translationLightChaninger, float& angle, std::vector<CameraD3D11*> lightCam)
{
    SpotLightData SLD;
    HRESULT hr;

    for (int q = 0; q < translationLightChaninger.size(); q++)
    {
        SLD.perLightInfo.push_back
        (
            {
                {1.0f, 1.0f, 1.0f },
                0.0f,
                1.0f,
                angle,
                100.0f,
                0.1f,
                { translationLightChaninger[q].x, translationLightChaninger[q].y, translationLightChaninger[q].z}
            }
        );

        lightSource->Initialize(device, immediateContext, SLD, q, translationLightChaninger, lightCam[q]);
    }
}

void constantbufferGbufferChangerTest(ID3D11Device* device, ConstantBufferD3D11* gBuffertestChanger,
    ID3D11DeviceContext* immediateContext, bool diffuseTest, bool amibentTest, bool specularTest)
{
    gbufferTest gT;

    gT.diffuseTest = diffuseTest;
    gT.amibentTest = amibentTest;
    gT.specularTest = specularTest;

    gBuffertestChanger->Initialize(device, sizeof(gbufferTest), &gT,
        D3D11_USAGE_DYNAMIC, D3D11_BIND_CONSTANT_BUFFER, D3D11_CPU_ACCESS_WRITE);

    gBuffertestChanger->UpdateBuffer(immediateContext, &gT);

}

bool ConstantBuffer(ID3D11Device* device, ConstantBufferD3D11* constant,
    CameraD3D11* Cam, CameraD3D11* camParticle, ConstantBufferD3D11* CameraPos,
    std::vector<CameraD3D11*>& CamVector, std::vector<ConstantBufferD3D11*>& constantBufferCube,
    std::vector<ConstantBufferD3D11*>& constantBufferCubeCamera)
{
    if (!ConstantBuffer(device, constant, Cam))
    {
        std::cerr << "Error creating constantbuffer";
        return false;
    }

    if (!ConstantBufferCube(device, CamVector, constantBufferCube,
        constantBufferCubeCamera))
    {
        std::cerr << "Error creating constantbuffer for cube";
        return false;
    }

    if (!ConstantBufferParticle(device, camParticle, CameraPos))
    {
        std::cerr << "Error creating constantbuffer";
        return false;
    }
    return true;
}