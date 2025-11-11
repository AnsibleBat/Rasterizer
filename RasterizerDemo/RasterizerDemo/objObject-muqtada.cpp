#include "objObject.h"
#include "stb-master/stb_image.h"

objObject::objObject(ID3D11Device* device, MeshD3D11* mesh,
    TextureSrvRtv* sendColorInformation, std::vector<ConstantBufferD3D11*>& constantBufferMaterial,
    UINT INDEX)
{
    Initialize(device, mesh, sendColorInformation, constantBufferMaterial, INDEX);
}

bool objObject::CheckFiles(std::string& LoadOBJString, ID3D11Device* device, MeshD3D11* mesh,
    TextureSrvRtv* sendColorInformation,
    std::vector<ConstantBufferD3D11*>& constantBufferMaterial, UINT INDEX)
{
    bool ReadingFile = LoadOBJ.LoadFile(LoadOBJString);
    if (!ReadingFile)
    {
        std::cerr << "the file can't be open" << std::endl;
        return false;
    }
    else
    {
        Initialize(device, mesh, sendColorInformation, constantBufferMaterial, INDEX);
    }
}

void objObject::Initialize(ID3D11Device* device, MeshD3D11* mesh, 
    TextureSrvRtv* sendColorInformation, std::vector<ConstantBufferD3D11*>& constantBufferMaterial,
    UINT INDEX)
{
    //testa att sperera dom kolla om det funkar då 
    VecVetertax VertexVector{};
    //Below is used to get every vertax to mesh objekt. Same metoed is used in the cration of a cube in assigment 2 
    for (int x = 0; x < LoadOBJ.LoadedVertices.size(); x++)
    {
        VecVetertax::VertaxOBJ VertaxObj;
        //Position
        VertaxObj.pos.x = LoadOBJ.LoadedVertices[x].Position.X,
            VertaxObj.pos.y = LoadOBJ.LoadedVertices[x].Position.Y,
            VertaxObj.pos.z = LoadOBJ.LoadedVertices[x].Position.Z;

        //Normal
        VertaxObj.nor.x = LoadOBJ.LoadedVertices[x].Normal.X,
            VertaxObj.nor.y = LoadOBJ.LoadedVertices[x].Normal.Y,
            VertaxObj.nor.z = LoadOBJ.LoadedVertices[x].Normal.Z;

        //UV        
        VertaxObj.UV.x = LoadOBJ.LoadedVertices[x].TextureCoordinate.X,
            VertaxObj.UV.y = LoadOBJ.LoadedVertices[x].TextureCoordinate.Y;

        VertexVector.VertaxObjVec.push_back(VertaxObj);
    }

    //MeshData MeshForVERTAXandINDEXandMESH;
    //vertax
    MeshData MeshForVERTAXandINDEXandMESH;
    MeshForVERTAXandINDEXandMESH.vertexInfo.nrOfVerticesInBuffer = VertexVector.VertaxObjVec.size();
    MeshForVERTAXandINDEXandMESH.vertexInfo.sizeOfVertex = sizeof(VecVetertax::VertaxOBJ);
    MeshForVERTAXandINDEXandMESH.vertexInfo.vertexData = VertexVector.VertaxObjVec.data();
    //index
    MeshForVERTAXandINDEXandMESH.indexInfo.nrOfIndicesInBuffer = LoadOBJ.LoadedIndices.size();
    MeshForVERTAXandINDEXandMESH.indexInfo.indexData = LoadOBJ.LoadedIndices.data();
    //mesh

    MeshData::SubMeshInfo MeshForMesh;
    ColorInformation CI;

    GetSrvOBJ(device, sendColorInformation, CI, 0);
    
    MeshForMesh.startIndexValue = 0;
    MeshForMesh.nrOfIndicesInSubMesh = 0;
    for (int i = 0; i < LoadOBJ.LoadedMeshes.size(); i++) {
        //offset tekniskt sätt
        MeshForMesh.nrOfIndicesInSubMesh = LoadOBJ.LoadedMeshes[i].Indices.size();
        MeshForMesh.ambientTextureSRV = CI.ambient;
        MeshForMesh.diffuseTextureSRV = CI.diffuse;
        MeshForMesh.specularTextureSRV = CI.specular;
        MeshForVERTAXandINDEXandMESH.subMeshInfo.push_back(MeshForMesh);
        //the reason the size is in the end. For i need the first element need be zero. For correct caulcation of the startindex
        MeshForMesh.startIndexValue += LoadOBJ.LoadedMeshes[i].Indices.size();
    }

    //we do a constant buffer and only take the color
    //if there was image we shold make a vector <hight * length> then include the colors inside it; untill is full;
    int count = 0;
    ConstantBufferD3D11 Material;
    CM.resize(INDEX + 1);
    constantMaterial.resize(INDEX);
    int x = LoadOBJ.LoadedMaterials.size() - 1;

    CM[x].ambient = {LoadOBJ.LoadedMaterials[x].Ka.X, LoadOBJ.LoadedMaterials[x].Ka.Y, LoadOBJ.LoadedMaterials[x].Ka.Z};
    CM[x].diffuse = {LoadOBJ.LoadedMaterials[x].Kd.X, LoadOBJ.LoadedMaterials[x].Kd.Y, LoadOBJ.LoadedMaterials[x].Kd.Z};
    CM[x].ambient = { LoadOBJ.LoadedMaterials[x].Ks.X, LoadOBJ.LoadedMaterials[x].Ks.Y, LoadOBJ.LoadedMaterials[x].Ks.Z};

    if (x == 1 || x == 2)
    {
        CM[x].CangetToColor = 1;
    }
    else
    {
        CM[x].CangetToColor = 0;
    }
    constantMaterial[x].Initialize(device, sizeof(colorMaterial), &CM[x], D3D11_USAGE_DYNAMIC, D3D11_BIND_CONSTANT_BUFFER, D3D11_CPU_ACCESS_WRITE);

    mesh->Initialize(device, MeshForVERTAXandINDEXandMESH);
    LoaderObj.push_back(LoadOBJ);

    //constantBufferMaterial.push_back(&constantMaterial);
}

//Do not need be public make it private. Only in this class should it be used
TextureSrvRtv* objObject::GetSrvOBJ(ID3D11Device* device, TextureSrvRtv* sendColorInformation, ColorInformation& CI, UINT index)
{
    unsigned char* picture = nullptr;
    int width = 0, height = 0, channel = 0;
    picture = stbi_load("R.jpg", &width, &height, &channel, 4);

    //if it works include the mesh vector in the main
    std::vector<TextureSrvRtv*> readingSRV;
    for (int x = 0; x < 3; x++)
    {
        sendColorInformation->UploadingTexture(device, height, width, picture, DXGI_FORMAT_R8G8B8A8_UNORM, D3D11_USAGE_DEFAULT, D3D11_BIND_SHADER_RESOURCE, 1, 0);
        sendColorInformation->UploadingSRV(device, false, CI.ambient, DXGI_FORMAT_R8G8B8A8_UNORM, D3D11_SRV_DIMENSION_TEXTURECUBE, false, 1);
        sendColorInformation->UploadingSRV(device, false, CI.diffuse, DXGI_FORMAT_R8G8B8A8_UNORM, D3D11_SRV_DIMENSION_TEXTURECUBE, false, 1);
        sendColorInformation->UploadingSRV(device, false, CI.specular, DXGI_FORMAT_R8G8B8A8_UNORM, D3D11_SRV_DIMENSION_TEXTURECUBE, false, 1);
        readingSRV.push_back(sendColorInformation);
    }

    return readingSRV[index];
}

objl::Loader objObject::GetloaderObj(int index, objl::Loader& LoadingOBJ)
{
    return LoadingOBJ = LoaderObj[index];
}

std::vector<objl::Mesh> objObject::GetVertexElementOBJ(std::vector<objl::Mesh>& loadingMesh, UINT INDEX,
    objl::Loader& LoadOBJ)
{
    loadingMesh.resize(LoadOBJ.LoadedMeshes.size());
    if (INDEX <= LoadOBJ.LoadedMeshes.size())
    {
        for (int x = 0; x < LoadOBJ.LoadedMeshes.size(); x++)
        {
            for (const auto& vertex : LoadOBJ.LoadedMeshes[x].Vertices)
            {
                loadingMesh[x].Vertices.push_back(vertex); // Lägg till varje vertex
            }
        }
    }
    return loadingMesh;   
}

void objObject::SetPositionX(float translationIndeX)
{
    translation.x = translationIndeX;
}

void objObject::SetPositionY(float translationIndeY)
{
    translation.y = translationIndeY;
}

void objObject::SetPositionZ(float translationIndeZ)
{
    translation.z = translationIndeZ;
}

DirectX::XMFLOAT3 objObject::GetPosition()
{
    return translation;
}
//void objObject::SetMaterial(std::vector<ConstantBufferD3D11*> &index)
//{
//    constantMaterial = index;
//}
//
//std::vector<ConstantBufferD3D11*> objObject::GetMaterial()
//{
//   return constantMaterial;
//}







